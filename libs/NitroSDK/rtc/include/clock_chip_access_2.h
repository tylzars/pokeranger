#pragma once

#include "types.h"

typedef struct Unk020cebfc {
    /* 00 */ volatile s32 mUnk_00;
    /* 04 */ void (*mUnk_04)();
    /* 08 */ s32 *mUnk_08;
    /* 0c */ s32 *mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ void (*mUnk_1c)(void);
    /* 20 */ s32 mUnk_20;
} Unk020cebfc;

#ifdef __cplusplus
extern "C" {
#endif

void RtcGetResultCallback(s32 a);
u32 RtcBCD2HEX(u32 bcd);

#ifdef __cplusplus
}
#endif
