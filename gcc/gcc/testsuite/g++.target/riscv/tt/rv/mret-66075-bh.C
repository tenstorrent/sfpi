// { dg-options "-mcpu=tt-bh -fno-exceptions -fno-rtti -O2" }

// The mret erratum fix is off by default for tt-bh.

void __attribute__ ((interrupt ("machine"))) handler ()
{
}
// { dg-final { scan-assembler-not {\n1:\tmret; j 1b\n} } }
