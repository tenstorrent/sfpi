// { dg-do compile }
// { dg-options "-O2 -fdata-sections -mcpu=tt-wh -fdump-tree-rvtt_init_code" }

// With -fdata-sections, objects are not laid out in blocks either.

#include "init-code-20.C"

// { dg-final { scan-tree-dump "7 objects, 213 bytes, 1 images" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "rvtt_init_data call: 7 stores, 2 loops" "rvtt_init_code" } }
// { dg-final { scan-assembler-not "\\.section\t\\.s?data" } }
