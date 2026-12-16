// { dg-do compile }
// { dg-options "-O2 -mcpu=tt-wh -fchecking=2 -fdump-tree-rvtt_init_code" }

// Sizes that are a part word more than a whole number of passes.

[[gnu::rvtt_init_data]] void init_data ();

char buffer[45];
char name[33] = "0123456789abcdef0123456789abcdef";

[[gnu::noinline]] int
use (int i)
{
  buffer[i] += name[i];
  return buffer[i];
}

int
_start ()
{
  init_data ();
  return use (3);
}

// buffer: 2 passes of 4 words, 3 words and a byte.  name: 2 passes of
// 3 words, 2 words and a byte.
// { dg-final { scan-tree-dump "block \\.bss\\.tt_init_code\\.clear: 45 bytes, 1 objects, cleared" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "block \\.bss\\.tt_init_code\\.copy: 33 bytes, 1 objects, copied" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "loop: 2 passes of 4 words" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "loop: 2 passes of 3 words" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "rvtt_init_data call: 7 stores, 2 loops" "rvtt_init_code" } }
