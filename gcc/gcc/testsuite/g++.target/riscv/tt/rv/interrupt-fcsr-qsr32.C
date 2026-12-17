// { dg-options "-mcpu=tt-qsr32 -fno-exceptions -fno-rtti -O2" }

// An interrupt handler that uses FP registers saves and restores fcsr.

extern float a, b;

void __attribute__ ((interrupt ("machine"))) handler ()
{
  a = a * b;
}
// { dg-final { scan-assembler {\tfsw\tf[a-z0-9]+,[0-9]+\(sp\)} } }
// { dg-final { scan-assembler {\tfrcsr\t} } }
// { dg-final { scan-assembler {\tfscsr\t} } }
