// Let's hope this is not too fragile
// { dg-options "-mcpu=tt-qsr32-tensix -O2 -fno-exceptions -fno-rtti -fno-tree-ccp -fno-tree-fre -fno-tree-forwprop -fno-tree-dominator-opts -fno-tree-copy-prop -fno-tree-vrp -fno-tree-pre -fno-code-hoisting -fno-tree-sink -fno-tree-dce -fno-tree-dse -fno-tree-ter -fno-tree-sra -fno-tree-ch -fno-tree-slsr -fno-tree-reassoc -fno-tree-phiprop -fno-tree-bit-ccp -fdump-rtl-expand" }

// It's dynamic at RTL expansion, but not at assembly emission
// { dg-final { check-function-bodies "**" "" } }

extern volatile unsigned long ibuf[];

// { dg-final { scan-rtl-dump-times {\(reg[^\n]*\)\s*\(const_int [^\n]*\s*\] UNSPECV_SFPLOADSRCS\)} 2 "expand" } }
void sfploadsrcs (unsigned n) {
  unsigned a = n, b = n, v = a - b + 0x123;

  auto r = __builtin_rvtt_sfploadsrcs (ibuf, v, 0, 0, 0, 0, 0);
  __builtin_rvtt_sfpwritelreg (r, 0);
}
/*
**_Z11sfploadsrcsj:
**	SFPLOAD	L0, 291, 0, 0, 1, 0
**	# WRITE L0
**	ret
*/

void sfploadsrcs_lv (unsigned n) {
  unsigned a = n, b = n, v = a - b + 0x123;

  auto lv = __builtin_rvtt_sfpreadlreg (0);
  auto r = __builtin_rvtt_sfploadsrcs_lv (ibuf, lv, v, 0, 0, 0, 0, 0);
  __builtin_rvtt_sfpwritelreg (r, 0);
}
/*
**_Z14sfploadsrcs_lvj:
**	# READ L0
**	SFPLOAD	L0, 291, 0, 0, 1, 0	# LV:L0
**	# WRITE L0
**	ret
*/

// { dg-final { scan-rtl-dump-times {\(reg[^\n]*\)\s*\(const_int [^\n]*\s*\] UNSPECV_SFPSTORESRCS\)} 1 "expand" } }
void sfpstoresrcs (unsigned n) {
  auto r = __builtin_rvtt_sfpreadlreg (0);
  unsigned a = n, b = n, v = a - b + 0x123;

  __builtin_rvtt_sfpstoresrcs (ibuf, r, v, 0, 0, 0, 0, 0);
}
/*
**_Z12sfpstoresrcsj:
**	# READ L0
**	SFPSTORE	L0, 291, 0, 0, 1, 0
**	ret
*/
