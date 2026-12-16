// { dg-do compile }
// { dg-options "-O2 -mcpu=tt-qsr32 -mtt-init-code -fdump-tree-rvtt_init_code" }

// Thread-local objects are initialized by the rvtt_init_tdata call,
// the others by the rvtt_init_data call.

[[gnu::rvtt_init_data]] void init_shared ();
[[gnu::rvtt_init_tdata]] void init_thread ();

int shared = 5;
thread_local int mine = 6;
thread_local int scratch[12];

[[gnu::noinline]] int
use (int i)
{
  scratch[i] += shared + mine;
  return scratch[i];
}

int
_start (int first)
{
  if (first)
    init_shared ();
  init_thread ();
  return use (1);
}

// { dg-final { scan-tree-dump "rvtt_init_data in \[^\n\]*: 1 objects, 4 bytes, 0 images" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "rvtt_init_data call: 1 stores, 0 loops" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "rvtt_init_tdata in \[^\n\]*: 2 objects, 52 bytes, 0 images" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "rvtt_init_tdata call: 1 stores, 1 loops" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "loop: 3 passes of 4 words" "rvtt_init_code" } }
// { dg-final { scan-assembler "\\.section\t\\.tbss\\.tt_init_code\\.clear,\"awT\",@nobits" } }
// { dg-final { scan-assembler "\\.section\t\\.tbss\\.tt_init_code\\.copy,\"awT\",@nobits" } }
// { dg-final { scan-assembler-not "\\.section\t\\.tdata" } }
// { dg-final { scan-assembler-not "\\.section\t\\.s?data" } }
