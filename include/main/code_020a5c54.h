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
