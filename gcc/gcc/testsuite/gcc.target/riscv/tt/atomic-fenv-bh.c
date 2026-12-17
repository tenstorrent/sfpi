/* { dg-do compile } */
/* { dg-options "-mcpu=tt-bh -O2" } */

/* Under xttfbh there is no fcsr to save around atomic compound
   assignment.  */

_Atomic float x;

void
add (float y)
{
  x += y;
}

/* { dg-final { scan-assembler-not {\tfrcsr\t} } } */
/* { dg-final { scan-assembler-not {\tfscsr\t} } } */
/* { dg-final { scan-assembler-not {\tfrflags\t} } } */
/* { dg-final { scan-assembler-not {\tfsflags\t} } } */
