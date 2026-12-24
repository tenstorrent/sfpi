// { dg-do compile }
// { dg-options "-O2 -mcpu=tt-wh -fdump-rtl-expand" }

// As init-code-9.C, for a read through the alias that merging two
// identical objects makes: it must not be taken for a read of
// read-only memory either.

[[gnu::rvtt_init_data]] void init_data ();

static const int t1[4] = {11, 22, 33, 44};
static const int t2[4] = {11, 22, 33, 44};

[[gnu::noinline]] const int *
other ()
{
  return t1;
}

int
_start (int k)
{
  init_data ();
  return t2[k & 3] + *other ();
}

// { dg-final { scan-rtl-dump-not "mem/u" "expand" } }
