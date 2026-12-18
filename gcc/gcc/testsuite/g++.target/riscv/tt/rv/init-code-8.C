// { dg-do compile }
// { dg-options "-O0 -mcpu=tt-wh -fchecking=2 -fdump-tree-rvtt_init_code" }

// Without optimization, output is in source order.  The objects are
// taken out of that order, so that they are emitted after the function
// with the call; here an object and a function follow it in the source.
// There are no section anchors either, so each object is initialized on
// its own.

[[gnu::rvtt_init_data]] void init_data ();

int counter = 5;
int big[13];
extern const int table[11];
const int table[11] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};

int late_use (int);

int
_start ()
{
  init_data ();
  return late_use (3);
}

int after = 7;

int
late_use (int i)
{
  counter += big[i] + table[i] + after;
  return counter;
}

// { dg-final { scan-tree-dump "counter: 4 bytes, values" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "after: 4 bytes, values" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "4 objects, 104 bytes, 1 images" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "rvtt_init_data call: 5 stores, 2 loops" "rvtt_init_code" } }
// { dg-final { scan-assembler-not "init_data" } }
// { dg-final { scan-assembler-not "\\.section\t\\.s?data" } }
// { dg-final { scan-assembler-not "\\.section\t\\.s?rodata" } }
// { dg-final { scan-assembler-not "\t\\.data" } }
// { dg-final { scan-assembler-not "\t\\.bss\n" } }
