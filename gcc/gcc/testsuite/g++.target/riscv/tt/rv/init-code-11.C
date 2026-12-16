// { dg-do compile }
// { dg-options "-O2 -mcpu=tt-wh -mtt-init-code -fdump-tree-rvtt_init_code" }

// Jump threading copies the call onto two paths.  Each copy is
// replaced.

[[gnu::rvtt_init_data]] void init_data ();

int counter = 5;
void foo ();
void bar ();

[[gnu::noinline]] int
use (int i)
{
  return counter += i;
}

int
_start (int a)
{
  if (a)
    foo ();
  init_data ();
  if (a)
    bar ();
  return use (3);
}

// { dg-final { scan-tree-dump-times "rvtt_init_data call: 1 stores, 0 loops" 2 "rvtt_init_code" } }
// { dg-final { scan-assembler-not "init_data" } }
