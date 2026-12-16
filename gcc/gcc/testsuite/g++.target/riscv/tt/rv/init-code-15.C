// { dg-do compile }
// { dg-options "-O2 -mcpu=tt-wh -fdump-tree-rvtt_init_code" }

// Identical read-only objects are merged: one becomes an alias of the
// other.  The object is initialized once, and the alias is not taken
// for an object that was left out.

[[gnu::rvtt_init_data]] void init_data ();

static const int t1[12] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
static const int t2[12] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};

[[gnu::noinline]] int
use1 (int i)
{
  return t1[i];
}

[[gnu::noinline]] int
use2 (int i)
{
  return t2[i];
}

int
_start (int i)
{
  init_data ();
  return use1 (i) + use2 (i + 1);
}

// { dg-final { scan-tree-dump "1 objects, 48 bytes, 1 images" "rvtt_init_code" } }
// { dg-final { scan-assembler-not "init_data" } }
