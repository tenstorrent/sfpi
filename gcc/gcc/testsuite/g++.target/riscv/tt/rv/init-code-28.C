// { dg-do compile }
// { dg-options "-O2 -mcpu=tt-qsr32 -fchecking=2 -fdump-tree-rvtt_init_code" }

// Thread-local objects are laid out in blocks of their own, which the
// rvtt_init_tdata call clears and copies.

[[gnu::rvtt_init_data]] void init_data ();
[[gnu::rvtt_init_tdata]] void init_tdata ();

thread_local int ta[9], tb[9], tc[9] = {1, 2, 3};
thread_local int ts = 5;
int g[9];

[[gnu::noinline]] int
use (int i)
{
  return ta[i]++ + tb[i]++ + tc[i]++ + ts++ + g[i]++;
}

int
_start ()
{
  init_data ();
  init_tdata ();
  return use (3);
}

// { dg-final { scan-tree-dump "block \\.bss\\.tt_init_code\\.clear: 36 bytes, 1 objects, cleared" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "rvtt_init_data call: 1 stores, 1 loops" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "block \\.tbss\\.tt_init_code\\.clear: 72 bytes, 2 objects, cleared" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "block \\.tbss\\.tt_init_code\\.copy: 40 bytes, 2 objects, copied" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "rvtt_init_tdata call: 3 stores, 2 loops" "rvtt_init_code" } }
// { dg-final { scan-assembler "\\.section\t\\.tt_init_image\\.tcopy,\"a\"" } }
// { dg-final { scan-assembler-not "\\.section\t\\.tdata" } }
// { dg-final { scan-assembler-not "\\.section\t\\.tbss\[,\t\]" } }
// The objects are reached from the thread pointer, each call's block
// code is between two fences, and the second image of the block has
// its contents although nothing refers to it.
// { dg-final { scan-assembler "%tprel_hi\\(\\.LANCHOR" } }
// { dg-final { scan-tree-dump-times "__asm__ __volatile__\\(\"\" :  :  : \"memory\"\\)" 4 "rvtt_init_code" } }
// { dg-final { scan-assembler "ts\\.tt_init:\n\t\\.word\t5\n" } }
