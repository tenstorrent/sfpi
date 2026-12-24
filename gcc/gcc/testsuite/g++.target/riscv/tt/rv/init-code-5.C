// { dg-do compile }
// { dg-options "-O2 -mcpu=tt-wh -mtt-init-code" }

// A function that is defined is called as usual, so a program built
// for -mtt-init-code can supply a conventional definition instead.

[[gnu::rvtt_init_data, gnu::noinline]] void
init_data ()
{
  __asm__ ("");
}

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
