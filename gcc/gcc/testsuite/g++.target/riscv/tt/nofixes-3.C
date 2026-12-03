// { dg-do compile }
// { dg-options "-mcpu=tt-wh -O2 -mtt-fix-whfence" }
// { dg-final { scan-assembler "nop; nop" } }

void f ()
{
  __sync_synchronize ();
}
