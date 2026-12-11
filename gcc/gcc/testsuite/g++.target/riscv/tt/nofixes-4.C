// { dg-do compile }
// { dg-options "-mcpu=tt-wh -O2 -mno-tt-fix-fence" }
// { dg-final { scan-assembler "fence\\trw,rw" } }

void f ()
{
  __sync_synchronize ();
}
