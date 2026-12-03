// { dg-options "-mcpu=tt-bh-tensix -O2 -I [SFPI]/include -fno-exceptions -fno-rtti" }
// { dg-final { check-function-bodies "**" "" } }

namespace ckernel {
  unsigned long *instrn_buffer;
}
#include <sfpi.h>

using namespace sfpi;

void f(float *p) {
    vFloat a = dst_reg[0];
    vFloat m = 0.0f;
    v_if (a < 0.0f) {
      m = p[0];
    }
    v_endif;
    dst_reg[1] = m;
}
/*
**_Z1fPf:
**	lui	a5,%hi\(_ZN7ckernel13instrn_bufferE\)
**	lw	a2,%lo\(_ZN7ckernel13instrn_bufferE\)\(a5\)
**	SFPLOAD	L0, 0, 0, 7
**	SFPGT	L9, L0, 0, 1
**	lw	a5,0\(a0\)
**	li	a3, 1895956480	# 1:71020000
**	zext.h	a4,a5
**	add	a4,a4,a3
**	sw	a4, 0\(a2\)	# 1:SFPLOADI	L0, -, 2
**	srli	a5,a5,16
**	li	a4, 1896349696	# 2:71080000
**	add	a5,a5,a4
**	sw	a5, 0\(a2\)	# 2:SFPLOADI	L0, -, 8	# LV:L0
**	SFPMOV	L1, L9, 2
**	SFPMOV	L1, L0, 0	# LV:L1
**	SFPENCC	3, 10
**	SFPSTORE	L1, 2, 0, 7
**	ret
*/
