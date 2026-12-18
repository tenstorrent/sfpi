// { dg-do compile }
// { dg-options "-O2 -mcpu=tt-wh -fchecking=2 -fdump-tree-rvtt_init_code" }

// A block is cleared or copied as a whole, with the padding between
// its objects, and what does not fill a word at its end is stored by
// smaller pieces.

[[gnu::rvtt_init_data]] void init_data ();

long long wide = 5;
int values[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
short level = 7;
unsigned char last = 9;
char name[5] = "abcd";

char buffer[37];
bool done;
long long total;
short count;

[[gnu::noinline]] int
use (int i)
{
  total += wide + values[i] + buffer[i] + name[i];
  count += level;
  done = last;
  return total + count + done;
}

int
_start ()
{
  init_data ();
  return use (3);
}

// buffer, count, total and done, 49 bytes: 3 passes of 4 words and a
// byte.  values, name, last, level and wide, 56 bytes: 4 passes of 3
// words and 2 words.
// { dg-final { scan-tree-dump "block \\.bss\\.tt_init_code\\.clear: 49 bytes, 4 objects, cleared" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "block \\.bss\\.tt_init_code\\.copy: 56 bytes, 5 objects, copied" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "loop: 3 passes of 4 words" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "loop: 4 passes of 3 words" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "9 objects, 104 bytes, 5 images" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "rvtt_init_data call: 3 stores, 2 loops" "rvtt_init_code" } }
// { dg-final { scan-assembler-times "\tsb\tzero," 1 } }
// { dg-final { scan-assembler-times "\tbne\t" 2 } }
// { dg-final { scan-assembler-not "\\.section\t\\.s?data" } }
