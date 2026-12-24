// { dg-do compile }
// { dg-options "-O2 -mcpu=tt-wh -mno-tt-init-code" }

// With -mno-tt-init-code the function is an ordinary one, and nothing
// else changes.

#ifdef __riscv_tt_init_code
#error "feature macro defined with -mno-tt-init-code"
#endif

[[gnu::rvtt_init_data]] void init_data ();

int counter = 5;

int
_start ()
{
  init_data ();
  return counter;
}

// { dg-final { scan-assembler "call\t_Z9init_datav" } }
// { dg-final { scan-assembler "\\.section\t\\.sdata" } }
// { dg-final { scan-assembler-not "tt_init_code" } }
