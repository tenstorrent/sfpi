// { dg-do compile }
// { dg-options "-O2 -fno-section-anchors -mcpu=tt-wh -fdump-tree-rvtt_init_code" }

// Without section anchors, objects are not laid out in blocks, and each
// is initialized on its own: by stores, or by a loop if it is large.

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

// { dg-final { scan-tree-dump "counter: 4 bytes, zero" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "seed: 4 bytes, values" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "flag: 1 bytes, values" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "big: 128 bytes, zero" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "table: 64 bytes, image" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "ptr: 4 bytes, address" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "two: 8 bytes, values" "rvtt_init_code" } }
// { dg-final { scan-tree-dump-not "unused" "rvtt_init_code" } }
// big is cleared four words per pass; table is copied three words per
// pass, and its sixteenth word is stored after the loop.
// { dg-final { scan-tree-dump "7 objects, 213 bytes, 1 images" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "rvtt_init_data call: 7 stores, 2 loops" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "loop: 8 passes of 4 words" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "loop: 5 passes of 3 words" "rvtt_init_code" } }

// No call remains, nothing is left in an initialized data section,
// and the image is the only read-only data.
// { dg-final { scan-assembler-not "init_data" } }
// { dg-final { scan-assembler-not "\\.section\t\\.s?data" } }
// { dg-final { scan-assembler-not "\\.section\t\\.s?rodata" } }
// { dg-final { scan-assembler-not "\t\\.data" } }
// { dg-final { scan-assembler "\\.section\t\\.tt_init_image,\"a\"" } }
// { dg-final { scan-assembler "\\.section\t\\.bss\\.tt_init_code\\.clear,\"aw\",@nobits" } }
// { dg-final { scan-assembler "\\.section\t\\.bss\\.tt_init_code\\.copy,\"aw\",@nobits" } }
// { dg-final { scan-assembler "li\t\[a-z0-9\]+,305418240" } }
