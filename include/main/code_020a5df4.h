#pragma once

#include "types.h"
#include "main/code_020a5c54.h"
#include "main/unk_types.h"
#include "code_020c07bc.h"

extern u8 data_020ef1a8[];
extern u8 data_020ef1b4[];

extern "C" {
void func_020be1a8(void *a, void *b, s32 c);
void func_020c1004(s32 a);
s32 func_020c0f48(NNSSndStrmPlayer **a);
void func_020c104c(NNSSndStrmPlayer **a, s32 b, s32 c, s32 d, s32 e);
void func_020c1204(s32 a, struct NNSSndHeap *b);
void func_020be3c4(void *a, void *b, void *c, s32 d);
void func_020bf404(s32 a, void *b);
}

void func_020a5df4(Unk020a5c54 *a);
Unk020a5c54 *func_020a5e8c(Unk020a5c54 *a);
Unk020a5c54 *func_020a5ec8(Unk020a5c54 *a);
void func_020a5f3c(Unk020f4fb4 *a, s32 b);
void func_020a5f58(Unk020f4fb4 *a, s32 b);
s32 func_020a5f7c(Unk020f4fb4 *a);
void func_020a5fa8(Unk020f4fb4 *a, s32 b, s32 c);
