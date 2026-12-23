#include "main/code_020dc684.h"
#include "main/code_0209b2f0.h"
#include "main/code_020a5584.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b2bb8.h"
#include "main/code_020148d4.h"
#include "main/code_02007818.h"
#include "main/code_020b126c.h"
#include "main/code_020b132c.h"
#include "main/code_020b46fc.h"
#include "main/code_02020478.h"
#include "main/code_020a5c54.h"
#include "main/code_020346f0.h"
#include "code_020be190.h"
#include "code_020bd20c.h"
#include "code_020c6950.h"
#include "main/code_020027b8.h"
#include "main/code_020147d4.h"
#include "main/code_0201a654.h"
#include "main/code_0200f410.h"
#include "main/code_0201c424.h"
#include "main/code_0201dba4.h"
#include "main/code_02001afc.h"
#include "main/code_02003e88.h"
#include "main/code_020021e8.h"
#include "main/code_02003260.h"
#include "main/code_0201a2bc.h"
#include "main/code_0201f8d4.h"
#include "main/code_0201a5c8.h"
#include "main/code_0201e754.h"
#include "main/code_0201f150.h"
#include "main/code_02040018.h"
#include "main/code_02047210.h"
#include "main/code_0206facc.h"
#include "main/code_02092d04.h"
#include "main/code_02097f4c.h"
#include "main/code_0209b054.h"
#include "main/code_0209b0fc.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_0206fd84.h"
#include "main/code_0209af3c.h"
#include "main/code_02007bc4.h"
#include "main/code_02097e70.h"
#include "main/code_02098a3c.h"
#include "main/code_02002708.h"
#include "main/code_020029a8.h"
#include "main/code_0201a104.h"
#include "main/code_0209abc0.h"
#include "main/code_020d93b4.h"

#pragma thumb on

StreamSound *gStreamSound;
MicrophoneHistory *gMicrophoneHistory;

static inline s32 func_020a56b8_inline(RandomState *r, u32 n) {
    u32 a;
    r->mValue *= RANDOM_MULTIPLIER;
    a = r->mValue;
    r->mValue *= RANDOM_MULTIPLIER;
    return (u64) ((s64) ((a & 0xffff0000) | (r->mValue >> 16)) * n) >> 32;
}

inline Control::~Control() {
    mInUse = 0;
}

void SetWazaVolume(WazaSound *waza, s32 volume) {
    s32 i;
    if (volume < 0) {
        volume = 0;
    }
    if (volume > 127) {
        volume = 127;
    }
    waza->mVolume = volume;
    for (i = 0; i < 2; i++) {
        NNS_SndArcSetCurrent(&waza->mSoundArcs[i]);
        NNS_SndPlayerSetVolume(&waza->mSeqPlayers[i], volume);
    }
}

void func_020a5b90(u32 taggedId) {
    HSN::FgmHandle handle;
    switch (taggedId & 0xf000) {
        case 0:
            handle.HSN::FgmHandle::Play(taggedId & 0xffff0fff);
            break;
        case 0x1000:
            gModeMgr->vfunc_84(taggedId & 0xffff0fff, 0);
            break;
        case 0x2000:
            PlayWazaSound(gWazaSound, taggedId & 0xffff0fff);
            break;
    }
}

MicrophoneHistory *InitMicrophoneHistory(MicrophoneHistory *history) {
    s32 i;
    history->mWriteIndex = 0;
    history->mLevelSum = 0;
    history->mPeakLevel = 0;
    history->mSumsValid = FALSE;
    history->mMicrophoneDisabled = FALSE;
    gMicrophoneHistory = history;
    history->mLastQueryVBlank = ((OSSystemWork *) 0x027ffc00)->mVblankCount;
    for (i = 0; i < 30; i++) {
        history->mLevels[i] = 0;
        history->mLevelChanges[i] = 0;
    }
    SetMicrophoneEnabled(gMicrophone, TRUE);
    return history;
}

MicrophoneHistory *ReleaseMicrophoneHistory(MicrophoneHistory *history) {
    SetMicrophoneEnabled(gMicrophone, FALSE);
    gMicrophoneHistory = NULL;
    return history;
}

// Sample the microphone into the level and change rings.
void UpdateMicrophoneHistory(MicrophoneHistory *history) {
    u32 sample;
    if (((OSSystemWork *) 0x027ffc00)->mVblankCount - history->mLastQueryVBlank > 600) {
        if (history->mMicrophoneDisabled == 0) {
            SetMicrophoneEnabled(gMicrophone, FALSE);
            history->mMicrophoneDisabled = TRUE;
        }
    } else if (history->mMicrophoneDisabled == 1) {
        SetMicrophoneEnabled(gMicrophone, TRUE);
        history->mMicrophoneDisabled = FALSE;
    }
    if (history->mMicrophoneDisabled != 0) {
        history->mLevels[history->mWriteIndex] = 0;
        history->mLevelChanges[history->mWriteIndex] = 0;
    } else {
        u8 previousLevel;
        u32 threshold;
        u8 level;
        s32 change;
        s32 amplitude;
        sample = SampleMicrophone(gMicrophone);
        previousLevel = GetMicrophoneHistoryValue(history, history->mLevels, -1);
        if (previousLevel > 2) {
            threshold = 1;
        } else {
            threshold = 2;
        }
        amplitude = ((s8 *) &sample)[0];
        if (amplitude < 0) {
            amplitude = -amplitude;
        }
        level = amplitude;
        if (level < threshold) {
            level = 0;
        }
        history->mLevels[history->mWriteIndex] = level;
        change = level - previousLevel;
        if (change < 0) {
            change = -change;
        }
        history->mLevelChanges[history->mWriteIndex] = change;
    }
    history->mWriteIndex = history->mWriteIndex + 1;
    if (history->mWriteIndex >= 30) {
        history->mWriteIndex = 0;
    }
    history->mSumsValid = FALSE;
}

// Peak level and level total both pass limits that grow with strength.
BOOL IsMicrophoneLoud(MicrophoneHistory *history, u32 strength) {
    history->mLastQueryVBlank = ((OSSystemWork *) 0x027ffc00)->mVblankCount;
    RefreshMicrophoneStats(history);
    if (strength > 100) {
        strength = 100;
    }
    if ((strength >> 2) + 4 <= history->mPeakLevel && ((strength >> 1) + 1) * 15 <= history->mLevelSum) {
        return TRUE;
    }
    return FALSE;
}

void RefreshMicrophoneStats(MicrophoneHistory *history) {
    if (history->mSumsValid == 0) {
        u32 i;
        history->mPeakLevel = 0;
        history->mLevelSum = 0;
        for (i = 0; i < 30; i++) {
            if (history->mPeakLevel < history->mLevels[i]) {
                history->mPeakLevel = history->mLevels[i];
            }
            history->mLevelSum += history->mLevels[i];
        }
        history->mSumsValid = TRUE;
    }
}

// Ring entry at an offset from the write index.
u8 GetMicrophoneHistoryValue(MicrophoneHistory *history, u8 *values, s32 offset) {
    s32 index = history->mWriteIndex + offset;
    if (index > 30) {
        while (index > 30) {
            index -= 30;
        }
    } else if (index < 0) {
        while (index < -30) {
            index += 30;
        }
        index += 30;
    }
    return values[index];
}

// Index of the party nearest on XZ within range; 1 when there is none.
s32 FindNearestPlayerIndex(Vec3 *position, s32 range) {
    s32 playerCount = gGameData->mPlayerCount;
    s32 nearestIndex = 1;
    s32 i;
    for (i = 0; i < playerCount; i++) {
        Party *party = &gGameData->mParties[i];
        Vec3 *partyPosition = &party->mPosition;
        Vec3 delta;
        Vec3 point;
        s32 distance;
        delta.x = partyPosition->x;
        delta.y = partyPosition->y;
        delta.z = partyPosition->z;
        point.x = position->x;
        point.y = position->y;
        point.z = position->z;
        SubtractFromVec(&delta, &point);
        distance = GetVecLengthXZ(&delta);
        if (range > distance) {
            range = distance;
            nearestIndex = i;
        }
    }
    return nearestIndex;
}

void ScriptControlRandomDir::func_v2(Unk02003260A *ownerAddress) {
    Unk02003260A *character = ownerAddress;
    if (mPickTimer > 0) {
        mPickTimer--;
    } else {
        if (mFirstPick != 0) {
            s32 heading = character->vfunc_138();
            mStartPending = 1;
            mDone = 0;
            mAtTargetFrames = 0;
            mTargetHeading = heading;
            mFirstPick = FALSE;
        } else {
            s32 randomHeading = RandomSigned(&gMapMgr->mRandom, 4) * 0xc91;
            mStartPending = 1;
            mDone = 0;
            mAtTargetFrames = 0;
            mTargetHeading = randomHeading;
        }
        mPickTimer = RandomBelow(&gMapMgr->mRandom, 0x4b0) + 0x258;
    }
    if (mDone == 0) {
        ControlTurn::func_v2(ownerAddress);
    } else {
        mMoveX = 0;
        mMoveY = 0;
    }
}

void ScriptControlLookPlayer::func_v2(Unk02003260A *ownerAddress) {
    Unk02003260A *character = ownerAddress;
    mCallCount = mCallCount + 1;
    if ((mCallCount & 1) != 0) {
        mMoveX = 0;
        mMoveY = 0;
        mUnk_29 = 0;
    } else {
        s32 i = FindNearestPlayerIndex(character->vfunc_130(), 0x8000);
        if (i != 1) {
            SetCharacterHandle(&mTargetHandle, (Unk02003260A *) GetPlayerCharacter(&gGameData->mParties[i]));
            ControlTurnChar::func_v2(ownerAddress);
            mUnk_29 = 1;
        } else {
            mMoveX = 0;
            mMoveY = 0;
            mUnk_29 = 0;
        }
    }
}

void ScriptControlRandomWalk::func_v2(Unk02003260A *ownerAddress) {
    Unk02003260A *character = ownerAddress;
    if (mHomePending != 0) {
        mHomePending = FALSE;
        Vec3 *position = character->vfunc_130();
        mHomeX = position->x;
        mHomeY = position->y;
        mHomeZ = position->z;
        mPickTimer = RandomBelow(&gMapMgr->mRandom, 0x12c) + 0x12c;
        mTargetPosition.x = mHomeX;
        mTargetPosition.y = mHomeY;
        mTargetPosition.z = mHomeZ;
        mDone = 0;
    }
    if (mPickTimer != 0) {
        mPickTimer--;
        func_v5();
    } else {
        s32 range;
        u32 span;
        mPickTimer = RandomBelow(&gMapMgr->mRandom, 0x12c) + 0x12c;
        range = 0x4000;
        if (character->GetCharacterKind() == 2) {
            s32 i = character->GetCharacterId();
            Unk020f18b4B *table = gMissionData->mLoadedData;
            NpcParams *record;
            if (table != NULL) {
                record = &table->mNpcParams[i];
            } else {
                record = NULL;
            }
            range = record->mRandomWalkExtent << 9;
        }
        mTargetPosition.x = mHomeX;
        mTargetPosition.y = mHomeY;
        mTargetPosition.z = mHomeZ;
        span = range * 2 - 1;
        mTargetPosition.x += func_020a56b8_inline(&gMapMgr->mRandom, span) - (range = range - 1u);
        mTargetPosition.z += func_020a56b8_inline(&gMapMgr->mRandom, span) - range;
        mDone = 0;
    }
    ControlWalk::func_v2(ownerAddress);
}

void ScriptControlRandomWalk::func_v8(Unk020067acC *state) {
    state->mHomePending = mHomePending;
    state->mHomeX = mHomeX;
    state->mHomeY = mHomeY;
    state->mHomeZ = mHomeZ;
}

void ScriptControlRandomWalk::func_v9(Unk020067acC *state) {
    mHomePending = state->mHomePending;
    if (mHomePending == 0) {
        mHomeX = state->mHomeX;
        mHomeY = state->mHomeY;
        mHomeZ = state->mHomeZ;
    }
    mPickTimer = 0;
}

s32 ScriptControlRandomWalk::GetScriptControlId() {
    return 0x8003;
}

s32 ScriptControlLookPlayer::GetScriptControlId() {
    return 0x8002;
}

s32 ScriptControlRandomDir::GetScriptControlId() {
    return 0x8001;
}

#pragma thumb off
