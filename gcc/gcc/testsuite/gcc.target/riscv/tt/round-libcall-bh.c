/* { dg-do compile } */
/* { dg-options "-mcpu=tt-bh -mabi=ilp32f -O2 -ffast-math" } */

/* xttfbh has no float to integer conversion instructions, so the
   rounding builtins must become libcalls, even under -ffast-math.  */

long f_lrint (float a) { return __builtin_lrintf (a); }
long f_lround (float a) { return __builtin_lroundf (a); }
long f_lfloor (float a) { return __builtin_lfloorf (a); }
long f_lceil (float a) { return __builtin_lceilf (a); }
float f_trunc (float a) { return __builtin_truncf (a); }
float f_round (float a) { return __builtin_roundf (a); }
float f_floor (float a) { return __builtin_floorf (a); }
float f_ceil (float a) { return __builtin_ceilf (a); }
float f_rint (float a) { return __builtin_rintf (a); }
float f_nearbyint (float a) { return __builtin_nearbyintf (a); }
float f_roundeven (float a) { return __builtin_roundevenf (a); }

/* { dg-final { scan-assembler-times {\t(call|tail)\tlrintf\M} 1 } } */
/* { dg-final { scan-assembler-times {\t(call|tail)\tlroundf\M} 1 } } */
/* { dg-final { scan-assembler-times {\t(call|tail)\tfloorf\M} 2 } } */
/* { dg-final { scan-assembler-times {\t(call|tail)\tceilf\M} 2 } } */
/* { dg-final { scan-assembler-times {\t(call|tail)\ttruncf\M} 1 } } */
/* { dg-final { scan-assembler-times {\t(call|tail)\troundf\M} 1 } } */
/* { dg-final { scan-assembler-times {\t(call|tail)\trintf\M} 1 } } */
/* { dg-final { scan-assembler-times {\t(call|tail)\tnearbyintf\M} 1 } } */
/* { dg-final { scan-assembler-times {\t(call|tail)\troundevenf\M} 1 } } */
/* { dg-final { scan-assembler-times {\t(call|tail)\t__fixsfsi\M} 2 } } */
/* { dg-final { scan-assembler-not {\tfcvt\.[wl]} } } */
/* { dg-final { scan-assembler-not {\tfrrm\t} } } */
/* { dg-final { scan-assembler-not {\tfsrm\t} } } */
