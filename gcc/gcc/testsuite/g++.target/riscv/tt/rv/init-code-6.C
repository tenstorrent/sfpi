// { dg-do compile }
// { dg-options "-O2 -mcpu=tt-wh -mtt-init-code -fdump-tree-rvtt_init_code" }

// The size is known, so a loop needs no tail code: the words that do
// not fill a pass are stored one by one after it.

[[gnu::rvtt_init_data]] void init_data ();

int big[13];
char text[24];
extern const int table[11];
const int table[11] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};

[[gnu::noinline]] int
use (int i)
{
  big[i] += table[i] + text[i];
  return big[i];
}

int
_start ()
{
  init_data ();
  return use (3);
}

// big and text, 19 words: 4 passes of 4 and 3 stores; table, 11 words:
// 3 passes of 3 and 2 stores.
// { dg-final { scan-tree-dump "block \\.bss\\.tt_init_code\\.clear: 76 bytes, 2 objects, cleared" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "block \\.bss\\.tt_init_code\\.copy: 44 bytes, 1 objects, copied" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "loop: 4 passes of 4 words" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "loop: 3 passes of 3 words" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "3 objects, 120 bytes, 1 images" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "rvtt_init_data call: 5 stores, 2 loops" "rvtt_init_code" } }
