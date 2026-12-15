// { dg-options "-mcpu=tt-bh-tensix -fno-exceptions -fno-rtti -O2 -fdump-rtl-final" }

// Dynamic insns that share a synth id need a scratch register: their
// USE is 0 and their clobber is a register.

extern volatile unsigned long iptr[];
unsigned frob ();

void multiple ()
{
  unsigned i = frob ();
  auto id = __builtin_rvtt_synth_opcode (1, 0);
  auto val1 = __builtin_rvtt_sfpload (iptr, i, id + i, 1, 0, 0);
  auto val2 = __builtin_rvtt_sfpload (iptr, i, id + i, 1, 0, 0);
  __builtin_rvtt_sfpwritelreg (val1, 0);
  __builtin_rvtt_sfpwritelreg (val2, 1);
}

// { dg-final { scan-rtl-dump-times {\(use \(const_int 0 } 2 "final" } }
// { dg-final { scan-rtl-dump-not {\(use \(const_int 1 } "final" } }
// { dg-final { scan-rtl-dump-not {\(clobber \(scratch:SI\)\)} "final" } }
// { dg-final { scan-rtl-dump-times {\(use \(const_int 0 [^\n]*\n[^\n]*\(clobber \(reg:SI } 2 "final" } }
