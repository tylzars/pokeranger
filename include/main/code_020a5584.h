#pragma once

#include "types.h"
#include "main/code_020027b8.h"
#include "main/code_02005fe8.h"

struct Unk020067acC {
    /* 00 */ u8 mHomePending;
    /* 01 */ u8 pad_01[0x3];
    /* 04 */ s32 mHomeX;
    /* 08 */ s32 mHomeY;
    /* 0c */ s32 mHomeZ;
};

class ScriptControlRandomDir : public ControlTurn {
public:
    ScriptControlRandomDir() : ControlTurn(0x3244, 0x3244) {
        mFirstPick = TRUE;
        mPickTimer = 0;
    }
    virtual ~ScriptControlRandomDir() {}
    virtual void func_v2(Unk02003260A *a);
    virtual s32 func_v7();

    /* 20 */ u8 mFirstPick;
    /* 21 */ u8 pad_21[0x3];
    /* 24 */ s32 mPickTimer;
};

class ScriptControlLookPlayer : public ControlTurnChar {
public:
    ScriptControlLookPlayer() : ControlTurnChar(0, 0x3244, 0) {
        mUnk_29 = 0;
        mCallCount = 0;
    }
    virtual ~ScriptControlLookPlayer() {}
    virtual void func_v2(Unk02003260A *a);
    virtual s32 func_v7();

    /* 29 */ u8 mUnk_29;
    /* 2a */ u8 mCallCount;
};

class ScriptControlRandomWalk : public ControlWalk {
public:
    static void *operator new(unsigned long a);
    ScriptControlRandomWalk(Unk020067acB *a);
    virtual ~ScriptControlRandomWalk() {}
    virtual void func_v2(Unk02003260A *a);
    virtual s32 func_v7();
    virtual void func_v8(Unk020067acC *a);
    virtual void func_v9(Unk020067acC *a);

    /* 5c */ u8 mHomePending;
    /* 5d */ u8 pad_5d[0x3];
    /* 60 */ s32 mPickTimer;
    /* 64 */ s32 mHomeX;
    /* 68 */ s32 mHomeY;
    /* 6c */ s32 mHomeZ;
};

struct WazaSound;
struct Unk020f4fb0;

struct PartyPositionView {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ Vec3 mPosition;
};

s32 FindNearestPlayerIndex(Vec3 *position, s32 range);
u8 GetMicrophoneHistoryValue(Unk020f4fb0 *history, u8 *values, s32 offset);
void RefreshMicrophoneStats(Unk020f4fb0 *history);
BOOL IsMicrophoneLoud(Unk020f4fb0 *history, u32 strength);
void UpdateMicrophoneHistory(Unk020f4fb0 *history);
Unk020f4fb0 *ReleaseMicrophoneHistory(Unk020f4fb0 *history);
Unk020f4fb0 *InitMicrophoneHistory(Unk020f4fb0 *history);
void func_020a5b90(u32 taggedId);
void SetWazaVolume(WazaSound *waza, s32 volume);

extern Unk020f4fb0 *gMicrophoneHistory;
