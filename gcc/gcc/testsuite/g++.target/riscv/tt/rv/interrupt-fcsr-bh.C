// { dg-options "-mcpu=tt-bh -fno-exceptions -fno-rtti -O2" }

// Under xttfbh there is no fcsr to save in an interrupt handler that
// uses FP registers.

extern float a, b;

void __attribute__ ((interrupt ("machine"))) handler ()
{
  a = a * b;
}
// { dg-final { scan-assembler {\tfsw\tf[a-z0-9]+,[0-9]+\(sp\)} } }
// { dg-final { scan-assembler-not {\tfrcsr\t} } }
// { dg-final { scan-assembler-not {\tfscsr\t} } }
