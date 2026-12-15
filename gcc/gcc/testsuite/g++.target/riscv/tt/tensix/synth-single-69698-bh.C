// { dg-options "-mcpu=tt-bh-tensix -fno-exceptions -fno-rtti -O2 -fdump-rtl-final" }

// Dynamic insns that are the only user of their synth id do not need
// a scratch register: their USE is 1 and their clobber is a scratch.

extern volatile unsigned long iptr[];
unsigned frob ();

void single ()
{
  unsigned i = frob ();
  unsigned j = frob ();
  // The compiler generates a distinct synth_opcode for each.
  auto val1 = __builtin_rvtt_sfpload (iptr, i, 0, 0, 0, 0);
  auto val2 = __builtin_rvtt_sfpload (iptr, j, 0, 0, 0, 0);
  __builtin_rvtt_sfpwritelreg (val1, 0);
  __builtin_rvtt_sfpwritelreg (val2, 1);
}

// { dg-final { scan-rtl-dump-times {\(use \(const_int 1 } 2 "final" } }
// { dg-final { scan-rtl-dump-not {\(use \(const_int 0 } "final" } }
// { dg-final { scan-rtl-dump-times {\(clobber \(scratch:SI\)\)} 2 "final" } }
