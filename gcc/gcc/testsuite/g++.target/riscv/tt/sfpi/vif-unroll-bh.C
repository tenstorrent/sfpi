// { dg-options "-mcpu=tt-bh-tensix -O2 -I [SFPI]/include -fno-exceptions -fno-rtti" }
// { dg-final { check-function-bodies "**" "" } }

namespace ckernel {
  volatile unsigned long *instrn_buffer;
}

#include <sfpi.h>

using namespace sfpi;

// Make sure there stack pop loop is unrolled

void one () {
  vFloat value = l_reg[LRegs::LReg3];
  vFloat result = 0.0f;
  v_if (value < 1.0f) {
    result = 1.0f;
  } v_elseif (value < 2.0f) {
    result = 2.0f;
  } v_elseif (value < 3.0f) {
    result = 3.0f;
  } v_elseif (value < 4.0f) {
    result = 4.0f;
  } v_elseif (value < 5.0f) {
    result = 5.0f;
  } v_elseif (value < 6.0f) {
    result = 6.0f;
  } v_elseif (value < 7.0f) {
    result = 7.0f;
  } v_elseif (value < 8.0f) {
    result = 8.0f;
  } v_elseif (value < 9.0f) {
    result = 9.0f;
  } v_else {
    result = 10.0f;
  } v_endif;
  l_reg[LRegs::LReg3] = result;
}
/*
**_Z3onev:
**	# READ L3
**	SFPMOV	L0, L3, 2
**	SFPGT	L10, L3, 0, 1
**	SFPMOV	L3, L9, 2
**	SFPMOV	L3, L10, 0	# LV:L3
**	SFPCOMPC
**	SFPPUSHC	0
**	SFPLOADI	L1, 16384, 0
**	SFPGT	L1, L0, 0, 1
**	SFPLOADI	L3, 16384, 0	# LV:L3
**	SFPCOMPC
**	SFPPUSHC	0
**	SFPLOADI	L1, 16448, 0
**	SFPGT	L1, L0, 0, 1
**	SFPLOADI	L3, 16448, 0	# LV:L3
**	SFPCOMPC
**	SFPPUSHC	0
**	SFPLOADI	L1, 16512, 0
**	SFPGT	L1, L0, 0, 1
**	SFPLOADI	L3, 16512, 0	# LV:L3
**	SFPCOMPC
**	SFPPUSHC	0
**	SFPLOADI	L1, 16544, 0
**	SFPGT	L1, L0, 0, 1
**	SFPLOADI	L3, 16544, 0	# LV:L3
**	SFPCOMPC
**	SFPPUSHC	0
**	SFPLOADI	L1, 16576, 0
**	SFPGT	L1, L0, 0, 1
**	SFPLOADI	L3, 16576, 0	# LV:L3
**	SFPCOMPC
**	SFPPUSHC	0
**	SFPLOADI	L1, 16608, 0
**	SFPGT	L1, L0, 0, 1
**	SFPLOADI	L3, 16608, 0	# LV:L3
**	SFPCOMPC
**	SFPPUSHC	0
**	SFPLOADI	L1, 16640, 0
**	SFPGT	L1, L0, 0, 1
**	SFPLOADI	L3, 16640, 0	# LV:L3
**	SFPCOMPC
**	SFPPUSHC	0
**	SFPLOADI	L1, 16656, 0
**	SFPGT	L1, L0, 0, 1
**	SFPLOADI	L3, 16656, 0	# LV:L3
**	SFPCOMPC
**	SFPLOADI	L3, 16672, 0	# LV:L3

ha ha, replay optimization jumps in!
**	TTREPLAY	0, 4, 1, 1
**	SFPPOPC	0
**	SFPPOPC	0
**	SFPPOPC	0
**	SFPPOPC	0
**	TTREPLAY	0, 4, 0, 0
**	SFPENCC	3, 10
**	# WRITE L3
**	ret
*/
