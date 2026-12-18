// { dg-options "-mcpu=tt-bh-tensix -O2 -I [SFPI]/include -fno-exceptions -fno-rtti -fno-tree-forwprop" }
// { dg-final { check-function-bodies "**" "" } }

namespace ckernel {
  unsigned long *instrn_buffer;
}
#include <sfpi.h>

using namespace sfpi;

sfpi_inline vFloat pass (vFloat x, vFloat c) { return c; }

// Issue #67144. forwprop's aggregate copy propagation hides this shape, so it is off.
void copy_param () {
  const vFloat b = 0.0083751315f;
#pragma GCC unroll 2
  for (int d = 0; d < 8; d++) {
    vFloat x = dst_reg[0];
    dst_reg[0] = x * pass (x, b);
    dst_reg++;
  }
}
/*
**_Z10copy_paramv:
**	SFPLOADI	L1, 14297, 2
**	SFPLOADI	L1, 15369, 8	# LV:L1
**	li	a5,8
**	TTREPLAY	0, 4, 1, 1
**	SFPLOAD	L0, 0, 0, 7
**	SFPMUL	L0, L0, L1, 0
**	SFPSTORE	L0, 0, 0, 7
**	TTINCRWC	0, 2, 0, 0
**	TTREPLAY	0, 4, 0, 0
**	addi	a5,a5,-2
**	bne	a5,zero,.L[0-9]+
**	ret
*/
