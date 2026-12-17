/* { dg-do compile } */
/* { dg-options "-mcpu=tt-qsr32 -O2" } */

/* tt-qsr32 has xttfcsr, so there is no fflags CSR, and atomic compound
   assignment saves and restores all of fcsr.  */

_Atomic float x;

void
add (float y)
{
  x += y;
}

/* { dg-final { scan-assembler {\tfrcsr\t} } } */
/* { dg-final { scan-assembler {\tfscsr\t} } } */
/* { dg-final { scan-assembler-not {\tfrflags\t} } } */
/* { dg-final { scan-assembler-not {\tfsflags\t} } } */
/* { dg-final { scan-assembler-not {fflags} } } */
