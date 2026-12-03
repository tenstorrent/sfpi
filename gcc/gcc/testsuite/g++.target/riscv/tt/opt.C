// { dg-options "-mcpu=tt-bh -O2 -fno-exceptions -fno-rtti" }

#if __OPTIMIZE__ != 2
#error "__OPTIMIZE__ not set correctly for us"
#endif
