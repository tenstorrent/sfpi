// { dg-additional-options "-mcpu=tt-qsr32 -O2" }

unsigned bad_range (unsigned a) {
  return __builtin_riscv_grevi_32 (a, 32); // { dg-error "invalid argument" }
}

unsigned bad_var (unsigned a, unsigned char s) {
  return __builtin_riscv_grevi_32 (a, s); // { dg-error "invalid argument" }
}
