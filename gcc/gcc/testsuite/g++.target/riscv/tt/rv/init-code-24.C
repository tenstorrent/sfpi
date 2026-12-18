// { dg-do compile }
// { dg-options "-O2 -mcpu=tt-wh -fdump-tree-rvtt_init_code" }

// The objects of a block are written through a pointer.  A read that
// follows in the same function must stay behind those stores, also for
// objects whose address is never taken, which no pointer is otherwise
// taken to reach.

[[gnu::rvtt_init_data]] void init_data ();

static unsigned char a = 1, b = 2, c = 3, d = 4, e = 5, f = 6, g = 7, h = 8,
		     i = 9, j = 10, k = 11, l = 12;
static int z1, z2, z3, z4, z5, z6, z7, z8, z9, z10;

[[gnu::noinline]] void
change (int n)
{
  a += n; b += n; c += n; d += n; e += n; f += n;
  g += n; h += n; i += n; j += n; k += n; l += n;
  z1 += n; z2 += n; z3 += n; z4 += n; z5 += n;
  z6 += n; z7 += n; z8 += n; z9 += n; z10 += n;
}

int
_start (int n)
{
  init_data ();
  int r = (a + 2 * b + 3 * c + 4 * d + 5 * e + 6 * f + 7 * g + 8 * h + 9 * i
	   + 10 * j + 11 * k + 12 * l
	   + z1 + z2 + z3 + z4 + z5 + z6 + z7 + z8 + z9 + z10);
  change (n);
  return r + a + z10;
}

// { dg-final { scan-tree-dump "block \\.bss\\.tt_init_code\\.clear: 40 bytes, 10 objects, cleared" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "block \\.bss\\.tt_init_code\\.copy: 12 bytes, 12 objects, copied" "rvtt_init_code" } }
// In _start, no store through a register follows a read of one of the
// objects.
// { dg-final { scan-assembler-not "_startv?i?:(?:(?!\t\\.size)\[^\n\]*\n)*\tl(?:bu|w)\t\[^\n\]*%lo\\(_ZL\[^\n\]*\n(?:(?!\t\\.size)\[^\n\]*\n)*\ts\[wbh\]\t\[a-z0-9\]+,\[0-9\]+\\(a\[0-9\]\\)" } }
