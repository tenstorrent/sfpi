// { dg-do-compile }
// { dg-additional-options "-mcpu=tt-qsr64-rocc -O2" }
// { dg-final { check-function-bodies "**" "" } }

// A value-producing rocc insn of any unit can fill the response fifo, so a
// barrier is needed before the next value-producing addrgen, even if one
// precedes the earlier insn.

unsigned long nop_reads_peek () {
  __builtin_riscv_ttrocc_nop ();
  unsigned long a = __builtin_riscv_ttrocc_cmdbuf_rd_reg (0, 1);
  unsigned long b = __builtin_riscv_ttrocc_cmdbuf_rd_reg (0, 2);
  unsigned long c = __builtin_riscv_ttrocc_addrgen_peek_src (0);
  return a + b + c;
}
/*
**_Z14nop_reads_peekv:
**	tt.rocc.nop
**	tt.rocc.cmdbuf_rd_reg	a5,0,1,x0,x0
**	tt.rocc.cmdbuf_rd_reg	a4,0,2,x0,x0
**	tt.rocc.nop
**	tt.rocc.addrgen_peek_src	a0,0
**	add	a5,a5,a4
**	add	a0,a5,a0
**	ret
*/

unsigned long peek_reads_peek () {
  unsigned long c = __builtin_riscv_ttrocc_addrgen_peek_src (0);
  unsigned long a = __builtin_riscv_ttrocc_cmdbuf_rd_reg (0, 1);
  unsigned long b = __builtin_riscv_ttrocc_cmdbuf_rd_reg (0, 2);
  unsigned long d = __builtin_riscv_ttrocc_addrgen_peek_src (0);
  return a + b + c + d;
}
/*
**_Z15peek_reads_peekv:
**	tt.rocc.nop
**	tt.rocc.addrgen_peek_src	a5,0
**	tt.rocc.cmdbuf_rd_reg	a3,0,1,x0,x0
**	tt.rocc.cmdbuf_rd_reg	a4,0,2,x0,x0
**	tt.rocc.nop
**	tt.rocc.addrgen_peek_src	a0,0
**	add	a5,a5,a3
**	add	a5,a5,a4
**	add	a0,a5,a0
**	ret
*/

unsigned long others () {
  __builtin_riscv_ttrocc_nop ();
  unsigned long a = __builtin_riscv_ttrocc_scmdbuf_rd_reg (1);
  unsigned long b = __builtin_riscv_ttrocc_cmdbuf_get_vc_space (0);
  unsigned long c = __builtin_riscv_ttrocc_addrgen_rd_reg (0, 1);
  return a + b + c;
}
/*
**_Z6othersv:
**	tt.rocc.nop
**	tt.rocc.scmdbuf_rd_reg	a5,1,x0,x0
**	tt.rocc.cmdbuf_get_vc_space	a4,0
**	tt.rocc.nop
**	tt.rocc.addrgen_rd_reg	a0,0,1,x0,x0
**	add	a5,a5,a4
**	add	a0,a5,a0
**	ret
*/

// A non-value-producing rocc insn does not need a barrier.
unsigned long write_peek () {
  __builtin_riscv_ttrocc_nop ();
  __builtin_riscv_ttrocc_dbg_postcode (5);
  return __builtin_riscv_ttrocc_addrgen_peek_src (0);
}
/*
**_Z10write_peekv:
**	tt.rocc.nop
**	li	a5,5
**	tt.rocc.dbg_postcode	a5
**	tt.rocc.addrgen_peek_src	a0,0
**	ret
*/
