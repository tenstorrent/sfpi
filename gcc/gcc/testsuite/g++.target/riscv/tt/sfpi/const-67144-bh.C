// { dg-options "-mcpu=tt-bh-tensix -O2 -I [SFPI]/include -fno-exceptions -fno-rtti -fdump-tree-rvtt_clear_readonly" }
// { dg-final { check-function-bodies "**" "" } }
// { dg-final { scan-tree-dump-times "Clearing readonly on c" 5 "rvtt_clear_readonly" } }
// { dg-final { scan-tree-dump-times "Clearing readonly on k" 1 "rvtt_clear_readonly" } }
// { dg-final { scan-tree-dump-times "Clearing readonly on ival" 1 "rvtt_clear_readonly" } }
// { dg-final { scan-tree-dump-not "Clearing readonly on ref" "rvtt_clear_readonly" } }
// { dg-final { scan-tree-dump-not "Clearing readonly on scalar" "rvtt_clear_readonly" } }

namespace ckernel {
  unsigned long *instrn_buffer;
}
#include <sfpi.h>

using namespace sfpi;

extern volatile unsigned *mbox;
extern void opaque ();

// Issue #67144. A const vFloat must stay in an LREG across a memory barrier.
void barrier_before () {
  const vFloat c = 0.0083751315f;
  __asm__ volatile ("" ::: "memory");
#pragma GCC unroll 2
  for (int d = 0; d < 8; d++) {
    vFloat x = dst_reg[0];
    dst_reg[0] = x * c;
    dst_reg++;
  }
}
/*
**_Z14barrier_beforev:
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

// The barrier is inside the loop.
void barrier_inside () {
  const vFloat c = 0.0083751315f;
#pragma GCC unroll 2
  for (int d = 0; d < 8; d++) {
    vFloat x = dst_reg[0];
    __asm__ volatile ("" ::: "memory");
    dst_reg[0] = x * c;
    dst_reg++;
  }
}
/*
**_Z14barrier_insidev:
**	SFPLOADI	L1, 14297, 2
**	SFPLOADI	L1, 15369, 8	# LV:L1
**	li	a5,8
**	SFPLOAD	L0, 0, 0, 7
**	SFPMUL	L0, L0, L1, 0
**	SFPSTORE	L0, 0, 0, 7
**	TTINCRWC	0, 2, 0, 0
**	SFPLOAD	L0, 0, 0, 7
**	SFPMUL	L0, L0, L1, 0
**	SFPSTORE	L0, 0, 0, 7
**	TTINCRWC	0, 2, 0, 0
**	addi	a5,a5,-2
**	bne	a5,zero,.L[0-9]+
**	ret
*/

sfpi_inline vFloat mul_barrier (vFloat x, const vFloat &c) {
  __asm__ volatile ("" ::: "memory");
  return x * c;
}

// The barrier is in an inline callee taking the constant by const reference.
void barrier_callee () {
  const vFloat c = 0.0083751315f;
#pragma GCC unroll 2
  for (int d = 0; d < 8; d++) {
    vFloat x = dst_reg[0];
    dst_reg[0] = mul_barrier (x, c);
    dst_reg++;
  }
}
/*
**_Z14barrier_calleev:
**	SFPLOADI	L1, 14297, 2
**	SFPLOADI	L1, 15369, 8	# LV:L1
**	li	a5,8
**	SFPLOAD	L0, 0, 0, 7
**	SFPMUL	L0, L0, L1, 0
**	SFPSTORE	L0, 0, 0, 7
**	TTINCRWC	0, 2, 0, 0
**	SFPLOAD	L0, 0, 0, 7
**	SFPMUL	L0, L0, L1, 0
**	SFPSTORE	L0, 0, 0, 7
**	TTINCRWC	0, 2, 0, 0
**	addi	a5,a5,-2
**	bne	a5,zero,.L[0-9]+
**	ret
*/

// A const array of vFloat, with the barrier before the loop.
void barrier_array () {
  const vFloat k[2] = {0.0083751315f, -0.5f};
  __asm__ volatile ("" ::: "memory");
#pragma GCC unroll 2
  for (int d = 0; d < 8; d++) {
    vFloat x = dst_reg[0];
    dst_reg[0] = x * k[0] + k[1];
    dst_reg++;
  }
}
/*
**_Z13barrier_arrayv:
**	SFPLOADI	L1, 14297, 2
**	SFPLOADI	L1, 15369, 8	# LV:L1
**	SFPLOADI	L2, 48896, 0
**	li	a5,8
**	TTREPLAY	0, 4, 1, 1
**	SFPLOAD	L0, 0, 0, 7
**	SFPMAD	L0, L0, L1, L2, 0
**	SFPSTORE	L0, 0, 0, 7
**	TTINCRWC	0, 2, 0, 0
**	TTREPLAY	0, 4, 0, 0
**	addi	a5,a5,-2
**	bne	a5,zero,.L[0-9]+
**	ret
*/

// A const vInt is cleared too, checked in the dump only.
void barrier_int () {
  const vInt ival = 0x1234;
  __asm__ volatile ("" ::: "memory");
#pragma GCC unroll 2
  for (int d = 0; d < 8; d++) {
    vInt x = dst_reg[0];
    dst_reg[0] = x + ival;
    dst_reg++;
  }
}

sfpi_inline vFloat pass_volatile (vFloat c) {
  *mbox = 1;
  return c;
}

// A by-value copy of the constant is returned after a volatile store.
void volatile_callee () {
  const vFloat c = 0.0083751315f;
#pragma GCC unroll 2
  for (int d = 0; d < 8; d++) {
    vFloat x = dst_reg[0];
    dst_reg[0] = x * pass_volatile (c);
    dst_reg++;
  }
}
/*
**_Z15volatile_calleev:
**	SFPLOADI	L1, 14297, 2
**	SFPLOADI	L1, 15369, 8	# LV:L1
**	lui	a5,%hi\(mbox\)
**	lw	a3,%lo\(mbox\)\(a5\)
**	li	a4,1
**	li	a5,8
**	SFPLOAD	L0, 0, 0, 7
**	sw	a4,0\(a3\)
**	SFPMUL	L0, L0, L1, 0
**	SFPSTORE	L0, 0, 0, 7
**	TTINCRWC	0, 2, 0, 0
**	SFPLOAD	L0, 0, 0, 7
**	sw	a4,0\(a3\)
**	SFPMUL	L0, L0, L1, 0
**	SFPSTORE	L0, 0, 0, 7
**	TTINCRWC	0, 2, 0, 0
**	addi	a5,a5,-2
**	bne	a5,zero,.L[0-9]+
**	ret
*/

sfpi_inline vFloat pass_opaque (vFloat c) {
  opaque ();
  return c;
}

// A by-value copy of the constant is returned after an opaque call.
void opaque_callee () {
  const vFloat c = 0.0083751315f;
#pragma GCC unroll 2
  for (int d = 0; d < 8; d++) {
    vFloat x = dst_reg[0];
    dst_reg[0] = x * pass_opaque (c);
    dst_reg++;
  }
}
/*
**_Z13opaque_calleev:
**	addi	sp,sp,-16
**	sw	ra,12\(sp\)
**	sw	s0,8\(sp\)
**	SFPLOADI	L1, 14297, 2
**	SFPLOADI	L1, 15369, 8	# LV:L1
**	li	s0,8
**	SFPLOAD	L0, 0, 0, 7
**	call	_Z6opaquev
**	SFPMUL	L0, L0, L1, 0
**	SFPSTORE	L0, 0, 0, 7
**	TTINCRWC	0, 2, 0, 0
**	SFPLOAD	L0, 0, 0, 7
**	call	_Z6opaquev
**	SFPMUL	L0, L0, L1, 0
**	SFPSTORE	L0, 0, 0, 7
**	TTINCRWC	0, 2, 0, 0
**	addi	s0,s0,-2
**	bne	s0,zero,.L[0-9]+
**	lw	ra,12\(sp\)
**	lw	s0,8\(sp\)
**	addi	sp,sp,16
**	jr	ra
*/

struct Box {
  unsigned v;
  Box (unsigned x) : v (x) {}
};
extern void use (const Box *);

// A const object holding no SFPU value stays read-only.
void scalar_const (unsigned x) {
  const Box scalar (x);
  use (&scalar);
}

struct Ref {
  const vFloat &r;
  Ref (const vFloat &x) : r (x) {}
};

// A const object holding only a reference to a vFloat stays read-only.
void ref_const () {
  vFloat v = 0.0083751315f;
  const Ref ref (v);
  vFloat x = dst_reg[0];
  dst_reg[0] = x * ref.r;
}
