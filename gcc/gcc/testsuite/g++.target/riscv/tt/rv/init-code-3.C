// { dg-do compile }
// { dg-options "-O2 -mcpu=tt-wh -fdump-tree-rvtt_init_code" }

// The call need not be in the last function compiled.  Objects that a
// function compiled later refers to are initialized too.

[[gnu::rvtt_init_data]] void init_data ();

int counter = 5;
int later = 6;

[[gnu::noinline]] void
setup ()
{
  init_data ();
}

int
_start ()
{
  setup ();
  return counter++ + later;
}

// { dg-final { scan-tree-dump "counter: 4 bytes, values" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "later: 4 bytes, values" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "rvtt_init_data in \[^\n\]*setup\[^\n\]*: 2 objects, 8 bytes, 0 images" "rvtt_init_code" } }
// { dg-final { scan-assembler-not "init_data" } }
// { dg-final { scan-assembler-not "\\.section\t\\.s?data" } }
