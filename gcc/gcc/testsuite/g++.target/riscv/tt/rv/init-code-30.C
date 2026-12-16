// { dg-do compile }
// { dg-options "-O2 -mcpu=tt-wh -fchecking=2 -fdump-tree-rvtt_init_code" }

// The user has put an object of his own in the section of the block's
// image, so the image is not laid out as the objects are.  Each object
// is then copied from its own image.

[[gnu::rvtt_init_data]] void init_data ();

[[gnu::section (".tt_init_image.copy")]] extern const int mine[3];
const int mine[3] = {41, 42, 43};
static int table[12] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
static char c1 = 7;
static short h1 = 300;
static int w1 = 0x12345678;
static const int *volatile vp = mine;

[[gnu::noinline]] int
use (int i)
{
  return table[i]++ + c1++ + h1++ + w1++ + vp[i & 1] + mine[i & 1];
}

int
_start (int n)
{
  init_data ();
  return use (n & 7) + table[11] + c1 + h1 + w1;
}

// { dg-final { scan-tree-dump-not "block " "rvtt_init_code" } }
// { dg-final { scan-tree-dump "table: 48 bytes, image" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "w1: 4 bytes, image" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "5 objects, 59 bytes, 5 images" "rvtt_init_code" } }
// { dg-final { scan-assembler "w1\\.tt_init:\n\t\\.word\t305419896\n" } }
