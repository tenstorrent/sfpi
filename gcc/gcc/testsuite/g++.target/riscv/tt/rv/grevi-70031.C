// { dg-options "-mcpu=tt-qsr32 -fno-exceptions -fno-rtti -O2" }
// { dg-final { check-function-bodies "**" "" } }

unsigned grev0 (unsigned a) { return __builtin_riscv_grevi_32 (a, 0); }
/*
**_Z5grev0j:
**	grevi	a0,a0,0
**	ret
*/

unsigned grev1 (unsigned a) { return __builtin_riscv_grevi_32 (a, 1); }
/*
**_Z5grev1j:
**	grevi	a0,a0,1
**	ret
*/

unsigned brev8 (unsigned a) { return __builtin_riscv_grevi_32 (a, 7); }
/*
**_Z5brev8j:
**	grevi	a0,a0,7
**	ret
*/

unsigned rev8 (unsigned a) { return __builtin_riscv_grevi_32 (a, 24); }
/*
**_Z4rev8j:
**	grevi	a0,a0,24
**	ret
*/

unsigned grev31 (unsigned a) { return __builtin_riscv_grevi_32 (a, 31); }
/*
**_Z6grev31j:
**	grevi	a0,a0,31
**	ret
*/
