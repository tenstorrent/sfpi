// { dg-options "-mcpu=tt-bh-tensix -O2 -I [SFPI]/include -fno-exceptions -fno-rtti -fchecking=1" }
// { dg-final { check-function-bodies "**" "" } }

namespace ckernel{
    unsigned long *instrn_buffer;
}
#include <sfpi.h>

using namespace sfpi;

void one () {
  vFloat a = l_reg[LRegs::LReg0];
  vFloat b = l_reg[LRegs::LReg1];
  vFloat c = l_reg[LRegs::LReg2];
  vFloat d = l_reg[LRegs::LReg3];
  vFloat e = l_reg[LRegs::LReg4];
  vFloat f = l_reg[LRegs::LReg5];
  v_if (a < b && (c < d || e < f)) {
    a = 0;
  } v_endif;
  l_reg[LRegs::LReg0] = a;
}
/*
**_Z3onev:
**	# READ L0
**	# READ L1
**	# READ L2
**	# READ L3
**	# READ L4
**	# READ L5
**	SFPGT	L1, L0, 0, 1
**	SFPLOADI	L1, 1, 4
**	SFPPUSHC	0
**	SFPLE	L3, L2, 0, 1
**	SFPLE	L5, L4, 0, 1
**	SFPCOMPC
**	SFPLOADI	L1, 0, 4	# LV:L1
**	SFPPOPC	0
**	SFPSETCC	L1, 0, 6
**	SFPMOV	L0, L9, 0	# LV:L0
**	SFPENCC	3, 10
**	# WRITE L0
**	ret
*/

void two () {
  vFloat a = l_reg[LRegs::LReg0];
  vFloat b = l_reg[LRegs::LReg1];
  vFloat c = l_reg[LRegs::LReg2];
  vFloat d = l_reg[LRegs::LReg3];
  vFloat e = l_reg[LRegs::LReg4];
  vFloat f = l_reg[LRegs::LReg5];
  v_if (a < b || (c < d && e < f)) {
    a = 0;
  } v_endif;
  l_reg[LRegs::LReg0] = a;
}
/*
**_Z3twov:
**	# READ L0
**	# READ L1
**	# READ L2
**	# READ L3
**	# READ L4
**	# READ L5
**	SFPLE	L1, L0, 0, 1
**	SFPLOADI	L1, 1, 4
**	SFPPUSHC	0
**	SFPGT	L3, L2, 0, 1
**	SFPGT	L5, L4, 0, 1
**	SFPCOMPC
**	SFPLOADI	L1, 0, 4	# LV:L1
**	SFPPOPC	0
**	SFPSETCC	L1, 0, 6
**	SFPCOMPC
**	SFPMOV	L0, L9, 0	# LV:L0
**	SFPENCC	3, 10
**	# WRITE L0
**	ret
*/
