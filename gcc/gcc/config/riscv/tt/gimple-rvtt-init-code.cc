/* Pass to generate a program's static-storage initialization as code.
   Copyright (C) 2026 Tenstorrent Inc.

This file is part of GCC.

GCC is free software; you can redistribute it and/or modify it under
the terms of the GNU General Public License as published by the Free
Software Foundation; either version 3, or (at your option) any later
version.

GCC is distributed in the hope that it will be useful, but WITHOUT ANY
WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
for more details.

You should have received a copy of the GNU General Public License
along with GCC; see the file COPYING3.  If not see
<http://www.gnu.org/licenses/>.  */

/* -mtt-init-code (on by default).

   A Tensix kernel is a tiny freestanding program, whose start-up code
   clears .bss and copies .data from the load image.  That code has to
   cope with any size, so every kernel carries loops, with their entry
   tests and tails, of which it executes one path.

   A call to a function that is declared with the
   rvtt_init_data attribute (or rvtt_init_tdata, for thread-local
   objects) and is not defined is replaced by code that initializes
   exactly the static-storage objects that are going to be emitted.

   Each such object loses its static initializer and is placed in a
   section without contents, so it takes no space in the load image
   and needs no clearing: .bss.tt_init_code.clear if its initializer
   is zero and .bss.tt_init_code.copy if not, or for a thread-local
   object .tbss.tt_init_code.clear and .tbss.tt_init_code.copy.  It
   stays where the linker script puts those sections.

   The objects of each of these sections are laid out as one block (an
   object block, see varasm.cc), so they can be initialized together:

     * a block of more than INLINE_WORDS words is cleared by one loop,
       or copied by one loop from a read-only image of the block, which
       is placed in section .tt_init_image.copy (.tt_init_image.tcopy
       for thread-local objects);
     * the objects of a smaller block are initialized one by one, by a
       store per word of zero or of the initializer's value;
     * unless those objects are so many and so small (flags of a byte,
       say) that it takes fewer instructions to clear or copy the
       block word by word, without a loop.

   The code for a block writes several objects as if they were one,
   which the compiler's own rules about what a reference can touch do
   not allow for, so it is fenced off from the rest of the function by
   asm statements without instructions that clobber memory.

   A copy loop moves three words per pass and a clearing loop four, as
   the hand-written start-up code does.  As the size is known, the
   loop has a constant trip count and the words that do not fill a
   pass are stored one by one after it, so no code is generated that a
   given program does not execute.  Each call is thus replaced by at
   most one loop of each kind, as the hand-written code has, but
   without their entry tests and tails.

   Where objects are not laid out in blocks (without -fsection-anchors,
   which is the case at -O0 and with -fno-toplevel-reorder; with
   -fdata-sections) each object is initialized on its own: by stores
   if it has up to INLINE_WORDS words, by a loop of its own if it is
   larger.

   An object that is initialized on its own and cannot be stored as
   values (it is large, or its initializer has addresses in it other
   than being one address) is copied from an image of just that object,
   in section .tt_init_image.

   This happens in two steps, because an object's section is fixed the
   first time a function that refers to it is expanded:

     (1) before the first function is expanded, if the program calls
	 such a function, every object that could be so initialized is
	 given its section (place_variables);
     (2) when the call is reached, the objects that are going to be
	 emitted are known, and the code is generated for those
	 (prepare_init, expand_init_calls).

   Limits:

     * The compilation must see the whole program (a single LTO
       partition, or a single translation unit).  That there is one
       partition is checked.
     * Step 2 is exact when the function with the call is the last one
       compiled, as the entry point of a whole program is.  For
       functions compiled after it, the objects they refer to at that
       point are taken, which can include one that later optimization
       would have removed.
     * Without -ftoplevel-reorder (the case at -O0) variables are
       emitted in source order, so an IPA pass first takes the objects
       out of that order (order_for_init_code).
     * Objects in a comdat group, weak or common definitions that
       another may replace (whole-program optimization resolves both),
       and objects with the retain attribute are left alone.
     * Objects that the compiler places in memory without a variable
       (string literals, the constant pool, jump tables) and objects
       from outside the compilation (library data) are not handled.
       They stay in the ordinary data sections, which the start-up code
       or the build has to deal with.  */

#include "config.h"
#include "system.h"
#include "coretypes.h"
#include "backend.h"
#include "target.h"
#include "memmodel.h"
#include "tm_p.h"
#include "rtl.h"
#include "tree.h"
#include "gimple.h"
#include "cfghooks.h"
#include "tree-pass.h"
#include "ssa.h"
#include "cgraph.h"
#include "attribs.h"
#include "diagnostic-core.h"
#include "fold-const.h"
#include "stor-layout.h"
#include "varasm.h"
#include "output.h"
#include "gimple-iterator.h"
#include "gimple-walk.h"
#include "tree-cfg.h"
#include "tree-eh.h"
#include "tree-ssa.h"
#include "cfgloop.h"
#include "rvtt.h"

enum init_kind
{
  INIT_NONE,
  INIT_DATA,	// ordinary static-storage objects
  INIT_TDATA,	// thread-local objects
  INIT_KINDS
};

static const char *const kind_attr[] =
{
  nullptr, "rvtt_init_data", "rvtt_init_tdata"
};

// For each kind: the sections of the objects whose initializer is
// zero and of those for which it is not, and the section of the image
// of the block of the latter.
static const char *const sect_clear[] =
{
  nullptr, ".bss.tt_init_code.clear", ".tbss.tt_init_code.clear"
};
static const char *const sect_copy[] =
{
  nullptr, ".bss.tt_init_code.copy", ".tbss.tt_init_code.copy"
};
static const char *const sect_block_image[] =
{
  nullptr, ".tt_init_image.copy", ".tt_init_image.tcopy"
};

// The section of the image of an object that is copied on its own.
static const char *const sect_image = ".tt_init_image";

// The largest object or block of objects, in words, that is
// initialized by one store per word.
static const unsigned inline_words = 8;

// Words per pass of a loop, as the hand-written start-up code has
// them.
static const unsigned copy_words_per_pass = 3;
static const unsigned clear_words_per_pass = 4;

// For each kind: whether objects have been given their sections, and
// whether the call has been expanded.
static bool kind_placed[INIT_KINDS];
static bool kind_done[INIT_KINDS];

// The objects that have been initialized by code.
static hash_set<tree> *handled_decls;

// The kind of initialization that a call to FNDECL stands for.  A
// function that is defined is called as usual: that is how a program
// built for -mtt-init-code can be linked without it, with a definition
// that does the job the conventional way.

static init_kind
init_call_kind (tree fndecl)
{
  if (riscv_tt_init_code && fndecl && TREE_CODE (fndecl) == FUNCTION_DECL
      && DECL_EXTERNAL (fndecl))
    for (unsigned k = INIT_DATA; k <= INIT_TDATA; k++)
      if (lookup_attribute (kind_attr[k], DECL_ATTRIBUTES (fndecl)))
	return init_kind (k);
  return INIT_NONE;
}

// Why NODE's variable cannot be initialized by code, or null if it
// can, when *KIND is the kind of call that does so.  The empty string
// is for things that are not objects of the program at all.

static const char *
unsuitable (varpool_node *node, init_kind *kind)
{
  tree decl = node->decl;

  if (node->alias || !node->definition
      || !TREE_STATIC (decl) || DECL_EXTERNAL (decl)
      || DECL_HARD_REGISTER (decl) || DECL_HAS_VALUE_EXPR_P (decl))
    return "";
  *kind = DECL_THREAD_LOCAL_P (decl) ? INIT_TDATA : INIT_DATA;
  if (DECL_IN_CONSTANT_POOL (decl))
    return "it is in the constant pool";
  // Such an object needs a section of its own kind.
  if (lookup_attribute ("retain", DECL_ATTRIBUTES (decl)))
    return "it has the retain attribute";
  if (const char *name = DECL_SECTION_NAME (decl))
    if (!rvtt_init_code_section_p (name))
      return "it has a named section";
  if (lookup_attribute ("noinit", DECL_ATTRIBUTES (decl))
      || lookup_attribute ("persistent", DECL_ATTRIBUTES (decl)))
    return "it is not to be initialized";
  if (TREE_ASM_WRITTEN (decl) || node->no_reorder)
    return "it is emitted in source order";
  // Whole-program optimization makes these ordinary objects; without
  // it the group decides where they go.
  if (DECL_COMDAT_GROUP (decl))
    return "it is in a comdat group";
  // A weak or common definition, unless the linker has said that it
  // is the one used: the stores would go to whichever is.
  if (!decl_binds_to_current_def_p (decl))
    return "another definition may replace it";
  if (!DECL_SIZE_UNIT (decl) || !tree_fits_uhwi_p (DECL_SIZE_UNIT (decl)))
    return "its size is not constant";
  if (integer_zerop (DECL_SIZE_UNIT (decl)))
    return "it is empty";
  return nullptr;
}

// Give NODE's variable, which nothing refers to yet, the section for
// objects that a call of KIND initializes.

static void
set_section (varpool_node *node, init_kind kind)
{
  tree decl = node->decl;
  tree init = node->get_constructor ();
  bool zero = !init || initializer_zerop (init);

  DECL_COMMON (decl) = 0;
  set_decl_section_name (decl, (zero ? sect_clear : sect_copy)[kind]);

  // Give the object now the alignment that it will be emitted with,
  // while it still has its initializer: the layout of a block's image
  // follows that of its objects.
  align_variable (decl, false);
}

// Whether the program calls an initialization function and has
// variables that are emitted in source order.  That is a property of
// each variable: with LTO it comes from how its translation unit was
// compiled, not from the options of the link.

static bool
ordered_variables_p ()
{
  bool calls = false;
  cgraph_node *node;
  FOR_EACH_FUNCTION (node)
    if (init_call_kind (node->decl))
      {
	calls = true;
	break;
      }
  if (!calls)
    return false;

  varpool_node *vnode;
  FOR_EACH_DEFINED_VARIABLE (vnode)
    if (vnode->no_reorder
	&& !lookup_attribute ("no_reorder", DECL_ATTRIBUTES (vnode->decl)))
      return true;
  return false;
}

// Without -ftoplevel-reorder (the case at -O0), functions and variables
// are emitted in source order, so objects would be emitted before the
// function with the call is reached.  Take the objects that the calls are to
// initialize out of that order: what is not ordered is emitted after
// everything that is.

static void
order_for_init_code ()
{
  bool kinds[INIT_KINDS] = {};

  cgraph_node *node;
  FOR_EACH_FUNCTION (node)
    if (init_kind kind = init_call_kind (node->decl))
      kinds[kind] = true;

  varpool_node *vnode;
  FOR_EACH_DEFINED_VARIABLE (vnode)
    if (vnode->no_reorder
	&& !lookup_attribute ("no_reorder", DECL_ATTRIBUTES (vnode->decl)))
      {
	init_kind kind = INIT_NONE;
	vnode->no_reorder = false;
	if (unsuitable (vnode, &kind) || !kinds[kind])
	  vnode->no_reorder = true;
      }
}

// Step 1.  Called before any function has been expanded.

static void
place_variables ()
{
  static bool done;

  if (done)
    return;
  done = true;

  // Call graph edges of the function being compiled have gone, but
  // the callee's node is still there.
  cgraph_node *fnode;
  FOR_EACH_FUNCTION (fnode)
    if (init_kind kind = init_call_kind (fnode->decl))
      kind_placed[kind] = true;

  varpool_node *node;
  FOR_EACH_DEFINED_VARIABLE (node)
    {
      init_kind kind = INIT_NONE;
      if (unsuitable (node, &kind) || !kind_placed[kind]
	  || DECL_SECTION_NAME (node->decl))
	continue;
      set_section (node, kind);
      // Nothing can refer to the symbol yet, so let it be made anew,
      // in the new section.
      if (DECL_RTL_SET_P (node->decl))
	SET_DECL_RTL (node->decl, NULL_RTX);
    }
}

// Collect the static-storage variables that *TP refers to.

static tree
note_var_r (tree *tp, int *walk_subtrees, void *data)
{
  tree t = *tp;
  if (TYPE_P (t))
    *walk_subtrees = 0;
  else if (VAR_P (t) && (TREE_STATIC (t) || DECL_EXTERNAL (t)))
    static_cast<auto_vec<tree> *> (data)->safe_push (t);
  return NULL_TREE;
}

static tree
note_var_op (tree *tp, int *walk_subtrees, void *data)
{
  auto *wi = static_cast<walk_stmt_info *> (data);
  return note_var_r (tp, walk_subtrees, wi->info);
}

// The set of variables that are going to be emitted, as
// symbol_table::remove_unreferenced_decls will determine it once every
// function has been expanded.  FN has not been expanded yet, so its
// references are taken from its body.  For functions that are still
// to be compiled, they are the references recorded in the call graph:
// later optimization can only remove some, and then an object is
// initialized that would otherwise have gone.

static void
needed_variables (function *fn, auto_vec<varpool_node *> &needed)
{
  hash_set<varpool_node *> seen;
  auto_vec<varpool_node *> work;

  auto enqueue = [&] (varpool_node *node)
    {
      if (!node || !node->definition)
	return;
      node = node->ultimate_alias_target ();
      if (node->definition && !seen.add (node))
	work.safe_push (node);
    };

  varpool_node *node;
  FOR_EACH_DEFINED_VARIABLE (node)
    if (node->analyzed
	&& (!node->can_remove_if_no_refs_p ()
	    || DECL_RTL_SET_P (node->decl)))
      enqueue (node);

  auto_vec<tree> vars;
  basic_block bb;
  FOR_EACH_BB_FN (bb, fn)
    {
      for (gphi_iterator gsi = gsi_start_phis (bb); !gsi_end_p (gsi);
	   gsi_next (&gsi))
	for (unsigned ix = gimple_phi_num_args (*gsi); ix--;)
	  {
	    tree arg = gimple_phi_arg_def (*gsi, ix);
	    walk_tree (&arg, note_var_r, &vars, nullptr);
	  }
      for (gimple_stmt_iterator gsi = gsi_start_bb (bb); !gsi_end_p (gsi);
	   gsi_next (&gsi))
	if (!is_gimple_debug (*gsi))
	  {
	    walk_stmt_info wi = {};
	    wi.info = &vars;
	    walk_gimple_op (*gsi, note_var_op, &wi);
	  }
    }
  for (tree var : vars)
    enqueue (varpool_node::get (var));

  cgraph_node *self = cgraph_node::get (fn->decl);
  cgraph_node *cnode;
  FOR_EACH_FUNCTION (cnode)
    {
      cgraph_node *top = cnode->inlined_to ? cnode->inlined_to : cnode;
      if (top == self || !top->process)
	continue;
      ipa_ref *ref = nullptr;
      for (unsigned i = 0; cnode->iterate_reference (i, ref); i++)
	enqueue (dyn_cast<varpool_node *> (ref->referred));
    }

  // And what the initializers of those refer to.
  for (unsigned ix = 0; ix < work.length (); ix++)
    {
      node = work[ix];
      needed.safe_push (node);
      ipa_ref *ref = nullptr;
      for (unsigned i = 0; node->iterate_reference (i, ref); i++)
	enqueue (dyn_cast<varpool_node *> (ref->referred));
    }
}

// The size of the largest piece that may be stored at offset OFF of
// something aligned to ALIGN bytes, of which REMAINING bytes are left.

static unsigned
store_piece (unsigned align, unsigned HOST_WIDE_INT off,
	     unsigned HOST_WIDE_INT remaining)
{
  unsigned p = UNITS_PER_WORD;
  while (p > 1 && (p > remaining || p > align || (off & (p - 1))))
    p >>= 1;
  return p;
}

// Pointer type TYPE with the rvtt_l1_ptr attribute, for pointers to the
// images.  Those are in L1, where a load takes longer, which the
// compiler schedules for when it knows (rvtt_l1_load_ptr in
// rvtt-tune.md, and rtl-rvtt-hll.cc with -mtt-optimize-hll).

static tree
l1_pointer_type (tree type)
{
  tree attr = tree_cons (get_identifier ("rvtt_l1_ptr"), NULL_TREE,
			 TYPE_ATTRIBUTES (type));
  return build_type_attribute_variant (type, attr);
}

// Generates the initialization of objects in front of a statement.

class init_emitter
{
  gimple *m_before;	// insert in front of this statement
  location_t m_loc;
  tree m_alias_ptr;	// pointer type giving alias set zero
  unsigned m_word;	// bytes
  bool m_cfg_changed = false;

public:
  unsigned n_stores = 0, n_loops = 0;

  init_emitter (gimple *before)
    : m_before (before), m_loc (gimple_location (before)),
      m_alias_ptr (ptr_type_node), m_word (UNITS_PER_WORD)
  {}

  bool cfg_changed () const { return m_cfg_changed; }

private:
  static tree uint_type (unsigned bytes)
  {
    return build_nonstandard_integer_type (bytes * BITS_PER_UNIT, 1);
  }

  void insert (gimple *stmt)
  {
    gimple_set_location (stmt, m_loc);
    gimple_stmt_iterator gsi = gsi_for_stmt (m_before);
    gsi_insert_before (&gsi, stmt, GSI_SAME_STMT);
  }

  // A reference of TYPE to DECL at byte offset OFF.
  tree ref (tree decl, unsigned HOST_WIDE_INT off, tree type)
  {
    return fold_build2 (MEM_REF, type, build_fold_addr_expr (decl),
			build_int_cst (m_alias_ptr, off));
  }

  // The same for an image, through a pointer into L1.
  tree image_ref (tree image, unsigned HOST_WIDE_INT off, tree type)
  {
    tree ptr = l1_pointer_type (build_pointer_type (TREE_TYPE (image)));
    return fold_build2 (MEM_REF, type,
			build_fold_addr_expr_with_type (image, ptr),
			build_int_cst (m_alias_ptr, off));
  }

  // Loop PASSES times over DST, UNROLL words per pass, clearing them
  // or copying them from SRC.  The trip count is known, so the loop
  // needs no tail: the caller deals with what is left.
  void loop (tree dst, tree src, unsigned HOST_WIDE_INT passes,
	     unsigned unroll)
  {
    tree word = uint_type (m_word);
    tree pword = build_pointer_type_for_mode (word, ptr_mode, true);
    tree step = size_int (unroll * m_word);

    // A block of its own, that branches back to itself.
    gimple_stmt_iterator gsi = gsi_for_stmt (m_before);
    basic_block bb = gsi_bb (gsi);
    gsi_prev (&gsi);
    edge entry = split_block (bb, gsi_end_p (gsi) ? nullptr : *gsi);
    basic_block body = split_edge (entry);
    entry = single_pred_edge (body);
    edge exit = single_succ_edge (body);
    exit->flags &= ~EDGE_FALLTHRU;
    exit->flags |= EDGE_FALSE_VALUE;
    edge back = make_edge (body, body, EDGE_TRUE_VALUE);
    back->probability
      = profile_probability::guessed_always ().apply_scale (passes - 1,
							    passes);
    exit->probability = back->probability.invert ();
    body->count = entry->count ().apply_scale (passes, 1);

    TREE_ADDRESSABLE (dst) = 1;
    tree dp = make_ssa_name (pword), dn = make_ssa_name (pword);
    gphi *phi = create_phi_node (dp, body);
    add_phi_arg (phi, build_fold_addr_expr_with_type (dst, pword),
		 entry, m_loc);
    add_phi_arg (phi, dn, back, m_loc);

    tree sp = NULL_TREE, sn = NULL_TREE;
    if (src)
      {
	tree psrc = l1_pointer_type (pword);
	TREE_ADDRESSABLE (src) = 1;
	sp = make_ssa_name (psrc), sn = make_ssa_name (psrc);
	phi = create_phi_node (sp, body);
	add_phi_arg (phi, build_fold_addr_expr_with_type (src, psrc),
		     entry, m_loc);
	add_phi_arg (phi, sn, back, m_loc);
      }

    gsi = gsi_start_bb (body);
    auto add = [&] (gimple *stmt)
      {
	gimple_set_location (stmt, m_loc);
	gsi_insert_after (&gsi, stmt, GSI_NEW_STMT);
      };
    auto at = [&] (tree ptr, unsigned ix)
      {
	return fold_build2 (MEM_REF, word, ptr,
			    build_int_cst (m_alias_ptr, ix * m_word));
      };
    // All the loads of a pass first, then all its stores.
    auto_vec<tree> vals;
    for (unsigned ix = 0; ix < unroll; ix++)
      if (src)
	{
	  tree val = make_ssa_name (word);
	  add (gimple_build_assign (val, at (sp, ix)));
	  vals.safe_push (val);
	}
      else
	vals.safe_push (build_zero_cst (word));
    if (src)
      add (gimple_build_assign (sn, POINTER_PLUS_EXPR, sp, step));
    for (unsigned ix = 0; ix < unroll; ix++)
      add (gimple_build_assign (at (dp, ix), vals[ix]));
    add (gimple_build_assign (dn, POINTER_PLUS_EXPR, dp, step));
    tree end
      = build_fold_addr_expr_with_type (ref (dst, passes * unroll * m_word,
					     word), pword);
    add (gimple_build_cond (NE_EXPR, dn, end, NULL_TREE, NULL_TREE));

    if (dump_file)
      fprintf (dump_file, "    loop: %lu passes of %u words\n",
	       (unsigned long) passes, unroll);

    m_cfg_changed = true;
    n_loops++;
  }

public:
  // Initialize the SIZE bytes that start with DECL and are aligned to
  // ALIGN bytes: from those that start with IMAGE (a declaration with
  // the same layout), from BYTES (their representation), or to zero.
  // That is one object, or a block of them of which DECL is the first.
  void init (tree decl, unsigned HOST_WIDE_INT size, unsigned align,
	     tree image, const unsigned char *bytes)
  {
    unsigned HOST_WIDE_INT off = 0;
    unsigned HOST_WIDE_INT words = size / m_word;
    unsigned unroll = image ? copy_words_per_pass : clear_words_per_pass;

    // A loop is worth it from two passes on; the words that do not
    // fill a pass are stored one by one after it.
    if ((size + m_word - 1) / m_word > inline_words && words / unroll >= 2
	&& align >= m_word)
      {
	gcc_checking_assert (image || !bytes);
	loop (decl, image, words / unroll, unroll);
	off = words / unroll * unroll * m_word;
      }

    while (off < size)
      {
	unsigned p = store_piece (align, off, size - off);
	tree type = uint_type (p);
	tree val;

	if (image)
	  {
	    val = make_ssa_name (type);
	    insert (gimple_build_assign (val, image_ref (image, off, type)));
	  }
	else if (bytes)
	  val = native_interpret_expr (type, bytes + off, p);
	else
	  val = build_zero_cst (type);
	insert (gimple_build_assign (ref (decl, off, type), val));
	n_stores++;
	off += p;
      }
  }

  // Initialize pointer or integer DECL with address constant VALUE.
  void init_address (tree decl, tree value)
  {
    insert (gimple_build_assign (ref (decl, 0, TREE_TYPE (value)), value));
    n_stores++;
  }

  // Keep what comes before from what comes after.  The code for a
  // block writes several objects through references to the first of
  // them, by words whatever their sizes are, while a reference is taken
  // to stay within its object: a read of another object of the block
  // could be moved in front of the store that initializes it.  An asm
  // statement that has no instructions and clobbers memory on either
  // side of that code keeps every access of the rest of the function
  // on its side.  This relies on two things: only the code for blocks
  // is put between two fences, and that code refers to the objects of
  // a block through the first one only, so that between the fences
  // there is no other reference to them that could be mistaken.
  void fence ()
  {
    vec<tree, va_gc> *clobbers = nullptr;
    vec_safe_push (clobbers,
		   build_tree_list (NULL_TREE, build_string (6, "memory")));
    gasm *stmt = gimple_build_asm_vec ("", nullptr, nullptr, clobbers,
				       nullptr);
    gimple_asm_set_volatile (stmt, true);
    insert (stmt);
  }
};

// Whether INIT is an address that can be stored directly into an
// object of TYPE.

static bool
simple_address_p (tree type, tree init)
{
  return ((POINTER_TYPE_P (type) || INTEGRAL_TYPE_P (type))
	  && TREE_CODE (init) == ADDR_EXPR
	  && is_gimple_min_invariant (init)
	  && TYPE_MODE (type) == TYPE_MODE (TREE_TYPE (init)));
}

// A read-only copy of DECL's initializer INIT, to be copied from.  If
// BLOCK_SECTION is not null, it is part of the image of the block that
// DECL is in, which goes in that section.

static tree
make_image (tree decl, tree init, const char *block_section)
{
  bool in_block = block_section != nullptr;
  tree name = clone_function_name (decl, "tt_init");
  tree image = build_decl (DECL_SOURCE_LOCATION (decl), VAR_DECL, name,
			   TREE_TYPE (decl));

  SET_DECL_ASSEMBLER_NAME (image, name);
  TREE_STATIC (image) = 1;
  TREE_READONLY (image) = 1;
  TREE_USED (image) = 1;
  DECL_ARTIFICIAL (image) = 1;
  DECL_IGNORED_P (image) = 1;
  DECL_INITIAL (image) = init;
  // The size is the object's, which can be larger than its type's (a
  // flexible array member with an initializer).
  DECL_SIZE (image) = DECL_SIZE (decl);
  DECL_SIZE_UNIT (image) = DECL_SIZE_UNIT (decl);
  SET_DECL_ALIGN (image, DECL_ALIGN (decl));
  // In a block, exactly the object's alignment, so that the image is
  // laid out as the objects are.
  DECL_USER_ALIGN (image) = in_block;
  layout_decl (image, 0);
  set_decl_section_name (image, in_block ? block_section : sect_image);
  varpool_node::add (image);
  return image;
}

// NODE is a variable that the generated code now writes, or an alias
// of one.  Functions already compiled may have made its RTL when it was
// still read-only, and reads of read-only memory are taken not to depend
// on any store; later ones could fold a read through an alias to the
// initializer, which is no longer there.

static bool
make_writable (varpool_node *node, void *)
{
  tree decl = node->decl;

  TREE_READONLY (decl) = 0;
  if (DECL_RTL_SET_P (decl) && MEM_P (DECL_RTL (decl)))
    MEM_READONLY_P (DECL_RTL (decl)) = 0;
  return false;
}

// How one object is initialized.

struct init_item
{
  tree decl;
  unsigned HOST_WIDE_INT size;
  tree init;		// its initializer, null if that is zero
  bool in_block;	// with the block that it is in, or
  tree address;		// store this address, or
  tree image;		// copy from this object, or
  unsigned char *bytes;	// store these bytes, or (all null) clear
};

// How a block of objects is initialized as a whole.

struct init_block
{
  tree first;		// the object at its start
  tree image;		// the image of that object, at the start of the
			// image of the block; null to clear
  unsigned HOST_WIDE_INT size;
};

// The symbol of DECL if it is laid out in an object block, else null.

static rtx
block_symbol (tree decl)
{
  rtx mem = DECL_RTL (decl);
  if (!MEM_P (mem) || GET_CODE (XEXP (mem, 0)) != SYMBOL_REF)
    return NULL_RTX;

  rtx symbol = XEXP (mem, 0);
  if (!SYMBOL_REF_HAS_BLOCK_INFO_P (symbol) || !SYMBOL_REF_BLOCK (symbol))
    return NULL_RTX;
  return symbol;
}

// If the objects of ITEMS that are in section NAME make up an object
// block that is better initialized as a whole, add to BLOCKS how that
// is done: by copying it from an image with the same layout in section
// IMAGE_SECTION, or if that is null by clearing it.

static void
share_block (vec<init_item> &items, const char *name,
	     const char *image_section, vec<init_block> &blocks)
{
  hash_map<tree, init_item *> in_section;
  object_block *block = nullptr;
  bool copy = image_section != nullptr;

  // Lay the objects out: those that code already refers to have their
  // places, the others follow.
  for (init_item &item : items)
    if (strcmp (DECL_SECTION_NAME (item.decl), name) == 0)
      {
	// An object that is not in a block is initialized on its own.
	rtx symbol = block_symbol (item.decl);
	if (!symbol)
	  continue;
	if (block && SYMBOL_REF_BLOCK (symbol) != block)
	  return;
	block = SYMBOL_REF_BLOCK (symbol);
	place_block_symbol (symbol);
	in_section.put (item.decl, &item);
      }

  // The loop goes over the whole block by words, so all that is in it
  // must be here; what is in it and not in ITEMS is not initialized,
  // which rvtt_init_code_finish reports.
  if (!block || vec_safe_length (block->objects) != in_section.elements ())
    return;

  // Roughly the instructions that it takes to initialize the objects
  // one by one: a store for each piece, and two more to make a value
  // that is not zero.
  unsigned one_by_one = 0;
  for (rtx symbol : *block->objects)
    {
      init_item **item = in_section.get (SYMBOL_REF_DECL (symbol));
      if (!item || (!copy && (*item)->init))
	return;

      unsigned align = DECL_ALIGN_UNIT ((*item)->decl);
      for (unsigned HOST_WIDE_INT off = 0; off < (*item)->size;
	   off += store_piece (align, off, (*item)->size - off))
	one_by_one += (*item)->init ? 3 : 1;
    }

  // A block of up to INLINE_WORDS words gets no loop.  It is cleared
  // by a store per word, or copied by a load and a store per word of
  // the image.  That is better only for objects smaller than a word.
  unsigned HOST_WIDE_INT words
    = (block->size + UNITS_PER_WORD - 1) / UNITS_PER_WORD;
  if (words <= inline_words && one_by_one <= (copy ? 3 * words : words))
    return;

  // An image for each object, in the order of the objects.  Only the
  // first is referred to, but all are output, as everything that has
  // been placed in a block is.  Should the images not be laid out as
  // the objects are (the user has put something in their section),
  // each object is copied from its own.
  tree first_image = NULL_TREE;
  if (copy)
    {
      object_block *image_block = nullptr;
      bool same = true;
      for (rtx symbol : *block->objects)
	{
	  init_item *item = *in_section.get (SYMBOL_REF_DECL (symbol));
	  item->image = make_image (item->decl, item->init, image_section);
	  if (!first_image)
	    first_image = item->image;

	  rtx image = block_symbol (item->image);
	  if (!image)
	    {
	      same = false;
	      continue;
	    }
	  if (!image_block)
	    image_block = SYMBOL_REF_BLOCK (image);
	  place_block_symbol (image);
	  same &= (SYMBOL_REF_BLOCK (image) == image_block
		   && (SYMBOL_REF_BLOCK_OFFSET (image)
		       == SYMBOL_REF_BLOCK_OFFSET (symbol)));
	}
      if (!same)
	return;
      image_block->alignment = MAX (image_block->alignment, BITS_PER_WORD);
      if (DECL_ALIGN (first_image) < BITS_PER_WORD)
	SET_DECL_ALIGN (first_image, BITS_PER_WORD);
    }

  // The block is written by words through its first object, whatever
  // its objects are, so both are aligned to a word.
  tree first = SYMBOL_REF_DECL ((*block->objects)[0]);
  block->alignment = MAX (block->alignment, BITS_PER_WORD);
  if (DECL_ALIGN (first) < BITS_PER_WORD)
    SET_DECL_ALIGN (first, BITS_PER_WORD);

  for (rtx symbol : *block->objects)
    (*in_section.get (SYMBOL_REF_DECL (symbol)))->in_block = true;
  blocks.safe_push ({ first, first_image,
		      (unsigned HOST_WIDE_INT) block->size });
  if (dump_file)
    fprintf (dump_file, "  block %s: %lu bytes, %u objects, %s\n", name,
	     (unsigned long) block->size, vec_safe_length (block->objects),
	     copy ? "copied" : "cleared");
}

// Step 2, first half.  Determine the objects that the calls of KIND at
// LOC in FN initialize, and how, into ITEMS and BLOCKS; and make them
// objects without a static initializer.  False if it cannot be done.

static bool
prepare_init (function *fn, location_t loc, init_kind kind,
	      auto_vec<init_item> &items, auto_vec<init_block> &blocks)
{
  if (kind_done[kind])
    {
      error_at (loc, "calls to a %qs function in more than one function",
		kind_attr[kind]);
      return false;
    }
  kind_done[kind] = true;

  // All of the program must be here.
  symtab_node *sym;
  FOR_EACH_SYMBOL (sym)
    if (sym->in_other_partition || sym->used_from_other_partition)
      {
	sorry_at (loc, "%<-mtt-init-code%> needs the whole program in one"
		  " partition (use %<-flto-partition=one%>)");
	return false;
      }

  auto_vec<varpool_node *> needed;
  needed_variables (fn, needed);

  if (!handled_decls)
    handled_decls = new hash_set<tree>;

  unsigned HOST_WIDE_INT n_bytes = 0;
  unsigned n_images = 0;
  bool ok = true;

  for (varpool_node *node : needed)
    {
      tree decl = node->decl;
      init_kind var_kind = INIT_NONE;
      const char *why = unsuitable (node, &var_kind);

      if (var_kind != kind)
	continue;
      if (!why && !DECL_SECTION_NAME (decl))
	{
	  // Created since the sections were chosen.
	  if (DECL_RTL_SET_P (decl))
	    why = "its section has already been chosen";
	  else
	    set_section (node, kind);
	}
      if (why)
	{
	  if (dump_file)
	    fprintf (dump_file, "  %s: left alone, %s\n",
		     node->asm_name (), why);
	  continue;
	}

      tree init = node->get_constructor ();
      if (init == error_mark_node)
	{
	  error_at (loc, "initializer of %qD is not available", decl);
	  ok = false;
	  continue;
	}

      init_item item = {};
      item.decl = decl;
      item.size = tree_to_uhwi (DECL_SIZE_UNIT (decl));
      if (init && !initializer_zerop (init))
	item.init = init;

      // The object is now one without a static initializer, which the
      // program writes, under each of its names (identical read-only
      // objects are merged into one with aliases).
      DECL_INITIAL (decl) = NULL_TREE;
      node->call_for_symbol_and_aliases (make_writable, nullptr, true);
      handled_decls->add (decl);
      items.safe_push (item);
      n_bytes += item.size;
    }

  share_block (items, sect_clear[kind], nullptr, blocks);
  share_block (items, sect_copy[kind], sect_block_image[kind], blocks);

  for (init_item &item : items)
    {
      const char *how = "zero";

      if (item.in_block)
	how = item.image ? "copied with the block" : "cleared with the block";
      else if (item.image)
	how = "image";
      else if (!item.init)
	;
      else if (simple_address_p (TREE_TYPE (item.decl), item.init))
	{
	  item.address = item.init;
	  how = "address";
	}
      else
	{
	  // The initializer's bytes, if it is small and has no
	  // addresses in it.
	  if ((item.size + UNITS_PER_WORD - 1) / UNITS_PER_WORD
	      <= inline_words)
	    {
	      item.bytes = XNEWVEC (unsigned char, item.size);
	      if (native_encode_initializer (item.init, item.bytes, item.size)
		  != int (item.size))
		{
		  XDELETEVEC (item.bytes);
		  item.bytes = nullptr;
		}
	    }
	  if (item.bytes)
	    how = "values";
	  else
	    {
	      item.image = make_image (item.decl, item.init, nullptr);
	      how = "image";
	    }
	}

      if (item.image)
	n_images++;
      if (dump_file)
	fprintf (dump_file, "  %s: %lu bytes, %s\n",
		 IDENTIFIER_POINTER (DECL_ASSEMBLER_NAME (item.decl)),
		 (unsigned long) item.size, how);
    }

  if (dump_file)
    fprintf (dump_file, "%s in %s: %u objects, %lu bytes, %u images\n",
	     kind_attr[kind], function_name (fn), items.length (),
	     (unsigned long) n_bytes, n_images);
  return ok;
}

// Step 2, second half.  Replace CALLS, the calls of KIND in FN, by the
// initialization of the objects.  An optimization may have copied the
// call onto several paths, so there can be more than one.

static unsigned
expand_init_calls (function *fn, vec<gcall *> &calls, init_kind kind)
{
  auto_vec<init_item> items;
  auto_vec<init_block> blocks;
  bool cfg_changed = false, eh_changed = false;

  if (!prepare_init (fn, gimple_location (calls[0]), kind, items, blocks))
    {
      for (init_item &item : items)
	XDELETEVEC (item.bytes);
      return 0;
    }

  for (gcall *call : calls)
    {
      init_emitter emit (call);

      // Each block as if it were one object, between fences.
      if (!blocks.is_empty ())
	{
	  emit.fence ();
	  for (init_block &block : blocks)
	    emit.init (block.first, block.size, UNITS_PER_WORD, block.image,
		       nullptr);
	  emit.fence ();
	}
      for (init_item &item : items)
	if (item.in_block)
	  ;
	else if (item.address)
	  emit.init_address (item.decl, item.address);
	else
	  emit.init (item.decl, item.size, DECL_ALIGN_UNIT (item.decl),
		     item.image, item.bytes);

      if (dump_file)
	fprintf (dump_file, "%s call: %u stores, %u loops\n", kind_attr[kind],
		 emit.n_stores, emit.n_loops);

      gimple_stmt_iterator gsi = gsi_for_stmt (call);
      basic_block bb = gsi_bb (gsi);
      unlink_stmt_vdef (call);
      if (gsi_remove (&gsi, true))
	eh_changed |= gimple_purge_dead_eh_edges (bb);
      release_defs (call);
      cfg_changed |= emit.cfg_changed ();
    }

  for (init_item &item : items)
    XDELETEVEC (item.bytes);

  // The call may have been the only statement that could throw to a
  // landing pad.
  if (eh_changed)
    {
      maybe_remove_unreachable_handlers ();
      cfg_changed = true;
    }

  if (!cfg_changed)
    return TODO_update_ssa;

  free_dominance_info (CDI_DOMINATORS);
  free_dominance_info (CDI_POST_DOMINATORS);
  loops_state_set (LOOPS_NEED_FIXUP);
  return TODO_update_ssa | TODO_cleanup_cfg;
}

namespace {

const pass_data pass_data_rvtt_init_code =
{
  GIMPLE_PASS, /* type */
  "rvtt_init_code", /* name */
  OPTGROUP_NONE, /* optinfo_flags */
  TV_NONE, /* tv_id */
  PROP_cfg | PROP_ssa, /* properties_required */
  0, /* properties_provided */
  0, /* properties_destroyed */
  0, /* todo_flags_start */
  0, /* todo_flags_finish */
};

class pass_rvtt_init_code : public gimple_opt_pass
{
public:
  pass_rvtt_init_code (gcc::context *ctxt)
    : gimple_opt_pass (pass_data_rvtt_init_code, ctxt)
  {}

  // With -mno-tt-init-code the functions are ordinary ones.
  virtual bool gate (function *) override
  {
    return riscv_tt_init_code;
  }

  virtual unsigned execute (function *fn) override
  {
    auto_vec<gcall *> calls[INIT_KINDS];
    basic_block bb;

    place_variables ();
    if (!kind_placed[INIT_DATA] && !kind_placed[INIT_TDATA])
      return 0;

    FOR_EACH_BB_FN (bb, fn)
      for (gimple_stmt_iterator gsi = gsi_start_bb (bb); !gsi_end_p (gsi);
	   gsi_next (&gsi))
	if (gcall *call = dyn_cast<gcall *> (*gsi))
	  if (init_kind kind = init_call_kind (gimple_call_fndecl (call)))
	    calls[kind].safe_push (call);

    unsigned todo = 0;
    for (unsigned k = INIT_DATA; k <= INIT_TDATA; k++)
      if (!calls[k].is_empty ())
	todo |= expand_init_calls (fn, calls[k], init_kind (k));
    return todo;
  }
};

const pass_data pass_data_rvtt_init_code_order =
{
  SIMPLE_IPA_PASS, /* type */
  "rvtt_init_code_order", /* name */
  OPTGROUP_NONE, /* optinfo_flags */
  TV_NONE, /* tv_id */
  0, /* properties_required */
  0, /* properties_provided */
  0, /* properties_destroyed */
  0, /* todo_flags_start */
  0, /* todo_flags_finish */
};

class pass_rvtt_init_code_order : public simple_ipa_opt_pass
{
public:
  pass_rvtt_init_code_order (gcc::context *ctxt)
    : simple_ipa_opt_pass (pass_data_rvtt_init_code_order, ctxt)
  {}

  // Only for a program that has such a call and variables that are
  // emitted in source order.
  virtual bool gate (function *) override
  {
    return riscv_tt_init_code && ordered_variables_p ();
  }

  virtual unsigned execute (function *) override
  {
    order_for_init_code ();
    return 0;
  }
};

} // anon namespace

// Whether NAME is a section of objects that are initialized by code;
// with DATA_ONLY, not one of those for thread-local objects.

bool
rvtt_init_code_section_p (const char *name, bool data_only)
{
  for (unsigned k = INIT_DATA; k <= (data_only ? INIT_DATA : INIT_TDATA); k++)
    if (strcmp (name, sect_clear[k]) == 0 || strcmp (name, sect_copy[k]) == 0)
      return true;
  return false;
}

// Called at the end of compilation.  Objects that were given a section
// in step 1 have neither a load image nor are they cleared, so the
// call must have been expanded.

void
rvtt_init_code_finish ()
{
  if (seen_error () || !(kind_placed[INIT_DATA] || kind_placed[INIT_TDATA]))
    return;

  for (unsigned k = INIT_DATA; k <= INIT_TDATA; k++)
    if (kind_placed[k] && !kind_done[k])
      {
	// The function is referred to, but not called, or the call
	// went in code that turned out to be unreachable.
	error ("no call to the %qs function was expanded, but objects have"
	       " been arranged to be initialized by it", kind_attr[k]);
	return;
      }

  // And no object may have been emitted in these sections without
  // being initialized.
  varpool_node *node;
  FOR_EACH_DEFINED_VARIABLE (node)
    if (!node->alias
	&& TREE_ASM_WRITTEN (node->decl) && DECL_SECTION_NAME (node->decl)
	&& rvtt_init_code_section_p (DECL_SECTION_NAME (node->decl))
	&& !(handled_decls && handled_decls->contains (node->decl)))
      error_at (DECL_SOURCE_LOCATION (node->decl),
		"%qD is emitted in section %qs but is not initialized",
		node->decl, DECL_SECTION_NAME (node->decl));
}

// Handle the rvtt_init_data and rvtt_init_tdata attributes.

tree
rvtt_handle_init_attribute (tree *node, tree name, tree, int,
			    bool *no_add_attrs)
{
  if (TREE_CODE (*node) != FUNCTION_DECL
      || !VOID_TYPE_P (TREE_TYPE (TREE_TYPE (*node))))
    {
      warning (OPT_Wattributes, "%qE attribute only applies to functions"
	       " that return %<void%>", name);
      *no_add_attrs = true;
    }
  return NULL_TREE;
}

gimple_opt_pass *
make_pass_rvtt_init_code (gcc::context *ctxt)
{
  return new pass_rvtt_init_code (ctxt);
}

simple_ipa_opt_pass *
make_pass_rvtt_init_code_order (gcc::context *ctxt)
{
  return new pass_rvtt_init_code_order (ctxt);
}
