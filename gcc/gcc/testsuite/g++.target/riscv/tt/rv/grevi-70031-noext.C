// { dg-additional-options "-march=rv32im_zbkb -mabi=ilp32 -O2" }

unsigned grev (unsigned a) {
  return __builtin_riscv_grevi_32 (a, 1); // { dg-error "not declared" }
}
