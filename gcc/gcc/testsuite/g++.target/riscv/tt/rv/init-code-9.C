// { dg-do compile }
// { dg-options "-O2 -mcpu=tt-wh -mtt-init-code -fdump-rtl-expand" }

// A const object that a function compiled earlier refers to already
// has RTL that says it is read-only.  Reads of read-only memory are
// taken not to depend on any store, so a read in the function with the
// call could be moved in front of the stores that initialize it.

[[gnu::rvtt_init_data]] void init_data ();

extern const int table[4];
const int table[4] = {11, 22, 33, 44};

[[gnu::noinline]] const int *
other ()
{
  return table;
}

int
_start (int i)
{
  init_data ();
  return table[i & 3] + *other ();
}

// { dg-final { scan-rtl-dump-not "mem/u" "expand" } }
