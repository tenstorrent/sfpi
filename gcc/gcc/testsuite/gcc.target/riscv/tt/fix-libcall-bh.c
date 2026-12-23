/* { dg-do compile } */
/* { dg-options "-mcpu=tt-bh -mabi=ilp32f -O2" } */

/* xttfbh has no float to integer conversion instructions, so these
   must be libcalls, even with the hard-float ABI.  libgcc must
   provide them.  */

int f_si (float a) { return a; }
unsigned f_usi (float a) { return a; }
long long f_di (float a) { return a; }
unsigned long long f_udi (float a) { return a; }
short f_hi (float a) { return a; }
unsigned char f_uqi (float a) { return a; }

/* { dg-final { scan-assembler-times {\t(call|tail)\t__fixsfsi\M} 2 } } */
/* { dg-final { scan-assembler-times {\t(call|tail)\t__fixunssfsi\M} 2 } } */
/* { dg-final { scan-assembler-times {\t(call|tail)\t__fixsfdi\M} 1 } } */
/* { dg-final { scan-assembler-times {\t(call|tail)\t__fixunssfdi\M} 1 } } */
/* { dg-final { scan-assembler-not {\tfcvt\.[wl]} } } */
