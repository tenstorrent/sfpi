// { dg-do link }
// { dg-require-effective-target lto }
// { dg-options "-O2 -flto -flto-partition=one -mcpu=tt-wh -nostartfiles -nostdlib -fdump-tree-rvtt_init_code" }

// The intended use: a whole program, link-time optimized in one
// partition.  seed is only read, so it is folded away; counter is the
// one object left, and it is initialized at link time.

[[gnu::rvtt_init_data]] void init_data ();

int counter;
int seed = 0x1234;

[[gnu::noinline]] int
use (int i)
{
  counter += seed + i;
  return counter;
}

extern "C" int
_start ()
{
  init_data ();
  return use (3);
}

// { dg-final { scan-ltrans-tree-dump "counter: 4 bytes, zero" "rvtt_init_code" } }
// { dg-final { scan-ltrans-tree-dump "1 objects, 4 bytes, 0 images" "rvtt_init_code" } }
