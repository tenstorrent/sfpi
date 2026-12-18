// { dg-do compile }
// { dg-options "-O2 -mcpu=tt-wh -fchecking=2 -fdump-tree-rvtt_init_code" }

// Many objects smaller than a word: the blocks are too small for a
// loop, but a store for each word of a block takes fewer instructions
// than a store for each object.

[[gnu::rvtt_init_data]] void init_data ();

unsigned char a = 1, b = 2, c = 3, d = 4, e = 5, f = 6, g = 7, h = 8, i = 9,
	      j = 10, k = 11, l = 12;
bool p, q, r, s, t, u;

[[gnu::noinline]] int
use ()
{
  p = a + b + c + d + e + f + g + h + i + j + k + l;
  q = r = s = t = u = p;
  return a;
}

int
_start ()
{
  init_data ();
  return use ();
}

// The six flags are cleared by a word and a half word, and the twelve
// bytes are copied by three words.
// { dg-final { scan-tree-dump "block \\.bss\\.tt_init_code\\.clear: 6 bytes, 6 objects, cleared" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "block \\.bss\\.tt_init_code\\.copy: 12 bytes, 12 objects, copied" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "18 objects, 18 bytes, 12 images" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "rvtt_init_data call: 5 stores, 0 loops" "rvtt_init_code" } }
// { dg-final { scan-assembler-times "\tsw\t" 4 } }
// { dg-final { scan-assembler-times "\tsh\tzero" 1 } }
