// { dg-do compile }
// { dg-options "-O2 -mcpu=tt-wh -fdump-tree-rvtt_init_code" }

// Static-storage objects are initialized by code generated in place
// of the call to the rvtt_init_data function.  This is the default.

#ifndef __riscv_tt_init_code
#error "feature macro missing"
#endif

[[gnu::rvtt_init_data]] void init_data ();

int counter;
int seed = 0x12345678;
unsigned char flag = 1;
static int unused = 7;
int big[32];
extern const int table[16];
const int table[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
int *ptr = &counter;
struct pair { short a; char b; int c; };
pair two = {-2, 3, 400};

[[gnu::noinline]] int
use (int i)
{
  counter += seed + flag + big[i] + table[i] + *ptr + two.a + two.b + two.c;
  return counter;
}

int
_start ()
{
  init_data ();
  return use (3);
}

// The objects with a zero initializer make up one block, which is
// cleared four words per pass, and the others another, which is copied
// from its image three words per pass.  The thirty-third word of the
// first is stored after its loop.
// { dg-final { scan-tree-dump "block \\.bss\\.tt_init_code\\.clear: 132 bytes, 2 objects, cleared" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "block \\.bss\\.tt_init_code\\.copy: 84 bytes, 5 objects, copied" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "counter: 4 bytes, cleared with the block" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "big: 128 bytes, cleared with the block" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "seed: 4 bytes, copied with the block" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "flag: 1 bytes, copied with the block" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "table: 64 bytes, copied with the block" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "ptr: 4 bytes, copied with the block" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "two: 8 bytes, copied with the block" "rvtt_init_code" } }
// { dg-final { scan-tree-dump-not "unused" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "7 objects, 213 bytes, 5 images" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "rvtt_init_data call: 1 stores, 2 loops" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "loop: 8 passes of 4 words" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "loop: 7 passes of 3 words" "rvtt_init_code" } }

// No call remains, nothing is left in an initialized data section,
// the image is the only read-only data, and the two loops are the only
// branches of _start.
// { dg-final { scan-assembler-not "init_data" } }
// { dg-final { scan-assembler-not "\\.section\t\\.s?data" } }
// { dg-final { scan-assembler-not "\\.section\t\\.s?rodata" } }
// { dg-final { scan-assembler-not "\t\\.data" } }
// { dg-final { scan-assembler "\\.section\t\\.tt_init_image\\.copy,\"a\"" } }
// { dg-final { scan-assembler "\\.section\t\\.bss\\.tt_init_code\\.clear,\"aw\",@nobits" } }
// { dg-final { scan-assembler "\\.section\t\\.bss\\.tt_init_code\\.copy,\"aw\",@nobits" } }
// { dg-final { scan-assembler "\\.word\t305419896" } }
// { dg-final { scan-assembler-times "\tbne\t" 2 } }
// The image is in L1, where loads take longer: both pointers are
// advanced between the loads and the stores of a pass.
// { dg-final { scan-assembler "\tlw\t\[^\n\]*\n\tlw\t\[^\n\]*\n\tlw\t\[^\n\]*\n\taddi\t\[^\n\]*\n\taddi\t\[^\n\]*\n\tsw\t" } }
