// Let's hope this is not too fragile
// { dg-options "-mcpu=tt-bh-tensix -O2 -fno-exceptions -fno-rtti -fno-tree-ccp -fno-tree-fre -fno-tree-forwprop -fno-tree-dominator-opts -fno-tree-copy-prop -fno-tree-vrp -fno-tree-pre -fno-code-hoisting -fno-tree-sink -fno-tree-dce -fno-tree-dse -fno-tree-ter -fno-tree-sra -fno-tree-ch -fno-tree-slsr -fno-tree-reassoc -fno-tree-phiprop -fno-tree-bit-ccp -fdump-rtl-expand" }

// It's dynamic at RTL expansion, but not at assembly emission
// { dg-final { check-function-bodies "**" "" } }

extern volatile unsigned long ibuf[];

// Two from the sfploadi tests, four from the sfpsetman tests below.
// { dg-final { scan-rtl-dump-times {\(reg[^\n]*\)\s*\(const_int [^\n]*\)\s*\] UNSPECV_SFPLOADI} 6 "expand" } }
void sfploadi (unsigned n) {
  unsigned a = n, b = n, v = a - b + 0x123;

  auto r = __builtin_rvtt_sfploadi (ibuf, v, 0, 0, 0);
    __builtin_rvtt_sfpwritelreg (r, 0);
}
/*
**_Z8sfploadij:
**	SFPLOADI	L0, 291, 0
**	# WRITE L0
**	ret
*/

void sfploadi_lv (unsigned n) {
  unsigned a = n, b = n, v = a - b + 0x123;

  auto lv = __builtin_rvtt_sfpreadlreg (0);
  auto r = __builtin_rvtt_sfploadi_lv (ibuf, lv, v, 0, 0, 0);
  __builtin_rvtt_sfpwritelreg (r, 0);
}
/*
**_Z11sfploadi_lvj:
**	# READ L0
**	SFPLOADI	L0, 291, 0	# LV:L0
**	# WRITE L0
**	ret
*/

// { dg-final { scan-rtl-dump-times {\(reg[^\n]*\)\s*\(const_int [^\n]*\s*\] UNSPECV_SFPLOAD\)} 2 "expand" } }
void sfpload (unsigned n) {
  unsigned a = n, b = n, v = a - b + 0x123;

  auto r = __builtin_rvtt_sfpload (ibuf, v, 0, 0, 0, 0);
  __builtin_rvtt_sfpwritelreg (r, 0);
}
/*
**_Z7sfploadj:
**	SFPLOAD	L0, 291, 0, 0
**	# WRITE L0
**	ret
*/

void sfpload_lv (unsigned n) {
  unsigned a = n, b = n, v = a - b + 0x123;

  auto lv = __builtin_rvtt_sfpreadlreg (0);
  auto r = __builtin_rvtt_sfpload_lv (ibuf, lv, v, 0, 0, 0, 0);
  __builtin_rvtt_sfpwritelreg (r, 0);
}
/*
**_Z10sfpload_lvj:
**	# READ L0
**	SFPLOAD	L0, 291, 0, 0	# LV:L0
**	# WRITE L0
**	ret
*/

// { dg-final { scan-rtl-dump-times {\(reg[^\n]*\)\s*\(const_int [^\n]*\s*\] UNSPECV_SFPSTORE\)} 1 "expand" } }
void sfpstore (unsigned n) {
  auto r = __builtin_rvtt_sfpreadlreg (0);
  unsigned a = n, b = n, v = a - b + 0x123;

  __builtin_rvtt_sfpstore (ibuf, r, v, 0, 0, 0, 0);
}
/*
**_Z8sfpstorej:
**	# READ L0
**	SFPSTORE	L0, 291, 0, 0
**	ret
*/

// The immediate is shifted into the instruction word; 0x120 << 8 is
// a single lui, so cse folds the shift and combine can then
// propagate the constant into the SFPMULI/SFPADDI insn.  An immediate
// such as 0x123 stays dynamic, see #71399.
// { dg-final { scan-rtl-dump-times {\(reg[^\n]*\)\s*\(const_int [^\n]*\s*\] UNSPECV_SFPMULI\)} 2 "expand" } }
void sfpmuli (unsigned n) {
  auto r = __builtin_rvtt_sfpreadlreg (0);
  unsigned a = n, b = n, v = a - b + 0x120;

  r = __builtin_rvtt_sfpmuli (ibuf, r, v, 0, 0, 0);
  __builtin_rvtt_sfpwritelreg (r, 0);
}
/*
**_Z7sfpmulij:
**	# READ L0
**	SFPMULI	L0, 288, 0
**	# WRITE L0
**	ret
*/

void sfpmuli_lv (unsigned n) {
  auto r = __builtin_rvtt_sfpreadlreg (0);
  unsigned a = n, b = n, v = a - b + 0x120;

  r = __builtin_rvtt_sfpmuli_lv (ibuf, r, r, v, 0, 0, 0);
  __builtin_rvtt_sfpwritelreg (r, 0);
}
/*
**_Z10sfpmuli_lvj:
**	# READ L0
**	SFPMULI	L0, 288, 0	# LV:L0
**	# WRITE L0
**	ret
*/

// { dg-final { scan-rtl-dump-times {\(reg[^\n]*\)\s*\(const_int [^\n]*\s*\] UNSPECV_SFPADDI\)} 2 "expand" } }
void sfpaddi (unsigned n) {
  auto r = __builtin_rvtt_sfpreadlreg (0);
  unsigned a = n, b = n, v = a - b + 0x120;

  r = __builtin_rvtt_sfpaddi (ibuf, r, v, 0, 0, 0);
  __builtin_rvtt_sfpwritelreg (r, 0);
}
/*
**_Z7sfpaddij:
**	# READ L0
**	SFPADDI	L0, 288, 0
**	# WRITE L0
**	ret
*/

void sfpaddi_lv (unsigned n) {
  auto r = __builtin_rvtt_sfpreadlreg (0);
  unsigned a = n, b = n, v = a - b + 0x120;

  r = __builtin_rvtt_sfpaddi_lv (ibuf, r, r, v, 0, 0, 0);
  __builtin_rvtt_sfpwritelreg (r, 0);
}
/*
**_Z10sfpaddi_lvj:
**	# READ L0
**	SFPADDI	L0, 288, 0	# LV:L0
**	# WRITE L0
**	ret
*/

// { dg-final { scan-rtl-dump-times {\(reg[^\n]*\)\s*\(const_int [^\n]*\s*\] UNSPECV_SFPSETEXP\)} 2 "expand" } }
void sfpsetexp_i (unsigned n) {
  auto r = __builtin_rvtt_sfpreadlreg (0);
  unsigned a = n, b = n, v = a - b + 0x23;

  r = __builtin_rvtt_sfpsetexp_i (ibuf, r, v, 0, 0, 0);
  __builtin_rvtt_sfpwritelreg (r, 0);
}
/*
**_Z11sfpsetexp_ij:
**	# READ L0
**	SFPSETEXP	L0, L0, 35, 1
**	# WRITE L0
**	ret
*/

void sfpsetexp_i_lv (unsigned n) {
  auto r = __builtin_rvtt_sfpreadlreg (0);
  unsigned a = n, b = n, v = a - b + 0x23;

  r = __builtin_rvtt_sfpsetexp_i_lv (ibuf, r, r, v, 0, 0, 0);
  __builtin_rvtt_sfpwritelreg (r, 0);
}
/*
**_Z14sfpsetexp_i_lvj:
**	# READ L0
**	SFPSETEXP	L0, L0, 35, 1	# LV:L0
**	# WRITE L0
**	ret
*/

// A non-constant sfpsetman immediate is expanded to an sfploadi
// pair and sfpsetman_v before RTL, so it is never dynamic.
void sfpsetman_i (unsigned n) {
  auto r = __builtin_rvtt_sfpreadlreg (0);
  unsigned a = n, b = n, v = a - b + 0x123;

  r = __builtin_rvtt_sfpsetman_i (ibuf, r, v, 0, 0, 0);
  __builtin_rvtt_sfpwritelreg (r, 0);
}
/*
**_Z11sfpsetman_ij:
**	# READ L0
**	SFPLOADI	L1, 291, 2
**	SFPLOADI	L1, 0, 8	# LV:L1
**	SFPSETMAN	L1, L0, 0, 0
**	SFPMOV	L0, L1, 2
**	# WRITE L0
**	ret
*/

void sfpsetman_i_lv (unsigned n) {
  auto r = __builtin_rvtt_sfpreadlreg (0);
  unsigned a = n, b = n, v = a - b + 0x123;

  r = __builtin_rvtt_sfpsetman_i_lv (ibuf, r, r, v, 0, 0, 0);
  __builtin_rvtt_sfpwritelreg (r, 0);
}
/*
**_Z14sfpsetman_i_lvj:
**	# READ L0
**	SFPLOADI	L2, 291, 2
**	SFPLOADI	L2, 0, 8	# LV:L2
**	SFPMOV	L1, L0, 2
**	SFPMOV	L1, L2, 0	# LV:L1
**	SFPSETMAN	L1, L0, 0, 0	# LV:L1
**	SFPMOV	L0, L1, 2
**	# WRITE L0
**	ret
*/

// { dg-final { scan-rtl-dump-times {\(reg[^\n]*\)\s*\(const_int [^\n]*\s*\] UNSPECV_SFPSETSGN\)} 2 "expand" } }
void sfpsetsgn_i (unsigned n) {
  auto r = __builtin_rvtt_sfpreadlreg (0);
  unsigned a = n, b = n, v = a - b + 1;

  r = __builtin_rvtt_sfpsetsgn_i (ibuf, r, v, 0, 0, 0);
  __builtin_rvtt_sfpwritelreg (r, 0);
}
/*
**_Z11sfpsetsgn_ij:
**	# READ L0
**	SFPSETSGN	L0, L0, 1, 1
**	# WRITE L0
**	ret
*/

void sfpsetsgn_i_lv (unsigned n) {
  auto r = __builtin_rvtt_sfpreadlreg (0);
  unsigned a = n, b = n, v = a - b + 1;

  r = __builtin_rvtt_sfpsetsgn_i_lv (ibuf, r, r, v, 0, 0, 0);
  __builtin_rvtt_sfpwritelreg (r, 0);
}
/*
**_Z14sfpsetsgn_i_lvj:
**	# READ L0
**	SFPSETSGN	L0, L0, 1, 1	# LV:L0
**	# WRITE L0
**	ret
*/
