// { dg-do compile }
// { dg-options "-O2 -mcpu=tt-wh -fchecking=2 -fdump-tree-rvtt_init_code" }

// Blocks that are larger than the range of a section anchor, with a
// one-byte object at the start and a part word at the end.

[[gnu::rvtt_init_data]] void init_data ();

bool first_flag;
int big[1500];
short tail_s;
char tail_c;
unsigned char first_c = 7;
int tab[1100] = {1, 2, 3};
char name[7] = "abcdef";

[[gnu::noinline]] int
use (int i)
{
  first_flag ^= 1;
  first_c++;
  tail_s++;
  tail_c++;
  name[i]++;
  return big[i]++ + tab[i]++;
}

int
_start (int n)
{
  init_data ();
  return use (n) + first_flag + first_c + tail_c + name[1];
}

// { dg-final { scan-tree-dump "block \\.bss\\.tt_init_code\\.clear: 60\[0-9\]\[0-9\] bytes, 4 objects, cleared" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "block \\.bss\\.tt_init_code\\.copy: 44\[0-9\]\[0-9\] bytes, 3 objects, copied" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "rvtt_init_data call: \[0-9\] stores, 2 loops" "rvtt_init_code" } }
// { dg-final { scan-assembler-times "\tbne\t" 2 } }
