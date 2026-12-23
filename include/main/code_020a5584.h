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
    virtual s32 GetScriptControlId();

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
    virtual s32 GetScriptControlId();

    /* 29 */ u8 mUnk_29;
    /* 2a */ u8 mCallCount;
};

class ScriptControlRandomWalk : public ControlWalk {
public:
    static void *operator new(unsigned long a);
    ScriptControlRandomWalk(Unk020067acB *a);
    virtual ~ScriptControlRandomWalk() {}
    virtual void func_v2(Unk02003260A *a);
    virtual s32 GetScriptControlId();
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
struct MicrophoneHistory;

s32 FindNearestPlayerIndex(Vec3 *position, s32 range);
u8 GetMicrophoneHistoryValue(MicrophoneHistory *history, u8 *values, s32 offset);
void RefreshMicrophoneStats(MicrophoneHistory *history);
BOOL IsMicrophoneLoud(MicrophoneHistory *history, u32 strength);
void UpdateMicrophoneHistory(MicrophoneHistory *history);
MicrophoneHistory *ReleaseMicrophoneHistory(MicrophoneHistory *history);
MicrophoneHistory *InitMicrophoneHistory(MicrophoneHistory *history);
void func_020a5b90(u32 taggedId);
void SetWazaVolume(WazaSound *waza, s32 volume);

extern MicrophoneHistory *gMicrophoneHistory;
