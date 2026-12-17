// Let's hope this is not too fragile
// { dg-options "-mcpu=tt-bh-tensix -O2 -fno-exceptions -fno-rtti -fno-tree-ccp -fno-tree-fre -fno-tree-forwprop -fno-tree-dominator-opts -fno-tree-copy-prop -fno-tree-vrp -fno-tree-pre -fno-code-hoisting -fno-tree-sink -fno-tree-dce -fno-tree-dse -fno-tree-ter -fno-tree-sra -fno-tree-ch -fno-tree-slsr -fno-tree-reassoc -fno-tree-phiprop -fno-tree-bit-ccp -fdump-rtl-expand" }
// { dg-final { check-function-bodies "**" "" } }

// It's dynamic at RTL expansion, but not at assembly emission

extern volatile unsigned long ibuf[];

void foo (unsigned n) {
  unsigned a = n, b = n, v = a - b + 0x8f000000;

  __builtin_rvtt_ttinsn (ibuf, v, 0, 0, 0);
}
// { dg- final { scan-rtl-dump {\(reg[^\n]*\)\s*\] UNSPECV_TTINSN} "expand" } }
/*
**_Z3fooj:
	.ttinsn	-1895825408
**	lui	a5,%hi\(ibuf\)
**	li	a4,-1895825408
**	.ttinsn	-1895825408 # \[%lo\(ibuf\)\(a5\)\] = a4
**	ret
*/
