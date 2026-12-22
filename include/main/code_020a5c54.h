#pragma once

#include "types.h"
#include "sound_archive_load.h"
#include "code_020beeb4.h"
#include "code_020bd20c.h"

struct Unk020a5c54 {
    /* 000 */ s32 mUnk_00;
    /* 004 */ s32 mUnk_04;
    /* 008 */ u8 *mUnk_08;
    /* 00c */ void *mUnk_0c[2];
    /* 014 */ NNSSndHeap *mUnk_14[2];
    /* 01c */ u8 mUnk_1c[2][0x8c];
    /* 134 */ NNSSndSeqPlayer *mUnk_134[2];
    /* 13c */ s32 mUnk_13c[2];
    /* 144 */ s32 mUnk_144[2];
    /* 14c */ s32 mUnk_14c;
    /* 150 */ u8 mUnk_150;
};

s32 func_020a5c54(Unk020a5c54 *a);

void func_020a5cac(Unk020a5c54 *a, s32 b);

void func_020a5ce0(Unk020a5c54 *a, s32 b);

s32 func_020a5d28(Unk020a5c54 *a, s32 b);

s32 func_020a5d50(Unk020a5c54 *a, u32 b, s32 c);

#include "code_020bc990.h"

struct Unk020a5c54;

extern u8 data_020ef1a8[];
extern char data_020ef1b4[];

void func_020a5df4(Unk020a5c54 *a);
Unk020a5c54 *func_020a5e8c(Unk020a5c54 *a);
Unk020a5c54 *func_020a5ec8(Unk020a5c54 *a);

typedef struct Unk020f4fb4 {
    /* 00 */ void *mUnk_00;
    /* 04 */ struct NNSSndHeap *mUnk_04;
    /* 08 */ void *mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
} Unk020f4fb4;

void func_020a5f3c(Unk020f4fb4 *a, s32 b);
void func_020a5f58(Unk020f4fb4 *a, s32 b);
s32 func_020a5f7c(Unk020f4fb4 *a);
void func_020a5fa8(Unk020f4fb4 *a, s32 b, s32 c);

s32 func_020a6038();
