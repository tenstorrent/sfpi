// { dg-options "-mcpu=tt-qsr32 -fno-exceptions -fno-rtti -O2" }

// The mret erratum fix is on by default for tt-qsr32.

void __attribute__ ((interrupt ("machine"))) handler ()
{
}
// { dg-final { scan-assembler {\n1:\tmret; j 1b\n} } }
