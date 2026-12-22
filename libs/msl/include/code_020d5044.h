#pragma once

#include "types.h"

typedef struct Unk020d4de0 {
    /* 0x00 */ u8 mUnk_00;
    /* 0x01 */ u8 mUnk_01;
    /* 0x02 */ u8 mUnk_02;
    /* 0x03 */ u8 mUnk_03;
    /* 0x04 */ u8 mUnk_04;
    /* 0x05 */ u8 mUnk_05;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ s32 mUnk_12;
} Unk020d4de0;

extern const u16 data_020e3d38[128];

#ifdef __cplusplus
extern "C" {
#endif

u8 *func_020d5044(u8 *a, u8 **b, Unk020d4de0 *c);

#ifdef __cplusplus
}
#endif
