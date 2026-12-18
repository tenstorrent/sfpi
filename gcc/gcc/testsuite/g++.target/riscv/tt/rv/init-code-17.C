// { dg-do compile }
// { dg-options "-O2 -mcpu=tt-wh -fdump-tree-rvtt_init_code" }

// A weak definition may be replaced by another one at link time, and
// the stores would then go to that one.  It is left alone, unless the
// linker has said (with LTO) that it is the definition used.

[[gnu::rvtt_init_data]] void init_data ();

[[gnu::weak]] int maybe = 11;
int plain = 4;

[[gnu::noinline]] int
use (int i)
{
  return maybe + plain + i;
}

int
_start ()
{
  init_data ();
  return use (3);
}

// { dg-final { scan-tree-dump "maybe: left alone, another definition may replace it" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "plain: 4 bytes, values" "rvtt_init_code" } }
