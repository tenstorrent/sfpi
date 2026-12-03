// { dg-do compile }
// { dg-options "-mcpu=tt-wh -O2 -mno-tt-fixes" }
// { dg-final { scan-assembler "fence\\trw,rw" } }
// { dg-final { scan-assembler-not "nop; nop" } }

void f ()
{
  __sync_synchronize ();
}
