// { dg-do compile }
// { dg-options "-std=c++17 -O2 -mcpu=tt-wh -mtt-init-code -fdump-tree-rvtt_init_code" }

// Without whole-program optimization, objects in a comdat group stay
// where the group puts them.

[[gnu::rvtt_init_data]] void init_data ();

inline int shared = 3;
int plain = 4;

[[gnu::noinline]] int
use (int i)
{
  return shared + plain + i;
}

int
_start ()
{
  init_data ();
  return use (3);
}

// { dg-final { scan-tree-dump "shared: left alone, it is in a comdat group" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "plain: 4 bytes, values" "rvtt_init_code" } }
