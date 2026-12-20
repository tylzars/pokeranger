#pragma once

#include "types.h"
#include "code_020c07bc.h"

typedef struct Unk020c0aac {
    /* 0 */ u32 mUnk_00;
    /* 4 */ u8 mUnk_04;
    /* 5 */ u8 mUnk_05;
    /* 6 */ u8 mUnk_06;
    /* 7 */ u8 mUnk_07;
} Unk020c0aac;

#ifdef __cplusplus
extern "C" {
#endif

BOOL func_020c0aac(NNSSndStrmPlayer **a, Unk020c0aac *b, s32 c, s32 d, s32 e, u32 f,
                   void (*g)(s32 a, s32 b, void *c[], s32 d, s32 e, s32 f), s32 h,
                   BOOL (*i)(s32 a, u32 *b, u32 *c, void *d), void *j);

#ifdef __cplusplus
}
#endif
