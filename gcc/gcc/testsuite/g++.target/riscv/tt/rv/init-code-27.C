// { dg-do compile }
// { dg-options "-O2 -mcpu=tt-wh -fdump-tree-rvtt_init_code" }

// An object with the retain attribute needs a section of its own
// kind.  It is left alone, and the others still share a loop.

[[gnu::rvtt_init_data]] void init_data ();
int use ();

[[gnu::used]] int a[9], b[9], c[9];
[[gnu::retain, gnu::used]] int keep;

int
_start ()
{
  init_data ();
  return use ();
}

// { dg-final { scan-tree-dump "keep: left alone, it has the retain attribute" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "block \\.bss\\.tt_init_code\\.clear: 108 bytes, 3 objects, cleared" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "rvtt_init_data call: 3 stores, 1 loops" "rvtt_init_code" } }
