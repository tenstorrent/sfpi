// { dg-options "-mcpu=tt-wh-tensix -fno-exceptions -fno-rtti -O2 -mno-tt-tensix-optimize-dce" }
// { dg-final { check-function-bodies "**" "" } }

// Issue #67142. On WH an SFPNOP must separate an SFPSWAP from a next insn
// that has swap_wh. NOP marks the functions that need one.

extern volatile unsigned long iptr[];

// NOP
void stoch () {
  auto a = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto b = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto r = __builtin_rvtt_sfpswap (a, b, 0);
  auto s = __builtin_rvtt_sfpstochrnd (__builtin_rvtt_sfpselect2 (r, 0), 6, 0);
  __builtin_rvtt_sfpstore (nullptr, s, 0, 0, 0, 0, 0);
}
/*
**_Z5stochv:
**	SFPLOAD	L0, 0, 0, 0
**	SFPLOAD	L1, 0, 0, 0
**	SFPSWAP	L0, L1, 0
**	SFPNOP
**	SFPSTOCHRND	L0, L9, L0, 0, 6, 0
**	SFPSTORE	L0, 0, 0, 0
**	ret
*/

// NOP, although the stochrnd does not use the swap's results
void stoch_indep () {
  auto a = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto b = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto c = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto r = __builtin_rvtt_sfpswap (a, b, 0);
  __builtin_rvtt_sfpstore (nullptr, __builtin_rvtt_sfpstochrnd (c, 6, 0), 0, 0, 0, 0, 0);
  __builtin_rvtt_sfpstore (nullptr, __builtin_rvtt_sfpselect2 (r, 0), 0, 0, 0, 0, 0);
  __builtin_rvtt_sfpstore (nullptr, __builtin_rvtt_sfpselect2 (r, 1), 0, 0, 0, 0, 0);
}
/*
**_Z11stoch_indepv:
**	SFPLOAD	L1, 0, 0, 0
**	SFPLOAD	L0, 0, 0, 0
**	SFPLOAD	L2, 0, 0, 0
**	SFPSWAP	L1, L0, 0
**	SFPNOP
**	SFPSTOCHRND	L2, L9, L2, 0, 6, 0
**	SFPSTORE	L2, 0, 0, 0
**	SFPSTORE	L1, 0, 0, 0
**	SFPSTORE	L0, 0, 0, 0
**	ret
*/

// NOP
void descale_v () {
  auto a = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto b = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto r = __builtin_rvtt_sfpswap (a, b, 0);
  auto s = __builtin_rvtt_sfpstochrnd_descale_v (__builtin_rvtt_sfpselect2 (r, 0),
						 __builtin_rvtt_sfpselect2 (r, 1), 5, 1);
  __builtin_rvtt_sfpstore (nullptr, s, 0, 0, 0, 0, 0);
}
/*
**_Z9descale_vv:
**	SFPLOAD	L0, 0, 0, 0
**	SFPLOAD	L1, 0, 0, 0
**	SFPSWAP	L0, L1, 0
**	SFPNOP
**	SFPSTOCHRND	L0, L1, L0, 0, 5, 1
**	SFPSTORE	L0, 0, 0, 0
**	ret
*/

// NOP before the SFPSHFT2, and its own static NOP after it
void shfl1 () {
  auto a = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto b = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto r = __builtin_rvtt_sfpswap (a, b, 0);
  auto s = __builtin_rvtt_sfpshft2_subvec_shfl1 (__builtin_rvtt_sfpselect2 (r, 0), 3);
  __builtin_rvtt_sfpstore (nullptr, s, 0, 0, 0, 0, 0);
}
/*
**_Z5shfl1v:
**	SFPLOAD	L0, 0, 0, 0
**	SFPLOAD	L1, 0, 0, 0
**	SFPSWAP	L0, L1, 0
**	SFPNOP
**	SFPSHFT2	L0, L0, 0, 3
**	SFPNOP
**	SFPSTORE	L0, 0, 0, 0
**	ret
*/

// NOP
void copy4 () {
  auto a = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto b = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto c = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto r = __builtin_rvtt_sfpswap (a, b, 0);
  auto q = __builtin_rvtt_sfpshft2_copy4 (__builtin_rvtt_sfpselect2 (r, 0),
					  __builtin_rvtt_sfpselect2 (r, 1), c, 0);
  __builtin_rvtt_sfpstore (nullptr, __builtin_rvtt_sfpselect4 (q, 0), 0, 0, 0, 0, 0);
  __builtin_rvtt_sfpstore (nullptr, __builtin_rvtt_sfpselect4 (q, 1), 0, 0, 0, 0, 0);
  __builtin_rvtt_sfpstore (nullptr, __builtin_rvtt_sfpselect4 (q, 2), 0, 0, 0, 0, 0);
  __builtin_rvtt_sfpstore (nullptr, __builtin_rvtt_sfpselect4 (q, 3), 0, 0, 0, 0, 0);
}
/*
**_Z5copy4v:
**	SFPLOAD	L1, 0, 0, 0
**	SFPLOAD	L2, 0, 0, 0
**	SFPLOAD	L3, 0, 0, 0
**	SFPSWAP	L1, L2, 0
**	SFPNOP
**	SFPSHFT2	L0, L0, 0, 0
**	SFPSTORE	L0, 0, 0, 0
**	SFPSTORE	L1, 0, 0, 0
**	SFPSTORE	L2, 0, 0, 0
**	SFPSTORE	L3, 0, 0, 0
**	ret
*/

// NOP (upper half only)
void loadi8 () {
  auto a = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto b = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto r = __builtin_rvtt_sfpswap (a, b, 0);
  auto s = __builtin_rvtt_sfploadi_lv (0, __builtin_rvtt_sfpselect2 (r, 0), 0x3f80, 0, 0, 8);
  __builtin_rvtt_sfpstore (nullptr, s, 0, 0, 0, 0, 0);
  __builtin_rvtt_sfpstore (nullptr, __builtin_rvtt_sfpselect2 (r, 1), 0, 0, 0, 0, 0);
}
/*
**_Z6loadi8v:
**	SFPLOAD	L0, 0, 0, 0
**	SFPLOAD	L1, 0, 0, 0
**	SFPSWAP	L0, L1, 0
**	SFPNOP
**	SFPLOADI	L0, 16256, 8	# LV:L0
**	SFPSTORE	L0, 0, 0, 0
**	SFPSTORE	L1, 0, 0, 0
**	ret
*/

// NOP (lower half only)
void loadi10 () {
  auto a = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto b = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto r = __builtin_rvtt_sfpswap (a, b, 0);
  auto s = __builtin_rvtt_sfploadi_lv (0, __builtin_rvtt_sfpselect2 (r, 0), 0x1234, 0, 0, 10);
  __builtin_rvtt_sfpstore (nullptr, s, 0, 0, 0, 0, 0);
  __builtin_rvtt_sfpstore (nullptr, __builtin_rvtt_sfpselect2 (r, 1), 0, 0, 0, 0, 0);
}
/*
**_Z7loadi10v:
**	SFPLOAD	L0, 0, 0, 0
**	SFPLOAD	L1, 0, 0, 0
**	SFPSWAP	L0, L1, 0
**	SFPNOP
**	SFPLOADI	L0, 4660, 10	# LV:L0
**	SFPSTORE	L0, 0, 0, 0
**	SFPSTORE	L1, 0, 0, 0
**	ret
*/

// NOP (lower 16 bits only)
void load14 () {
  auto a = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto b = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto r = __builtin_rvtt_sfpswap (a, b, 0);
  auto s = __builtin_rvtt_sfpload_lv (nullptr, __builtin_rvtt_sfpselect2 (r, 0), 0, 0, 0, 14, 0);
  __builtin_rvtt_sfpstore (nullptr, s, 0, 0, 0, 0, 0);
  __builtin_rvtt_sfpstore (nullptr, __builtin_rvtt_sfpselect2 (r, 1), 0, 0, 0, 0, 0);
}
/*
**_Z6load14v:
**	SFPLOAD	L0, 0, 0, 0
**	SFPLOAD	L1, 0, 0, 0
**	SFPSWAP	L0, L1, 0
**	SFPNOP
**	SFPLOAD	L0, 0, 14, 0	# LV:L0
**	SFPSTORE	L0, 0, 0, 0
**	SFPSTORE	L1, 0, 0, 0
**	ret
*/

// NOP (upper 16 bits only)
void load15 () {
  auto a = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto b = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto r = __builtin_rvtt_sfpswap (a, b, 0);
  auto s = __builtin_rvtt_sfpload_lv (nullptr, __builtin_rvtt_sfpselect2 (r, 0), 0, 0, 0, 15, 0);
  __builtin_rvtt_sfpstore (nullptr, s, 0, 0, 0, 0, 0);
  __builtin_rvtt_sfpstore (nullptr, __builtin_rvtt_sfpselect2 (r, 1), 0, 0, 0, 0, 0);
}
/*
**_Z6load15v:
**	SFPLOAD	L0, 0, 0, 0
**	SFPLOAD	L1, 0, 0, 0
**	SFPSWAP	L0, L1, 0
**	SFPNOP
**	SFPLOAD	L0, 0, 15, 0	# LV:L0
**	SFPSTORE	L0, 0, 0, 0
**	SFPSTORE	L1, 0, 0, 0
**	ret
*/

// NOP before the branch, one arm starts with a stochrnd
void branch_yes (int c) {
  auto a = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto b = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto r = __builtin_rvtt_sfpswap (a, b, 0);
  auto x = __builtin_rvtt_sfpselect2 (r, 0);
  if (c)
    x = __builtin_rvtt_sfpstochrnd (x, 6, 0);
  else
    __builtin_rvtt_sfpstore (nullptr, __builtin_rvtt_sfpselect2 (r, 1), 0, 0, 0, 0, 0);
  __builtin_rvtt_sfpstore (nullptr, x, 0, 0, 0, 0, 0);
}
/*
**_Z10branch_yesi:
**	SFPLOAD	L0, 0, 0, 0
**	SFPLOAD	L1, 0, 0, 0
**	SFPSWAP	L0, L1, 0
**	SFPNOP
**	beq	a0,zero,.L[0-9]+
**	SFPSTOCHRND	L0, L9, L0, 0, 6, 0
**	SFPSTORE	L0, 0, 0, 0
**	ret
**	SFPSTORE	L1, 0, 0, 0
**	SFPSTORE	L0, 0, 0, 0
**	ret
*/

// NOP, through the back edge the swap is followed by the stochrnd
void loop (int n) {
  auto a = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto b = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  for (int i = 0; i != n; i++)
    {
      a = __builtin_rvtt_sfpstochrnd (a, 6, 0);
      auto r = __builtin_rvtt_sfpswap (a, b, 0);
      a = __builtin_rvtt_sfpselect2 (r, 0);
      b = __builtin_rvtt_sfpselect2 (r, 1);
    }
  __builtin_rvtt_sfpstore (nullptr, a, 0, 0, 0, 0, 0);
  __builtin_rvtt_sfpstore (nullptr, b, 0, 0, 0, 0, 0);
}
/*
**_Z4loopi:
**	SFPLOAD	L0, 0, 0, 0
**	SFPLOAD	L1, 0, 0, 0
**	beq	a0,zero,.L[0-9]+
**	li	a5,0
**	SFPSTOCHRND	L0, L9, L0, 0, 6, 0
**	SFPSWAP	L0, L1, 0
**	SFPNOP
**	addi	a5,a5,1
**	bne	a0,a5,.L[0-9]+
**	SFPSTORE	L0, 0, 0, 0
**	SFPSTORE	L1, 0, 0, 0
**	ret
*/

// NOP, the WRITE marker emits nothing
void markers () {
  auto a = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto b = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto r = __builtin_rvtt_sfpswap (a, b, 0);
  __builtin_rvtt_sfpwritelreg (__builtin_rvtt_sfpselect2 (r, 1), 1);
  auto s = __builtin_rvtt_sfpstochrnd (__builtin_rvtt_sfpselect2 (r, 0), 6, 0);
  __builtin_rvtt_sfpstore (nullptr, s, 0, 0, 0, 0, 0);
}
/*
**_Z7markersv:
**	SFPLOAD	L0, 0, 0, 0
**	SFPLOAD	L1, 0, 0, 0
**	SFPSWAP	L0, L1, 0
**	SFPNOP
**	# WRITE L1
**	SFPSTOCHRND	L0, L9, L0, 0, 6, 0
**	SFPSTORE	L0, 0, 0, 0
**	ret
*/

// NOP
void descale_i () {
  auto a = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto b = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto r = __builtin_rvtt_sfpswap (a, b, 0);
  auto s = __builtin_rvtt_sfpstochrnd_descale_i (nullptr, __builtin_rvtt_sfpselect2 (r, 0),
						 0x1f, 0, 0, 4, 1);
  __builtin_rvtt_sfpstore (nullptr, s, 0, 0, 0, 0, 0);
  __builtin_rvtt_sfpstore (nullptr, __builtin_rvtt_sfpselect2 (r, 1), 0, 0, 0, 0, 0);
}
/*
**_Z9descale_iv:
**	SFPLOAD	L0, 0, 0, 0
**	SFPLOAD	L1, 0, 0, 0
**	SFPSWAP	L0, L1, 0
**	SFPNOP
**	SFPSTOCHRND	L0, L9, L0, 31, 12, 1
**	SFPSTORE	L0, 0, 0, 0
**	SFPSTORE	L1, 0, 0, 0
**	ret
*/

// NOP directly after the swap, ahead of the scalar code building the
// instruction word
void descale_i_dyn (unsigned i) {
  auto a = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto b = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto r = __builtin_rvtt_sfpswap (a, b, 0);
  auto s = __builtin_rvtt_sfpstochrnd_descale_i (iptr, __builtin_rvtt_sfpselect2 (r, 0),
						 i, 0, 0, 4, 1);
  __builtin_rvtt_sfpstore (nullptr, s, 0, 0, 0, 0, 0);
  __builtin_rvtt_sfpstore (nullptr, __builtin_rvtt_sfpselect2 (r, 1), 0, 0, 0, 0, 0);
}
/*
**_Z13descale_i_dynj:
**	SFPLOAD	L0, 0, 0, 0
**	SFPLOAD	L1, 0, 0, 0
**	SFPSWAP	L0, L1, 0
**	SFPNOP
**	andi	a0,a0,31
**	li	a5, 2384498700	# 1:8e20900c
**	slli	a0,a0,16
**	add	a0,a0,a5
**	lui	a5,%hi\(iptr\)
**	sw	a0, %lo\(iptr\)\(a5\)	# 1:SFPSTOCHRND	L0, L9, L0, -, 12, 1
**	SFPSTORE	L0, 0, 0, 0
**	SFPSTORE	L1, 0, 0, 0
**	ret
*/

// NOP
void subvec_copy4 () {
  auto a = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto b = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto c = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto d = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto r = __builtin_rvtt_sfpswap (a, b, 0);
  auto q = __builtin_rvtt_sfpshft2_subvec_copy4 (__builtin_rvtt_sfpselect2 (r, 0),
						 __builtin_rvtt_sfpselect2 (r, 1), c, d, 1);
  __builtin_rvtt_sfpstore (nullptr, __builtin_rvtt_sfpselect4 (q, 0), 0, 0, 0, 0, 0);
  __builtin_rvtt_sfpstore (nullptr, __builtin_rvtt_sfpselect4 (q, 1), 0, 0, 0, 0, 0);
  __builtin_rvtt_sfpstore (nullptr, __builtin_rvtt_sfpselect4 (q, 2), 0, 0, 0, 0, 0);
  __builtin_rvtt_sfpstore (nullptr, __builtin_rvtt_sfpselect4 (q, 3), 0, 0, 0, 0, 0);
}
/*
**_Z12subvec_copy4v:
**	SFPLOAD	L1, 0, 0, 0
**	SFPLOAD	L2, 0, 0, 0
**	SFPLOAD	L3, 0, 0, 0
**	SFPLOAD	L0, 0, 0, 0
**	SFPSWAP	L1, L2, 0
**	SFPNOP
**	SFPSHFT2	L0, L0, 0, 1
**	SFPSTORE	L0, 0, 0, 0
**	SFPSTORE	L1, 0, 0, 0
**	SFPSTORE	L2, 0, 0, 0
**	SFPSTORE	L3, 0, 0, 0
**	ret
*/

// NOP before the SFPSHFT2, and its own static NOP after it
void shfl1_copy4 () {
  auto a = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto b = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto c = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto d = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto r = __builtin_rvtt_sfpswap (a, b, 0);
  auto q = __builtin_rvtt_sfpshft2_subvec_shfl1_copy4 (__builtin_rvtt_sfpselect2 (r, 0),
						       __builtin_rvtt_sfpselect2 (r, 1), c, d, 2);
  __builtin_rvtt_sfpstore (nullptr, __builtin_rvtt_sfpselect4 (q, 0), 0, 0, 0, 0, 0);
  __builtin_rvtt_sfpstore (nullptr, __builtin_rvtt_sfpselect4 (q, 1), 0, 0, 0, 0, 0);
  __builtin_rvtt_sfpstore (nullptr, __builtin_rvtt_sfpselect4 (q, 2), 0, 0, 0, 0, 0);
  __builtin_rvtt_sfpstore (nullptr, __builtin_rvtt_sfpselect4 (q, 3), 0, 0, 0, 0, 0);
}
/*
**_Z11shfl1_copy4v:
**	SFPLOAD	L1, 0, 0, 0
**	SFPLOAD	L2, 0, 0, 0
**	SFPLOAD	L3, 0, 0, 0
**	SFPLOAD	L0, 0, 0, 0
**	SFPSWAP	L1, L2, 0
**	SFPNOP
**	SFPSHFT2	L0, L0, 0, 2
**	SFPNOP
**	SFPSTORE	L0, 0, 0, 0
**	SFPSTORE	L1, 0, 0, 0
**	SFPSTORE	L2, 0, 0, 0
**	SFPSTORE	L3, 0, 0, 0
**	ret
*/

// NOP, an SFPSHFT2 with an unused result (SFPSHFT2 L8, ...) is a follower
void shfl1_dead () {
  auto a = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto b = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto r = __builtin_rvtt_sfpswap (a, b, 0);
  auto x = __builtin_rvtt_sfpselect2 (r, 0);
  auto dead = __builtin_rvtt_sfpshft2_subvec_shfl1 (x, 3);
  __builtin_rvtt_sfpstore (nullptr, x, 0, 0, 0, 0, 0);
  __builtin_rvtt_sfpstore (nullptr, __builtin_rvtt_sfpselect2 (r, 1), 0, 0, 0, 0, 0);
}
/*
**_Z10shfl1_deadv:
**	SFPLOAD	L0, 0, 0, 0
**	SFPLOAD	L1, 0, 0, 0
**	SFPSWAP	L0, L1, 0
**	SFPNOP
**	SFPSHFT2	L8, L0, 0, 3
**	SFPNOP
**	SFPSTORE	L0, 0, 0, 0
**	SFPSTORE	L1, 0, 0, 0
**	ret
*/

// NOP, the swap matches *rvtt_sfpswap_cst1 (second operand constant, second
// result unused)
void cst1 () {
  auto a = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto r = __builtin_rvtt_sfpswap (a, __builtin_rvtt_sfpreadlreg (8), 0);
  auto s = __builtin_rvtt_sfpstochrnd (__builtin_rvtt_sfpselect2 (r, 0), 6, 0);
  __builtin_rvtt_sfpstore (nullptr, s, 0, 0, 0, 0, 0);
}
/*
**_Z4cst1v:
**	SFPLOAD	L0, 0, 0, 0
**	SFPSWAP	L0, L8, 0
**	SFPNOP
**	SFPSTOCHRND	L0, L9, L0, 0, 6, 0
**	SFPSTORE	L0, 0, 0, 0
**	ret
*/

// NOP, the swap matches *rvtt_sfpswap_cst2 (first operand constant, first
// result unused)
void cst2 () {
  auto b = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto r = __builtin_rvtt_sfpswap (__builtin_rvtt_sfpreadlreg (8), b, 0);
  auto s = __builtin_rvtt_sfpstochrnd (__builtin_rvtt_sfpselect2 (r, 1), 6, 0);
  __builtin_rvtt_sfpstore (nullptr, s, 0, 0, 0, 0, 0);
}
/*
**_Z4cst2v:
**	SFPLOAD	L0, 0, 0, 0
**	SFPSWAP	L8, L0, 0
**	SFPNOP
**	SFPSTOCHRND	L0, L9, L0, 0, 6, 0
**	SFPSTORE	L0, 0, 0, 0
**	ret
*/

// NOP, the swap matches *rvtt_sfpswap_cst3 (both operands constant, nothing
// written)
void cst3 () {
  auto a = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto r = __builtin_rvtt_sfpswap (__builtin_rvtt_sfpreadlreg (8),
				   __builtin_rvtt_sfpreadlreg (9), 0);
  auto s = __builtin_rvtt_sfpstochrnd (a, 6, 0);
  __builtin_rvtt_sfpstore (nullptr, s, 0, 0, 0, 0, 0);
}
/*
**_Z4cst3v:
**	SFPLOAD	L0, 0, 0, 0
**	SFPSWAP	L8, L9, 0
**	SFPNOP
**	SFPSTOCHRND	L0, L9, L0, 0, 6, 0
**	SFPSTORE	L0, 0, 0, 0
**	ret
*/

// NOP, a copy separates the swap and the stochrnd when the pass runs and a
// later pass deletes it
void move () {
  auto v = __builtin_rvtt_sfpreadlreg (0);
  auto r = __builtin_rvtt_sfpswap (__builtin_rvtt_sfpreadlreg (9), v, 1);
  auto k = __builtin_rvtt_sfpstochrnd (__builtin_rvtt_sfpselect2 (r, 1), 6, 0);
  __builtin_rvtt_sfpwritelreg (k, 1);
}
/*
**_Z4movev:
**	# READ L0
**	SFPSWAP	L9, L0, 1
**	SFPNOP
**	SFPSTOCHRND	L1, L9, L0, 0, 6, 0
**	# WRITE L1
**	ret
*/

// NOP directly after the swap, ahead of the scalar code building the
// instruction word (upper half only)
void loadi8_dyn (unsigned i) {
  auto a = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto b = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 0);
  auto r = __builtin_rvtt_sfpswap (a, b, 0);
  auto s = __builtin_rvtt_sfploadi_lv (iptr, __builtin_rvtt_sfpselect2 (r, 0), i, 0, 0, 8);
  __builtin_rvtt_sfpstore (nullptr, s, 0, 0, 0, 0, 0);
  __builtin_rvtt_sfpstore (nullptr, __builtin_rvtt_sfpselect2 (r, 1), 0, 0, 0, 0, 0);
}
/*
**_Z10loadi8_dynj:
**	SFPLOAD	L0, 0, 0, 0
**	SFPLOAD	L1, 0, 0, 0
**	SFPSWAP	L0, L1, 0
**	SFPNOP
**	slli	a0,a0,16
**	li	a5, 1896349696	# 1:71080000
**	srli	a0,a0,16
**	add	a0,a0,a5
**	lui	a5,%hi\(iptr\)
**	sw	a0, %lo\(iptr\)\(a5\)	# 1:SFPLOADI	L0, -, 8	# LV:L0
**	SFPSTORE	L0, 0, 0, 0
**	SFPSTORE	L1, 0, 0, 0
**	ret
*/
