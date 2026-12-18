// { dg-do compile }
// { dg-options "-O2 -fno-toplevel-reorder -mcpu=tt-wh -fchecking=2 -fdump-tree-rvtt_init_code" }

// As init-code-8.C, with optimization and output in source order
// (which also turns section anchors off, so each object is initialized
// on its own here too).

#include "init-code-8.C"

// { dg-final { scan-tree-dump "4 objects, 104 bytes, 1 images" "rvtt_init_code" } }
// { dg-final { scan-tree-dump "rvtt_init_data call: 5 stores, 2 loops" "rvtt_init_code" } }
// { dg-final { scan-assembler-not "init_data" } }
// { dg-final { scan-assembler-not "\\.section\t\\.s?data" } }
// { dg-final { scan-assembler-not "\t\\.data" } }
