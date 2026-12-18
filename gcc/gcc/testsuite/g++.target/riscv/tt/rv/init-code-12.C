// { dg-do compile }
// { dg-options "-O2 -mcpu=tt-wh -mtt-init-code -fexceptions -fchecking=2" }

// The call can end a block that has an exception edge, which goes
// with the call.

[[gnu::rvtt_init_data]] void init_data ();

struct guard { int *p; ~guard (); };
int counter = 5;
int sink;

[[gnu::noinline]] int
use (int i)
{
  return counter += i;
}

int
_start ()
{
  guard g{&sink};
  init_data ();
  return use (3);
}

// { dg-final { scan-assembler-not "init_data" } }
