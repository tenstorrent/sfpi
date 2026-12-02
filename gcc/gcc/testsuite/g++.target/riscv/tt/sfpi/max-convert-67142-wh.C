// { dg-options "-mcpu=tt-wh-tensix -O2 -I [SFPI]/include -fno-exceptions -fno-rtti" }
// { dg-final { check-function-bodies "**" "" } }

namespace ckernel{
  extern volatile unsigned long instrn_buffer[];
}
#include <sfpi.h>

using namespace sfpi;

// Issue #67142. max is an SFPSWAP, on WH the SFPSTOCHRND of the convert must
// not directly follow it.
void max_conv () {
  vFloat v = l_reg[LRegs::LReg0];
  v = sfpi::max (v, 0.0f);
  vUInt16 k = sfpi::convert<sfpi::vUInt16> (v, sfpi::RoundMode::Nearest);
  l_reg[LRegs::LReg1] = k;
}
/*
**_Z8max_convv:
**	# READ L0
**	SFPSWAP	L9, L0, 1
**	SFPNOP
**	SFPSTOCHRND	L1, L9, L0, 0, 6, 0
**	# WRITE L1
**	ret
*/

// On WH the SFPSHFT2 must not directly follow the swap
void max_shft2 () {
  vFloat v = l_reg[LRegs::LReg0];
  v = sfpi::max (v, 0.0f);
  auto s = sfpi::subvec_shflror1 (v);
  l_reg[LRegs::LReg1] = vFloat (s);
}
/*
**_Z9max_shft2v:
**	# READ L0
**	SFPSWAP	L9, L0, 1
**	SFPNOP
**	SFPSHFT2	L1, L0, 0, 3
**	SFPNOP
**	# WRITE L1
**	ret
*/
