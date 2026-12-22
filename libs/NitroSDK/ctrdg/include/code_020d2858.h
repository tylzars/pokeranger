#pragma once

#include "types.h"

typedef union Unk020f9d80 {
    struct {
        /* 00 */ u8 mUnk_00[4];
        /* 04 */ u8 mUnk_04[0x9c];
    };
    struct {
        /* 00 */ u8 mUnk_00_b[0x80];
        /* 80 */ u8 mUnk_80[0x2c];
        /* ac */ u32 mUnk_ac;
        /* b0 */ u16 mUnk_b0;
        /* b2 */ u8 mUnk_b2[3];
        /* b5 */ u8 mUnk_b5[3];
        /* b8 */ u8 mUnk_b8[6];
        /* be */ u16 mUnk_be;
    };
} Unk020f9d80;

#ifdef __cplusplus
extern "C" {
#endif

void func_020d2858(void);
void func_020d2a24(void);

extern s32 (*data_020f9d6c)(void);

#ifdef __cplusplus
}
#endif
