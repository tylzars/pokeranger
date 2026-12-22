#pragma once

#include "types.h"
#include "code_020c07bc.h"
#include "code_020be510.h"
#include "linked_list_ops.h"
#include "code_020c0380.h"

extern NNSFndList sFreeCommandList;
extern Unk020f5ab0 data_020f5e60;
extern NNSSndStrmPlayer data_020f6318[4];

#ifdef __cplusplus
extern "C" {
#endif

void func_020c1204(s32 a, NNSSndHeap *b);
BOOL func_020c1128(NNSSndHeap *a);
BOOL func_020c10a8(NNSSndStrmPlayer **a, s32 b, s32 c, s32 d, s32 e);

#ifdef __cplusplus
}
#endif
