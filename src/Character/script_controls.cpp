#include "Capture/flash_palette_numbers.h"
#include "Character/script_controls.h"
#include "Mission/mission_data.h"
#include "Player/player.h"

#pragma thumb on

// Index of the party nearest on XZ within range; 1 when there is none.
s32 FindNearestPlayerIndex(Vec3 *position, s32 range) {
    s32 playerCount = gGameData->mPlayerCount;
    s32 nearestIndex = 1;
    s32 i;
    for (i = 0; i < playerCount; i++) {
        Party *party = &gGameData->mParties[i];
        Vec3 *partyPosition = &party->mPosition;
        Vec3 delta;
        s32 distance;
        delta.x = partyPosition->x;
        delta.y = partyPosition->y;
        delta.z = partyPosition->z;
        SubtractVec(&delta, position);
        distance = GetVecLengthXZ(&delta);
        if (range > distance) {
            range = distance;
            nearestIndex = i;
        }
    }
    return nearestIndex;
}

// The first pick keeps the current heading; later ones come after a random wait, in eighth turns.
void ScriptControlRandomDir::UpdateControl(Character *ownerAddress) {
    Character *character = ownerAddress;
    if (mPickTimer > 0) {
        mPickTimer--;
    } else {
        if (mFirstPick != 0) {
            s32 heading = character->GetHeading();
            mStartPending = 1;
            mDone = 0;
            mAtTargetFrames = 0;
            mTargetHeading = heading;
            mFirstPick = FALSE;
        } else {
            s32 randomHeading = RandomSigned(&gMapMgr->mRandom, 4) * RADIANS_EIGHTH_TURN;
            mStartPending = 1;
            mDone = 0;
            mAtTargetFrames = 0;
            mTargetHeading = randomHeading;
        }
        mPickTimer = RandomBelow(&gMapMgr->mRandom, 0x4b0) + 0x258;
    }
    if (mDone == 0) {
        ControlTurn::UpdateControl(ownerAddress);
    } else {
        mMoveX = 0;
        mMoveY = 0;
    }
}

// Only every second call looks, and never at player 1: its index also means that none is near.
void ScriptControlLookPlayer::UpdateControl(Character *ownerAddress) {
    Character *character = ownerAddress;
    mCallCount = mCallCount + 1;
    if ((mCallCount & 1) != 0) {
        mMoveX = 0;
        mMoveY = 0;
        mLookingAtPlayer = 0;
    } else {
        s32 i = FindNearestPlayerIndex(character->GetPosition(), 0x8000);
        if (i != 1) {
            SetCharacterHandle(&mTargetHandle, GetPlayerCharacter(&gGameData->mParties[i]));
            ControlTurnChar::UpdateControl(ownerAddress);
            mLookingAtPlayer = 1;
        } else {
            mMoveX = 0;
            mMoveY = 0;
            mLookingAtPlayer = 0;
        }
    }
}

// Wanders about the spot it started from, picking a new point there every few seconds.
void ScriptControlRandomWalk::UpdateControl(Character *ownerAddress) {
    Character *character = ownerAddress;
    if (mHomePending != 0) {
        mHomePending = FALSE;
        Vec3 *position = character->GetPosition();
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
        IsDone();
    } else {
        s32 range;
        u32 span;
        mPickTimer = RandomBelow(&gMapMgr->mRandom, 0x12c) + 0x12c;
        // Characters listed by the mission have their own walking range.
        range = 0x4000;
        if (character->GetCharacterKind() == CHARACTER_KIND_NPC) {
            s32 i = character->GetCharacterId();
            MissionDataView *table = gMissionData->mLoadedData;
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
        mTargetPosition.x += NextRandomBelow(&gMapMgr->mRandom, span) - (range = range - 1u);
        mTargetPosition.z += NextRandomBelow(&gMapMgr->mRandom, span) - range;
        mDone = 0;
    }
    ControlWalk::UpdateControl(ownerAddress);
}

void ScriptControlRandomWalk::SaveState(ScriptControlState *state) {
    state->mHomePending = mHomePending;
    state->mHomeX = mHomeX;
    state->mHomeY = mHomeY;
    state->mHomeZ = mHomeZ;
}

void ScriptControlRandomWalk::RestoreState(ScriptControlState *state) {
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
