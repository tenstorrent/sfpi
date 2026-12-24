// { dg-do link }
// { dg-require-effective-target lto }
// { dg-options "-O2 -flto -flto-partition=one -mcpu=tt-wh -nostartfiles -nostdlib -fdump-tree-rvtt_init_code" }

// The intended use, with blocks: link-time optimization makes the
// objects local, and _start reads them straight after the call.

[[gnu::rvtt_init_data]] void init_data ();

unsigned char a = 1, b = 2, c = 3, d = 4, e = 5, f = 6, g = 7, h = 8;
bool p, q, r, s, t, u;
int table[12] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
int work[10];

[[gnu::noinline]] int
use (int i)
{
  p ^= 1; q ^= 1; r ^= 1; s ^= 1; t ^= 1; u ^= 1;
  a += i; b += i; c += i; d += i; e += i; f += i; g += i; h += i;
  work[i & 7] += table[i & 7]++;
  return a;
}

extern "C" int
_start (int n)
{
  init_data ();
  int v = a + b + c + d + e + f + g + h + p + q + r + s + t + u + table[n & 7];
  return use (v) + work[n & 7];
}

// { dg-final { scan-ltrans-tree-dump "block \\.bss\\.tt_init_code\\.clear: 4\[0-9\] bytes, 7 objects, cleared" "rvtt_init_code" } }
// { dg-final { scan-ltrans-tree-dump "block \\.bss\\.tt_init_code\\.copy: 5\[0-9\] bytes, 9 objects, copied" "rvtt_init_code" } }
// { dg-final { scan-ltrans-tree-dump "rvtt_init_data call: \[0-9\] stores, 2 loops" "rvtt_init_code" } }
// The block code is between two fences.
// { dg-final { scan-ltrans-tree-dump-times "__asm__ __volatile__\\(\"\" :  :  : \"memory\"\\)" 2 "rvtt_init_code" } }
