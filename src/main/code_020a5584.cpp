#include "main/code_020a410c.h"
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
#include "main/code_020a2fb4.h"
#include "main/code_02002708.h"
#include "main/code_020029a8.h"
#include "main/code_0201a104.h"
#include "main/code_0209abc0.h"
#include "main/code_0209b2f0.h"
#include "main/code_020d93b4.h"

#pragma thumb on

Unk020f4fb0 *gMicrophoneHistory;
StreamSound *gStreamSound;

static inline s32 func_020a56b8_inline(RandomState *r, u32 n) {
    u32 a;
    r->mValue *= RANDOM_MULTIPLIER;
    a = r->mValue;
    r->mValue *= RANDOM_MULTIPLIER;
    return (u64) ((s64) ((a & 0xffff0000) | (r->mValue >> 16)) * n) >> 32;
}

inline Control::~Control() {
    mUnk_04 = 0;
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
            handle.HSN::FgmHandle::func_v2(taggedId & 0xffff0fff);
            break;
        case 0x1000:
            data_020f18c8->vfunc_84(taggedId & 0xffff0fff, 0);
            break;
        case 0x2000:
            PlayWazaSound(gWazaSound, taggedId & 0xffff0fff);
            break;
    }
}

Unk020f4fb0 *InitMicrophoneHistory(Unk020f4fb0 *history) {
    s32 i;
    history->mUnk_40 = 0;
    history->mUnk_44 = 0;
    history->mUnk_48 = 0;
    history->mUnk_4c = FALSE;
    history->mUnk_4d = FALSE;
    gMicrophoneHistory = history;
    history->mUnk_3c = ((OSSystemWork *) 0x027ffc00)->mVblankCount;
    for (i = 0; i < 30; i++) {
        history->mUnk_00[i] = 0;
        history->mUnk_1e[i] = 0;
    }
    SetMicrophoneEnabled(gMicrophone, TRUE);
    return history;
}

Unk020f4fb0 *ReleaseMicrophoneHistory(Unk020f4fb0 *history) {
    SetMicrophoneEnabled(gMicrophone, FALSE);
    gMicrophoneHistory = NULL;
    return history;
}

// Sample the microphone into the level and change rings.
void UpdateMicrophoneHistory(Unk020f4fb0 *history) {
    u32 sample;
    if (((OSSystemWork *) 0x027ffc00)->mVblankCount - history->mUnk_3c > 600) {
        if (history->mUnk_4d == 0) {
            SetMicrophoneEnabled(gMicrophone, FALSE);
            history->mUnk_4d = TRUE;
        }
    } else if (history->mUnk_4d == 1) {
        SetMicrophoneEnabled(gMicrophone, TRUE);
        history->mUnk_4d = FALSE;
    }
    if (history->mUnk_4d != 0) {
        history->mUnk_00[history->mUnk_40] = 0;
        history->mUnk_1e[history->mUnk_40] = 0;
    } else {
        u8 previousLevel;
        u32 threshold;
        u8 level;
        s32 change;
        s32 amplitude;
        sample = SampleMicrophone(gMicrophone);
        previousLevel = GetMicrophoneHistoryValue(history, history->mUnk_00, -1);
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
        history->mUnk_00[history->mUnk_40] = level;
        change = level - previousLevel;
        if (change < 0) {
            change = -change;
        }
        history->mUnk_1e[history->mUnk_40] = change;
    }
    history->mUnk_40 = history->mUnk_40 + 1;
    if (history->mUnk_40 >= 30) {
        history->mUnk_40 = 0;
    }
    history->mUnk_4c = FALSE;
}

// Peak level and level total both pass limits that grow with strength.
BOOL IsMicrophoneLoud(Unk020f4fb0 *history, u32 strength) {
    history->mUnk_3c = ((OSSystemWork *) 0x027ffc00)->mVblankCount;
    RefreshMicrophoneStats(history);
    if (strength > 100) {
        strength = 100;
    }
    if ((strength >> 2) + 4 <= history->mUnk_48 && ((strength >> 1) + 1) * 15 <= history->mUnk_44) {
        return TRUE;
    }
    return FALSE;
}

void RefreshMicrophoneStats(Unk020f4fb0 *history) {
    if (history->mUnk_4c == 0) {
        u32 i;
        history->mUnk_48 = 0;
        history->mUnk_44 = 0;
        for (i = 0; i < 30; i++) {
            if (history->mUnk_48 < history->mUnk_00[i]) {
                history->mUnk_48 = history->mUnk_00[i];
            }
            history->mUnk_44 += history->mUnk_00[i];
        }
        history->mUnk_4c = TRUE;
    }
}

// Ring entry at an offset from the write index.
u8 GetMicrophoneHistoryValue(Unk020f4fb0 *history, u8 *values, s32 offset) {
    s32 index = history->mUnk_40 + offset;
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
        PartyPositionView *party = (PartyPositionView *) ((u8 *) gGameData + 0x60dc + i * 0x1340);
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
            mUnk_1c = 1;
            mUnk_1d = 0;
            mUnk_1e = 0;
            mUnk_10 = heading;
            mFirstPick = FALSE;
        } else {
            s32 randomHeading = RandomSigned(&data_020f44bc->mUnk_04, 4) * 0xc91;
            mUnk_1c = 1;
            mUnk_1d = 0;
            mUnk_1e = 0;
            mUnk_10 = randomHeading;
        }
        mPickTimer = RandomBelow(&data_020f44bc->mUnk_04, 0x4b0) + 0x258;
    }
    if (mUnk_1d == 0) {
        ControlTurn::func_v2(ownerAddress);
    } else {
        mUnk_08 = 0;
        mUnk_0c = 0;
    }
}

void ScriptControlLookPlayer::func_v2(Unk02003260A *ownerAddress) {
    Unk02003260A *character = ownerAddress;
    mCallCount = mCallCount + 1;
    if ((mCallCount & 1) != 0) {
        mUnk_08 = 0;
        mUnk_0c = 0;
        mUnk_29 = 0;
    } else {
        s32 i = FindNearestPlayerIndex(character->vfunc_130(), 0x8000);
        if (i != 1) {
            SetCharacterHandle(&mUnk_20,
                               (Unk02003260A *) GetPlayerCharacter((Party *) ((u8 *) gGameData + 0x60dc + i * 0x1340)));
            ControlTurnChar::func_v2(ownerAddress);
            mUnk_29 = 1;
        } else {
            mUnk_08 = 0;
            mUnk_0c = 0;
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
        mPickTimer = RandomBelow(&data_020f44bc->mUnk_04, 0x12c) + 0x12c;
        mUnk_18.x = mHomeX;
        mUnk_18.y = mHomeY;
        mUnk_18.z = mHomeZ;
        mUnk_50 = 0;
    }
    if (mPickTimer != 0) {
        mPickTimer--;
        func_v5();
    } else {
        s32 range;
        u32 span;
        mPickTimer = RandomBelow(&data_020f44bc->mUnk_04, 0x12c) + 0x12c;
        range = 0x4000;
        if (character->vfunc_08() == 2) {
            s32 i = character->vfunc_10();
            Unk020f18b4B *table = gMissionData->mLoadedData;
            Unk02003260M *record;
            if (table != NULL) {
                record = &table->mUnk_20[i];
            } else {
                record = NULL;
            }
            range = record->mUnk_0c << 9;
        }
        mUnk_18.x = mHomeX;
        mUnk_18.y = mHomeY;
        mUnk_18.z = mHomeZ;
        span = range * 2 - 1;
        mUnk_18.x += func_020a56b8_inline(&data_020f44bc->mUnk_04, span) - (range = range - 1u);
        mUnk_18.z += func_020a56b8_inline(&data_020f44bc->mUnk_04, span) - range;
        mUnk_50 = 0;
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

s32 ScriptControlRandomWalk::func_v7() {
    return 0x8003;
}

s32 ScriptControlLookPlayer::func_v7() {
    return 0x8002;
}

s32 ScriptControlRandomDir::func_v7() {
    return 0x8001;
}

#pragma thumb off
