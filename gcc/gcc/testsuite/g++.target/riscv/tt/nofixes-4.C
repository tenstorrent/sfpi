// { dg-do compile }
// { dg-options "-mcpu=tt-wh -O2 -mno-tt-fix-whfence" }
// { dg-final { scan-assembler "fence\\trw,rw" } }

void f ()
{
  __sync_synchronize ();
}
