// { dg-options "-mcpu=tt-bh-tensix -O2 -I [SFPI]/include -fno-exceptions -fno-rtti" }
// { dg-final { check-function-bodies "**" "" } }

namespace ckernel{
    unsigned long *instrn_buffer;
}
#include <sfpi.h>

using namespace sfpi;

void ones () {
  vInt a = dst_reg[0];
  vInt r = 0;

  v_if (a < 5)
    r = 1;
  v_endif;

  v_if (a <= 5)
    r = 2;
  v_endif;

  v_if (a > 5)
    r = 3;
  v_endif;

  v_if (a >= 5)
    r = 4;
  v_endif;

  dst_reg[2] = r;
}
/*
**_Z4onesv:
**	SFPLOAD	L0, 0, 4, 7
**	SFPLOADI	L2, 5, 2
**	SFPMOV	L1, L0, 2
**	SFPIADD	L1, L2, 0, 6
**	SFPNOT	L1, L1
**	SFPOR	L1, L1, L0, 1
**	SFPSETCC	L1, 0, 4
**	SFPMOV	L1, L9, 2
**	SFPLOADI	L1, 1, 2	# LV:L1
**	SFPENCC	3, 10
**	SFPIADD	L2, L0, -5, 5
**	SFPOR	L2, L2, L0, 1
**	SFPSETCC	L2, 0, 4
**	SFPLOADI	L1, 2, 2	# LV:L1
**	SFPENCC	3, 10
**	SFPIADD	L2, L0, -5, 5
**	SFPNOT	L2, L2
**	SFPOR	L2, L2, L0, 1
**	SFPNOT	L3, L0
**	SFPAND	L2, L2, L3, 1
**	SFPSETCC	L2, 0, 4
**	SFPLOADI	L1, 3, 2	# LV:L1
**	SFPENCC	3, 10
**	SFPLOADI	L3, 5, 2
**	SFPMOV	L2, L0, 2
**	SFPIADD	L2, L3, 0, 6
**	SFPOR	L2, L2, L0, 1
**	SFPNOT	L0, L0
**	SFPAND	L0, L2, L0, 1
**	SFPSETCC	L0, 0, 4
**	SFPMOV	L0, L1, 2
**	SFPLOADI	L0, 4, 2	# LV:L0
**	SFPENCC	3, 10
**	SFPSTORE	L0, 4, 4, 7
**	ret
*/

void twos () {
  vInt a = dst_reg[0];
  vInt r = 0;

  v_if (5 < a)
    r = 1;
  v_endif;

  v_if (5 <= a)
    r = 2;
  v_endif;

  v_if (5 > a)
    r = 3;
  v_endif;

  v_if (5 >= a)
    r = 4;
  v_endif;

  dst_reg[2] = r;
}
/*
**_Z4twosv:
**	SFPLOAD	L0, 0, 4, 7
**	SFPIADD	L1, L0, -5, 5
**	SFPNOT	L1, L1
**	SFPOR	L1, L1, L0, 1
**	SFPNOT	L2, L0
**	SFPAND	L1, L1, L2, 1
**	SFPSETCC	L1, 0, 4
**	SFPMOV	L1, L9, 2
**	SFPLOADI	L1, 1, 2	# LV:L1
**	TTREPLAY	0, 4, 1, 1
**	SFPENCC	3, 10
**	SFPLOADI	L3, 5, 2
**	SFPMOV	L2, L0, 2
**	SFPIADD	L2, L3, 0, 6
**	SFPOR	L2, L2, L0, 1
**	SFPNOT	L3, L0
**	SFPAND	L2, L2, L3, 1
**	SFPSETCC	L2, 0, 4
**	SFPLOADI	L1, 2, 2	# LV:L1
**	TTREPLAY	0, 4, 0, 0
**	SFPNOT	L2, L2
**	SFPOR	L2, L2, L0, 1
**	SFPSETCC	L2, 0, 4
**	SFPLOADI	L1, 3, 2	# LV:L1
**	SFPENCC	3, 10
**	SFPIADD	L2, L0, -5, 5
**	SFPOR	L0, L2, L0, 1
**	SFPSETCC	L0, 0, 4
**	SFPMOV	L0, L1, 2
**	SFPLOADI	L0, 4, 2	# LV:L0
**	SFPENCC	3, 10
**	SFPSTORE	L0, 4, 4, 7
**	ret
*/

void threes () {
  vInt r = 0;

  v_if (vInt (5) < 5)
    r = 1;
  v_endif;

  v_if (vInt (5) <= 5)
    r = 2;
  v_endif;

  v_if (vInt (5) > 5)
    r = 3;
  v_endif;

  v_if (vInt (5) >= 5)
    r = 4;
  v_endif;

  dst_reg[2] = r;
}
/*
**_Z6threesv:
**	SFPSETCC	L9, 0, 2
**	SFPMOV	L0, L9, 2
**	SFPLOADI	L0, 1, 2	# LV:L0
**	SFPENCC	3, 10
**	SFPLOADI	L0, 2, 2	# LV:L0
**	SFPENCC	3, 10
**	SFPSETCC	L9, 0, 2
**	SFPLOADI	L0, 3, 2	# LV:L0
**	SFPENCC	3, 10
**	SFPLOADI	L0, 4, 2	# LV:L0
**	SFPENCC	3, 10
**	SFPSTORE	L0, 4, 4, 7
**	ret
*/

void fours () {
  vInt a = dst_reg[0];
  vInt b = dst_reg[2];
  vInt r = 0;

  v_if (a < b)
    r = 1;
  v_endif;

  v_if (a <= b)
    r = 2;
  v_endif;

  v_if (a > b)
    r = 3;
  v_endif;

  v_if (a >= b)
    r = 4;
  v_endif;

  dst_reg[2] = r;
}
/*
**_Z5foursv:
**	SFPLOAD	L0, 0, 4, 7
**	SFPLOAD	L1, 4, 4, 7
**	SFPMOV	L2, L0, 2
**	SFPXOR	L2, L1
**	SFPAND	L4, L2, L1, 1
**	SFPNOT	L3, L2
**	SFPMOV	L2, L0, 2
**	SFPIADD	L2, L1, 0, 6
**	SFPAND	L2, L2, L3, 1
**	SFPOR	L2, L2, L4, 1
**	SFPSETCC	L2, 0, 0
**	SFPMOV	L4, L9, 2
**	SFPLOADI	L4, 1, 2	# LV:L4
**	SFPENCC	3, 10
**	SFPMOV	L3, L1, 2
**	SFPXOR	L3, L0
**	SFPAND	L5, L3, L1, 1
**	SFPMOV	L2, L1, 2
**	SFPIADD	L2, L0, 0, 6
**	SFPOR	L2, L2, L3, 1
**	SFPNOT	L2, L2
**	SFPOR	L2, L2, L5, 1
**	SFPSETCC	L2, 0, 0
**	SFPLOADI	L4, 2, 2	# LV:L4
**	SFPENCC	3, 10
**	SFPMOV	L2, L1, 2
**	SFPXOR	L2, L0
**	SFPAND	L5, L2, L0, 1
**	SFPNOT	L3, L2
**	SFPMOV	L2, L1, 2
**	SFPIADD	L2, L0, 0, 6
**	SFPAND	L2, L2, L3, 1
**	SFPOR	L2, L2, L5, 1
**	SFPSETCC	L2, 0, 0
**	SFPMOV	L2, L4, 2
**	SFPLOADI	L2, 3, 2	# LV:L2
**	SFPENCC	3, 10
**	SFPMOV	L3, L0, 2
**	SFPXOR	L3, L1
**	SFPAND	L4, L3, L0, 1
**	SFPIADD	L0, L1, 0, 6
**	SFPOR	L0, L0, L3, 1
**	SFPNOT	L0, L0
**	SFPOR	L0, L0, L4, 1
**	SFPSETCC	L0, 0, 0
**	SFPMOV	L0, L2, 2
**	SFPLOADI	L0, 4, 2	# LV:L0
**	SFPENCC	3, 10
**	SFPSTORE	L0, 4, 4, 7
**	ret
*/

void oneu () {
  vUInt a = dst_reg[0];
  vUInt r = 0;

  v_if (a < 5)
    r = 1;
  v_endif;

  v_if (a <= 5)
    r = 2;
  v_endif;

  v_if (a > 5)
    r = 3;
  v_endif;

  v_if (a >= 5)
    r = 4;
  v_endif;

  dst_reg[2] = r;
}
/*
**_Z4oneuv:
**	SFPLOAD	L0, 0, 4, 7
**	SFPLOADI	L2, 5, 2
**	SFPMOV	L1, L0, 2
**	SFPIADD	L1, L2, 0, 6
**	SFPNOT	L1, L1
**	SFPOR	L1, L1, L0, 1
**	SFPNOT	L2, L0
**	SFPAND	L1, L1, L2, 1
**	SFPSETCC	L1, 0, 4
**	SFPMOV	L1, L9, 2
**	SFPLOADI	L1, 1, 2	# LV:L1
**	SFPENCC	3, 10
**	SFPIADD	L2, L0, -5, 5
**	SFPOR	L2, L2, L0, 1
**	SFPNOT	L3, L0
**	SFPAND	L2, L2, L3, 1
**	SFPSETCC	L2, 0, 4
**	SFPLOADI	L1, 2, 2	# LV:L1
**	SFPENCC	3, 10
**	SFPIADD	L2, L0, -5, 5
**	SFPNOT	L2, L2
**	SFPOR	L2, L2, L0, 1
**	SFPSETCC	L2, 0, 4
**	SFPLOADI	L1, 3, 2	# LV:L1
**	SFPENCC	3, 10
**	SFPLOADI	L3, 5, 2
**	SFPMOV	L2, L0, 2
**	SFPIADD	L2, L3, 0, 6
**	SFPOR	L0, L2, L0, 1
**	SFPSETCC	L0, 0, 4
**	SFPMOV	L0, L1, 2
**	SFPLOADI	L0, 4, 2	# LV:L0
**	SFPENCC	3, 10
**	SFPSTORE	L0, 4, 4, 7
**	ret
*/

void twou () {
  vUInt a = dst_reg[0];
  vUInt r = 0;

  v_if (5 < a)
    r = 1;
  v_endif;

  v_if (5 <= a)
    r = 2;
  v_endif;

  v_if (5 > a)
    r = 3;
  v_endif;

  v_if (5 >= a)
    r = 4;
  v_endif;

  dst_reg[2] = r;
}
/*
**_Z4twouv:
**	SFPLOAD	L0, 0, 4, 7
**	SFPIADD	L1, L0, -5, 5
**	SFPNOT	L1, L1
**	SFPOR	L1, L1, L0, 1
**	SFPSETCC	L1, 0, 4
**	SFPMOV	L1, L9, 2
**	SFPLOADI	L1, 1, 2	# LV:L1
**	TTREPLAY	0, 4, 1, 1
**	SFPENCC	3, 10
**	SFPLOADI	L3, 5, 2
**	SFPMOV	L2, L0, 2
**	SFPIADD	L2, L3, 0, 6
**	SFPOR	L2, L2, L0, 1
**	SFPSETCC	L2, 0, 4
**	SFPLOADI	L1, 2, 2	# LV:L1
**	TTREPLAY	0, 4, 0, 0
**	SFPNOT	L2, L2
**	SFPOR	L2, L2, L0, 1
**	SFPNOT	L3, L0
**	SFPAND	L2, L2, L3, 1
**	SFPSETCC	L2, 0, 4
**	SFPLOADI	L1, 3, 2	# LV:L1
**	SFPENCC	3, 10
**	SFPIADD	L2, L0, -5, 5
**	SFPOR	L2, L2, L0, 1
**	SFPNOT	L0, L0
**	SFPAND	L0, L2, L0, 1
**	SFPSETCC	L0, 0, 4
**	SFPMOV	L0, L1, 2
**	SFPLOADI	L0, 4, 2	# LV:L0
**	SFPENCC	3, 10
**	SFPSTORE	L0, 4, 4, 7
**	ret
*/

void threeu () {
  vUInt r = 0;

  v_if (vUInt (5) < 5)
    r = 1;
  v_endif;

  v_if (vUInt (5) <= 5)
    r = 2;
  v_endif;

  v_if (vUInt (5) > 5)
    r = 3;
  v_endif;

  v_if (vUInt (5) >= 5)
    r = 4;
  v_endif;

  dst_reg[2] = r;
}
/*
**_Z6threeuv:
**	SFPSETCC	L9, 0, 2
**	SFPMOV	L0, L9, 2
**	SFPLOADI	L0, 1, 2	# LV:L0
**	SFPENCC	3, 10
**	SFPLOADI	L0, 2, 2	# LV:L0
**	SFPENCC	3, 10
**	SFPSETCC	L9, 0, 2
**	SFPLOADI	L0, 3, 2	# LV:L0
**	SFPENCC	3, 10
**	SFPLOADI	L0, 4, 2	# LV:L0
**	SFPENCC	3, 10
**	SFPSTORE	L0, 4, 4, 7
**	ret
*/

void fouru () {
  vUInt a = dst_reg[0];
  vUInt b = dst_reg[2];
  vUInt r = 0;

  v_if (a < b)
    r = 1;
  v_endif;

  v_if (a <= b)
    r = 2;
  v_endif;

  v_if (a > b)
    r = 3;
  v_endif;

  v_if (a >= b)
    r = 4;
  v_endif;

  dst_reg[2] = r;
}
/*
**_Z5fouruv:
**	SFPLOAD	L0, 0, 4, 7
**	SFPLOAD	L1, 4, 4, 7
**	SFPMOV	L2, L0, 2
**	SFPXOR	L2, L1
**	SFPAND	L4, L2, L0, 1
**	SFPNOT	L3, L2
**	SFPMOV	L2, L0, 2
**	SFPIADD	L2, L1, 0, 6
**	SFPAND	L2, L2, L3, 1
**	SFPOR	L2, L2, L4, 1
**	SFPSETCC	L2, 0, 0
**	SFPMOV	L4, L9, 2
**	SFPLOADI	L4, 1, 2	# LV:L4
**	SFPENCC	3, 10
**	SFPMOV	L3, L1, 2
**	SFPXOR	L3, L0
**	SFPAND	L5, L3, L0, 1
**	SFPMOV	L2, L1, 2
**	SFPIADD	L2, L0, 0, 6
**	SFPOR	L2, L2, L3, 1
**	SFPNOT	L2, L2
**	SFPOR	L2, L2, L5, 1
**	SFPSETCC	L2, 0, 0
**	SFPLOADI	L4, 2, 2	# LV:L4
**	SFPENCC	3, 10
**	SFPMOV	L2, L1, 2
**	SFPXOR	L2, L0
**	SFPAND	L5, L2, L1, 1
**	SFPNOT	L3, L2
**	SFPMOV	L2, L1, 2
**	SFPIADD	L2, L0, 0, 6
**	SFPAND	L2, L2, L3, 1
**	SFPOR	L2, L2, L5, 1
**	SFPSETCC	L2, 0, 0
**	SFPMOV	L2, L4, 2
**	SFPLOADI	L2, 3, 2	# LV:L2
**	SFPENCC	3, 10
**	SFPMOV	L3, L0, 2
**	SFPXOR	L3, L1
**	SFPAND	L4, L3, L1, 1
**	SFPIADD	L0, L1, 0, 6
**	SFPOR	L0, L0, L3, 1
**	SFPNOT	L0, L0
**	SFPOR	L0, L0, L4, 1
**	SFPSETCC	L0, 0, 0
**	SFPMOV	L0, L2, 2
**	SFPLOADI	L0, 4, 2	# LV:L0
**	SFPENCC	3, 10
**	SFPSTORE	L0, 4, 4, 7
**	ret
*/
