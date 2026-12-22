#pragma once

#include "types.h"
#include "sound_archive_load.h"
#include "code_020beeb4.h"
#include "code_020bd20c.h"

// plays the sounds of the waza sound archive files on two players in turn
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

s32 func_020a5c54(Unk020a5c54 *waza);

void func_020a5cac(Unk020a5c54 *waza, s32 fadeFrames);

void func_020a5ce0(Unk020a5c54 *waza, s32 serial);

s32 func_020a5d28(Unk020a5c54 *waza, s32 soundId);

s32 PlayWazaSoundEx(Unk020a5c54 *waza, u32 soundId, s32 volume);

#include "code_020bc990.h"

struct Unk020a5c54;

extern Unk020a5c54 *data_020f4fb8;

void InitWazaSoundPlayers(Unk020a5c54 *sounds);
Unk020a5c54 *func_020a5e8c(Unk020a5c54 *waza);
Unk020a5c54 *func_020a5ec8(Unk020a5c54 *waza);

typedef struct Unk020f4fb4 {
    /* 00 */ void *mUnk_00;
    /* 04 */ struct NNSSndHeap *mUnk_04;
    /* 08 */ void *mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
} Unk020f4fb4;

void func_020a5f3c(Unk020f4fb4 *stream, s32 volume);
void func_020a5f58(Unk020f4fb4 *stream, s32 fadeFrames);
BOOL IsStreamPlaying(Unk020f4fb4 *stream);
void func_020a5fa8(Unk020f4fb4 *stream, s32 number, s32 isStreamNo);

BOOL IsSpeciesTableLoaded();
