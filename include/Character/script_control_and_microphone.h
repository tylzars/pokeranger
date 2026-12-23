#pragma once

#include "types.h"
#include "Character/script_control_create.h"
// parts of a message sound code
#define MESSAGE_SOUND_KIND_MASK 0xf000
#define MESSAGE_SOUND_ID_MASK 0xffff0fff
#define MESSAGE_SOUND_KIND_FGM 0
#define MESSAGE_SOUND_KIND_SEQ 0x1000
#define MESSAGE_SOUND_KIND_WAZA 0x2000
#include "Character/move_controls_and_palette_anim.h"

struct ScriptControlState {
    /* 00 */ u8 mHomePending;
    /* 01 */ u8 pad_01[0x3];
    /* 04 */ s32 mHomeX;
    /* 08 */ s32 mHomeY;
    /* 0c */ s32 mHomeZ;
};

class ScriptControlRandomDir : public ControlTurn {
public:
    ScriptControlRandomDir() : ControlTurn(RADIANS_HALF_TURN, RADIANS_HALF_TURN) {
        mFirstPick = TRUE;
        mPickTimer = 0;
    }
    virtual ~ScriptControlRandomDir() {}
    virtual void UpdateControl(Character *ownerAddress);
    virtual s32 GetScriptControlId();

    /* 20 */ u8 mFirstPick;
    /* 21 */ u8 pad_21[0x3];
    /* 24 */ s32 mPickTimer;
};

class ScriptControlLookPlayer : public ControlTurnChar {
public:
    ScriptControlLookPlayer() : ControlTurnChar(0, RADIANS_HALF_TURN, 0) {
        mLookingAtPlayer = 0;
        mCallCount = 0;
    }
    virtual ~ScriptControlLookPlayer() {}
    virtual void UpdateControl(Character *ownerAddress);
    virtual s32 GetScriptControlId();

    /* 29 */ u8 mLookingAtPlayer;
    /* 2a */ u8 mCallCount;
};

class ScriptControlRandomWalk : public ControlWalk {
public:
    static void *operator new(unsigned long size);
    ScriptControlRandomWalk(Vec3 *targetPosition);
    virtual ~ScriptControlRandomWalk() {}
    virtual void UpdateControl(Character *ownerAddress);
    virtual s32 GetScriptControlId();
    virtual void SaveState(ScriptControlState *state);
    virtual void RestoreState(ScriptControlState *state);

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
void PlayMessageSound(u32 taggedId);
void SetWazaVolume(WazaSound *waza, s32 volume);

extern MicrophoneHistory *gMicrophoneHistory;
