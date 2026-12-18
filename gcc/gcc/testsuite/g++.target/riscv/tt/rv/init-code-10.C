// { dg-do compile }
// { dg-options "-O2 -mcpu=tt-wh -mtt-init-code" }

// The image of an object has the object's size, which for an
// initialized flexible array member is more than its type's.

[[gnu::rvtt_init_data]] void init_data ();

struct msg { int n; const char *names[]; };
int a, b, c;
msg m1 = {3, {(const char *) &a, (const char *) &b, (const char *) &c}};
msg m2 = {2, {(const char *) &b, (const char *) &c}};

[[gnu::noinline]] int
use (int i)
{
  return m1.n + (m1.names[i] != 0) + m2.n + (m2.names[i] != 0);
}

int
_start ()
{
  init_data ();
  return use (1);
}

// { dg-final { scan-assembler "\\.size\tm1\\.tt_init, 16" } }
// { dg-final { scan-assembler "\\.size\tm2\\.tt_init, 12" } }
