// { dg-do link }
// { dg-require-effective-target lto }
// { dg-options "-O2 -flto -flto-partition=one -mcpu=tt-qsr32 -nostartfiles -nostdlib -fdump-tree-rvtt_init_code" }

// Link-time optimization with blocks of both kinds, and the address of
// an ordinary object in the image of the thread-local block.

[[gnu::rvtt_init_data]] void init_data ();
[[gnu::rvtt_init_tdata]] void init_tdata ();

thread_local int ta[9], tb[9], tc[9] = {1, 2, 3};
thread_local int ts = 5;
thread_local char tflag = 1;
thread_local short th;
int g[9];
int gi[10] = {9, 8, 7};
char gc = 3;
int *gp = &gi[2];
thread_local int *tgp = &g[3];

[[gnu::noinline]] int
use (int i)
{
  return (ta[i]++ + tb[i]++ + tc[i]++ + ts++ + g[i]++ + gi[i]++ + tflag++
	  + th++ + gc++ + *gp + *tgp);
}

extern "C" int
_start (int n)
{
  init_data ();
  init_tdata ();
  int r = ts + tflag + th + gc + gi[n] + tc[n];
  return use (3) + r;
}

// { dg-final { scan-ltrans-tree-dump "block \\.bss\\.tt_init_code\\.copy: \[0-9\]+ bytes, 2 objects, copied" "rvtt_init_code" } }
// { dg-final { scan-ltrans-tree-dump "block \\.tbss\\.tt_init_code\\.clear: \[0-9\]+ bytes, 3 objects, cleared" "rvtt_init_code" } }
// { dg-final { scan-ltrans-tree-dump "block \\.tbss\\.tt_init_code\\.copy: \[0-9\]+ bytes, 4 objects, copied" "rvtt_init_code" } }
// { dg-final { scan-ltrans-tree-dump-times "__asm__ __volatile__\\(\"\" :  :  : \"memory\"\\)" 4 "rvtt_init_code" } }
