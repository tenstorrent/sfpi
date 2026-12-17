// { dg-do assemble }
// { dg-additional-options "-mcpu=tt-bh -O2" }

unsigned grev (unsigned a) {
  return __builtin_riscv_grevi_32 (a, 0) ^ __builtin_riscv_grevi_32 (a, 31);
}
