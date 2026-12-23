#include "Effect/jagged_beam_create_and_stops.h"
#include "Effect/polygon_effect_mgr.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Effect/emitter_sound.h"
#include "Character/character_handle_set.h"
#include "Effect/effect_control_dtor.h"

#pragma thumb off

s16 GetBeamWidthByKind(s32 kind) {
    switch (kind) {
        case 4:
            return 0x800;
        case 5:
            return 0xc00;
        case 6:
            return 0x1000;
        case 7:
            return 0x1800;
        case 8:
            return 0x2000;
        default:
            return 0x1000;
    }
}

// Creates the jagged beam of an effect id and ties the emitter to it; FALSE when that fails.
BOOL CreateJaggedBeamEffect(EffectMgr *manager, s32 effectId, Character *owner, Vec3 *position, Vec3 *direction,
                            s32 lifetime, u16 hitTargets, EffectEmitter *emitter, EffectReqCsvRow *request) {
    EffectCsvRow *row = GetEffectCsvRow(gEffectCsvTables, effectId);
    s32 textureKind;
    s16 widthScale;
    PolygonEffectRef ref;
    s32 extent;

    StartDivide(row->mHitExtentPercent << 12, 100);
    // Some ids have their own texture and width; the rest take the width their row names.
    switch (effectId) {
        case 1:
            widthScale = 0x1000;
            textureKind = 2;
            break;
        case 2:
            widthScale = 0x800;
            textureKind = 3;
            break;
        case 3:
            widthScale = 0x1000;
            textureKind = 3;
            break;
        case 4:
            widthScale = 0x1000;
            textureKind = 0;
            break;
        case 5:
            widthScale = 0x2000;
            textureKind = 2;
            break;
        case 6:
            widthScale = 0x1000;
            textureKind = 4;
            break;
        case 7:
            widthScale = 0x1000;
            textureKind = 1;
            break;
        case 8:
            widthScale = 0x2000;
            textureKind = 1;
            break;
        case 12:
            widthScale = 0x1000;
            textureKind = 5;
            break;
        case 14:
            widthScale = 0x1000;
            textureKind = 7;
            break;
        default:
            widthScale = GetBeamWidthByKind(row->mBeamWidthKind);
            textureKind = 4;
            break;
    }
    extent = GetDivideQuotient();
    Vec3 beamPosition = *position;
    SpawnJaggedBeamEffect(&ref, gPolygonEffectMgr, &beamPosition, direction, textureKind, widthScale, owner,
                          request->mHitTypeBits, hitTargets, row->mDepthLayer, extent, lifetime, emitter->mStrength);
    s32 polygonEffectId = ref.mId;
    if (polygonEffectId != 0) {
        emitter->mPos.x = beamPosition.x;
        emitter->mPos.y = beamPosition.y;
        emitter->mPos.z = beamPosition.z;
        emitter->mPolygonEffectId = polygonEffectId;
        emitter->mManager = manager;
        SetCharacterHandle(&emitter->mOwner, owner);
        emitter->mStrength = request->mStrength;
        emitter->mEndSoundId = request->mEndSoundId;
        emitter->mPlayingSoundId = 0;
        if (request->mStartSoundId != 0xffff) {
            PlayEmitterSound(emitter, request);
        }
        return TRUE;
    }
    return FALSE;
}

void StopOwnerEffectsByIds(EffectMgr *manager, s32 id0, s32 id1, s32 id2, s32 id3, s32 id4, Character *owner) {
    EffectControl *node = manager->mActiveList;

    while (node != NULL) {
        if (node->mState == EFFECT_STATE_ACTIVE) {
            Character *nodeOwner = node->mOwner.GetCharacter();
            if (nodeOwner == owner) {
                s32 nodeId = node->mEffectId;
                if (nodeId == id0 || nodeId == id1 || nodeId == id2 || nodeId == id3 || nodeId == id4) {
                    StopActiveEffect(node);
                }
            }
        }
        node = node->mNextEffect;
    }
}

BOOL StopLowPriorityEffect(EffectMgr *manager, u32 priority) {
    EffectControl *node = manager->mActiveList;

    while (node != NULL) {
        if (node->mState == EFFECT_STATE_ACTIVE && node->mPriority >= priority) {
            StopActiveEffect(node);
            return TRUE;
        }
        node = node->mNextEffect;
    }
    return FALSE;
}
