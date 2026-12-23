#include "main/code_020698d4.h"
#include "main/code_02067a20.h"
#include "main/code_02066e28.h"
#include "main/code_0206e734.h"
#include "main/code_02007818.h"
#include "main/code_0206e34c.h"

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

BOOL CreateJaggedBeamEffect(Unk020519ccH *manager, s32 effectId, Unk02003260A *owner, Vec3 *position, Vec3 *direction,
                            s32 lifetime, u16 hitTargets, EffectEmitter *emitter, EffectReqCsvRow *request) {
    EffectCsvRow *row = GetEffectCsvRow(gEffectCsvTables, effectId);
    s32 textureKind;
    s16 widthScale;
    PolygonEffectRef ref;
    s32 extent;

    StartDivide(row->mHitExtentPercent << 12, 100);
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

void StopOwnerEffectsByIds(Unk020519ccH *manager, s32 id0, s32 id1, s32 id2, s32 id3, s32 id4, s32 owner) {
    EffectControl *node = manager->mActiveList;

    while (node != NULL) {
        if (node->mUnk_339_0 == EFFECT_STATE_ACTIVE) {
            s32 nodeOwner = IsCharacterHandleValid(&node->mUnk_34c) ? node->mUnk_34c : 0;
            if (nodeOwner == owner) {
                s32 nodeId = node->mUnk_2b6;
                if (nodeId == id0 || nodeId == id1 || nodeId == id2 || nodeId == id3 || nodeId == id4) {
                    StopActiveEffect(node);
                }
            }
        }
        node = node->mUnk_360;
    }
}

BOOL StopLowPriorityEffect(Unk020519ccH *manager, u32 priority) {
    EffectControl *node = manager->mActiveList;

    while (node != NULL) {
        if (node->mUnk_339_0 == EFFECT_STATE_ACTIVE && node->mPriority >= priority) {
            StopActiveEffect(node);
            return TRUE;
        }
        node = node->mUnk_360;
    }
    return FALSE;
}
