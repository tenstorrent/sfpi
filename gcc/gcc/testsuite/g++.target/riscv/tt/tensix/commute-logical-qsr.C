// { dg-options "-mcpu=tt-qsr32-tensix -O2 -fno-exceptions -fno-rtti" }
// { dg-final { check-function-bodies "**" "" } }

// sfp{and,or,xor} source operands commute.  (a) With no incoming live
// value, the register allocator may swap the sources to avoid a copy.
// (b) With an incoming live value, the destination must start as that
// value, so the sources must not be swapped onto a dead operand.

namespace ands {

// a live after, b dead: reuse b's register
void comm_1 () {
  auto a = __builtin_rvtt_sfpreadlreg (0);
  auto b = __builtin_rvtt_sfpreadlreg (1);
  auto r = __builtin_rvtt_sfpand (a, b);
  __builtin_rvtt_sfpwritelreg (r, 2);
  __builtin_rvtt_sfpwritelreg (a, 3);
}
/*
**_ZN4ands6comm_1Ev:
**	# READ L0
**	# READ L1
**	SFPAND	L1, L0
**	SFPMOV	L2, L1, 2
**	# WRITE L2
**	SFPMOV	L3, L0, 2
**	# WRITE L3
**	ret
*/

// b live after, a dead: reuse a's register
void comm_2 () {
  auto a = __builtin_rvtt_sfpreadlreg (0);
  auto b = __builtin_rvtt_sfpreadlreg (1);
  auto r = __builtin_rvtt_sfpand (a, b);
  __builtin_rvtt_sfpwritelreg (r, 2);
  __builtin_rvtt_sfpwritelreg (b, 3);
}
/*
**_ZN4ands6comm_2Ev:
**	# READ L0
**	# READ L1
**	SFPAND	L0, L1
**	SFPMOV	L2, L0, 2
**	# WRITE L2
**	SFPMOV	L3, L1, 2
**	# WRITE L3
**	ret
*/

// live value a, still live after: must not reuse b's register
void lv_1 () {
  auto a = __builtin_rvtt_sfpreadlreg (0);
  auto b = __builtin_rvtt_sfpreadlreg (1);
  auto r = __builtin_rvtt_sfpand_lv (a, a, b);
  __builtin_rvtt_sfpwritelreg (r, 2);
  __builtin_rvtt_sfpwritelreg (a, 3);
}
/*
**_ZN4ands4lv_1Ev:
**	# READ L0
**	# READ L1
**	SFPMOV	L2, L0, 2
**	SFPAND	L2, L1	# LV:L2
**	# WRITE L2
**	SFPMOV	L3, L0, 2
**	# WRITE L3
**	ret
*/

void lv_2 () {
  auto a = __builtin_rvtt_sfpreadlreg (0);
  auto b = __builtin_rvtt_sfpreadlreg (1);
  auto r = __builtin_rvtt_sfpand_lv (a, b, a);
  __builtin_rvtt_sfpwritelreg (r, 2);
  __builtin_rvtt_sfpwritelreg (a, 3);
}
/*
**_ZN4ands4lv_2Ev:
**	# READ L0
**	# READ L1
**	SFPMOV	L2, L0, 2
**	SFPAND	L2, L1	# LV:L2
**	# WRITE L2
**	SFPMOV	L3, L0, 2
**	# WRITE L3
**	ret
*/

// Likewise, under predication
void lv_3 () {
  auto a = __builtin_rvtt_sfpreadlreg (0);
  auto b = __builtin_rvtt_sfpreadlreg (1);
  __builtin_rvtt_sfppushc (0);
  auto i = __builtin_rvtt_sfpxpred (0x15, 0);
  auto cond = __builtin_rvtt_sfpxcmp (a, b, 0x32);
  auto j = __builtin_rvtt_sfpxcond (0, i, cond);
  auto r = __builtin_rvtt_sfpand_lv (a, a, b);
  __builtin_rvtt_sfpxpred (0x10, j);
  __builtin_rvtt_sfppopc (0);
  __builtin_rvtt_sfpwritelreg (r, 2);
  __builtin_rvtt_sfpwritelreg (a, 3);
}
/*
**_ZN4ands4lv_3Ev:
**	# READ L0
**	# READ L1
**	SFPLE	L1, L0, 1, 1
**	SFPLE	L0, L1, 1, 1
**	SFPMOV	L2, L0, 2
**	SFPAND	L2, L1	# LV:L2
**	SFPENCC	3, 10
**	# WRITE L2
**	SFPMOV	L3, L0, 2
**	# WRITE L3
**	ret
*/

}

namespace ors {

// a live after, b dead: reuse b's register
void comm_1 () {
  auto a = __builtin_rvtt_sfpreadlreg (0);
  auto b = __builtin_rvtt_sfpreadlreg (1);
  auto r = __builtin_rvtt_sfpor (a, b);
  __builtin_rvtt_sfpwritelreg (r, 2);
  __builtin_rvtt_sfpwritelreg (a, 3);
}
/*
**_ZN3ors6comm_1Ev:
**	# READ L0
**	# READ L1
**	SFPOR	L1, L0
**	SFPMOV	L2, L1, 2
**	# WRITE L2
**	SFPMOV	L3, L0, 2
**	# WRITE L3
**	ret
*/

// b live after, a dead: reuse a's register
void comm_2 () {
  auto a = __builtin_rvtt_sfpreadlreg (0);
  auto b = __builtin_rvtt_sfpreadlreg (1);
  auto r = __builtin_rvtt_sfpor (a, b);
  __builtin_rvtt_sfpwritelreg (r, 2);
  __builtin_rvtt_sfpwritelreg (b, 3);
}
/*
**_ZN3ors6comm_2Ev:
**	# READ L0
**	# READ L1
**	SFPOR	L0, L1
**	SFPMOV	L2, L0, 2
**	# WRITE L2
**	SFPMOV	L3, L1, 2
**	# WRITE L3
**	ret
*/

// live value a, still live after: must not reuse b's register
void lv_1 () {
  auto a = __builtin_rvtt_sfpreadlreg (0);
  auto b = __builtin_rvtt_sfpreadlreg (1);
  auto r = __builtin_rvtt_sfpor_lv (a, a, b);
  __builtin_rvtt_sfpwritelreg (r, 2);
  __builtin_rvtt_sfpwritelreg (a, 3);
}
/*
**_ZN3ors4lv_1Ev:
**	# READ L0
**	# READ L1
**	SFPMOV	L2, L0, 2
**	SFPOR	L2, L1	# LV:L2
**	# WRITE L2
**	SFPMOV	L3, L0, 2
**	# WRITE L3
**	ret
*/

void lv_2 () {
  auto a = __builtin_rvtt_sfpreadlreg (0);
  auto b = __builtin_rvtt_sfpreadlreg (1);
  auto r = __builtin_rvtt_sfpor_lv (a, b, a);
  __builtin_rvtt_sfpwritelreg (r, 2);
  __builtin_rvtt_sfpwritelreg (a, 3);
}
/*
**_ZN3ors4lv_2Ev:
**	# READ L0
**	# READ L1
**	SFPMOV	L2, L0, 2
**	SFPOR	L2, L1	# LV:L2
**	# WRITE L2
**	SFPMOV	L3, L0, 2
**	# WRITE L3
**	ret
*/

// Likewise, under predication
void lv_3 () {
  auto a = __builtin_rvtt_sfpreadlreg (0);
  auto b = __builtin_rvtt_sfpreadlreg (1);
  __builtin_rvtt_sfppushc (0);
  auto i = __builtin_rvtt_sfpxpred (0x15, 0);
  auto cond = __builtin_rvtt_sfpxcmp (a, b, 0x32);
  auto j = __builtin_rvtt_sfpxcond (0, i, cond);
  auto r = __builtin_rvtt_sfpor_lv (a, a, b);
  __builtin_rvtt_sfpxpred (0x10, j);
  __builtin_rvtt_sfppopc (0);
  __builtin_rvtt_sfpwritelreg (r, 2);
  __builtin_rvtt_sfpwritelreg (a, 3);
}
/*
**_ZN3ors4lv_3Ev:
**	# READ L0
**	# READ L1
**	SFPLE	L1, L0, 1, 1
**	SFPLE	L0, L1, 1, 1
**	SFPMOV	L2, L0, 2
**	SFPOR	L2, L1	# LV:L2
**	SFPENCC	3, 10
**	# WRITE L2
**	SFPMOV	L3, L0, 2
**	# WRITE L3
**	ret
*/

}

namespace xors {

// a live after, b dead: reuse b's register
void comm_1 () {
  auto a = __builtin_rvtt_sfpreadlreg (0);
  auto b = __builtin_rvtt_sfpreadlreg (1);
  auto r = __builtin_rvtt_sfpxor (a, b);
  __builtin_rvtt_sfpwritelreg (r, 2);
  __builtin_rvtt_sfpwritelreg (a, 3);
}
/*
**_ZN4xors6comm_1Ev:
**	# READ L0
**	# READ L1
**	SFPXOR	L1, L0
**	SFPMOV	L2, L1, 2
**	# WRITE L2
**	SFPMOV	L3, L0, 2
**	# WRITE L3
**	ret
*/

// b live after, a dead: reuse a's register
void comm_2 () {
  auto a = __builtin_rvtt_sfpreadlreg (0);
  auto b = __builtin_rvtt_sfpreadlreg (1);
  auto r = __builtin_rvtt_sfpxor (a, b);
  __builtin_rvtt_sfpwritelreg (r, 2);
  __builtin_rvtt_sfpwritelreg (b, 3);
}
/*
**_ZN4xors6comm_2Ev:
**	# READ L0
**	# READ L1
**	SFPXOR	L0, L1
**	SFPMOV	L2, L0, 2
**	# WRITE L2
**	SFPMOV	L3, L1, 2
**	# WRITE L3
**	ret
*/

// live value a, still live after: must not reuse b's register
void lv_1 () {
  auto a = __builtin_rvtt_sfpreadlreg (0);
  auto b = __builtin_rvtt_sfpreadlreg (1);
  auto r = __builtin_rvtt_sfpxor_lv (a, a, b);
  __builtin_rvtt_sfpwritelreg (r, 2);
  __builtin_rvtt_sfpwritelreg (a, 3);
}
/*
**_ZN4xors4lv_1Ev:
**	# READ L0
**	# READ L1
**	SFPMOV	L2, L0, 2
**	SFPXOR	L2, L1	# LV:L2
**	# WRITE L2
**	SFPMOV	L3, L0, 2
**	# WRITE L3
**	ret
*/

void lv_2 () {
  auto a = __builtin_rvtt_sfpreadlreg (0);
  auto b = __builtin_rvtt_sfpreadlreg (1);
  auto r = __builtin_rvtt_sfpxor_lv (a, b, a);
  __builtin_rvtt_sfpwritelreg (r, 2);
  __builtin_rvtt_sfpwritelreg (a, 3);
}
/*
**_ZN4xors4lv_2Ev:
**	# READ L0
**	# READ L1
**	SFPMOV	L2, L0, 2
**	SFPXOR	L2, L1	# LV:L2
**	# WRITE L2
**	SFPMOV	L3, L0, 2
**	# WRITE L3
**	ret
*/

// Likewise, under predication
void lv_3 () {
  auto a = __builtin_rvtt_sfpreadlreg (0);
  auto b = __builtin_rvtt_sfpreadlreg (1);
  __builtin_rvtt_sfppushc (0);
  auto i = __builtin_rvtt_sfpxpred (0x15, 0);
  auto cond = __builtin_rvtt_sfpxcmp (a, b, 0x32);
  auto j = __builtin_rvtt_sfpxcond (0, i, cond);
  auto r = __builtin_rvtt_sfpxor_lv (a, a, b);
  __builtin_rvtt_sfpxpred (0x10, j);
  __builtin_rvtt_sfppopc (0);
  __builtin_rvtt_sfpwritelreg (r, 2);
  __builtin_rvtt_sfpwritelreg (a, 3);
}
/*
**_ZN4xors4lv_3Ev:
**	# READ L0
**	# READ L1
**	SFPLE	L1, L0, 1, 1
**	SFPLE	L0, L1, 1, 1
**	SFPMOV	L2, L0, 2
**	SFPXOR	L2, L1	# LV:L2
**	SFPENCC	3, 10
**	# WRITE L2
**	SFPMOV	L3, L0, 2
**	# WRITE L3
**	ret
*/

}
