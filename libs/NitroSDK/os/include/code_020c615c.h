#pragma once

#include "types.h"
#include "sound_archive_load.h"

typedef void (*Unk020f699cB)(OSThread *a, OSThread *b);
#ifdef __cplusplus
extern "C" {
#endif

void func_020c615c(void);
Unk020f699cB func_020c6170(Unk020f699cB a);

#ifdef __cplusplus
}
#endif
typedef struct Unk020f699c {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    union {
        /* 04 */ u16 mUnk_04;
        /* 04 */ OSThread *mUnk_04B;
    };
    /* 08 */ OSThread *mUnk_08;
    /* 0c */ OSThread *mUnk_0c;
    /* 10 */ Unk020f699cB mUnk_10;
    /* 14 */ OSThread *mUnk_14[16];
} Unk020f699c;

extern Unk020f699c data_020f699c;
