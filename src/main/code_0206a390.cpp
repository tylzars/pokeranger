#include "main/code_0206a390.h"
#include "main/code_020697bc.h"
#include "main/code_020698d4.h"
#include "main/code_02069c40.h"
#include "main/code_0206a7d4.h"
#include "main/code_0206e688.h"
#include "main/code_0206e734.h"
#include "main/code_0206e838.h"
#include "main/code_020d93b4.h"

#pragma thumb off

Unk0206a318B *func_0206a390(void *managerPtr, u32 effectId, UnkStruct_020346f0 *owner, Vec3 *pos, Vec3 *direction,
                            Vec3 *offset, u16 duration, u16 targetMask, u16 strength, int endKind) {
    Unk0206a390 *manager = (Unk0206a390 *) managerPtr;
    Unk020f46b4A *request;
    Unk0206a318B *emitter;
    u8 isSequence;
    Vec3 zeroVec;
    Vec3 scaled;
    Vec3 *rawDirection;
    Unk0206a318C childHandle;
    Unk0206a318C childHandle2;
    u16 emitFrames;
    u16 lifeFrames;
    if (effectId == 0) {
        return NULL;
    }
    if (func_0206e838((u16) effectId) != 0) {
        request = NULL;
        isSequence = TRUE;
    } else {
        request = func_020697e4(data_020f46b4, effectId);
        manager->mSpawnRequestCount++;
        if (manager->mFreeCount < manager->mSpawnRequestCount + 2) {
            manager->mSpawnRequestCount--;
            if (request->mUnk_03 != 0) {
                return NULL;
            }
        }
        if (manager->mFreeCount < manager->mSpawnRequestCount + 1) {
            manager->mSpawnRequestCount--;
            if (func_020698d4((Unk020698d4 *) managerPtr, request->mUnk_03) == 0) {
                return NULL;
            }
        }
        isSequence = FALSE;
    }
    emitter = AllocEffectEmitter((Unk0206a318 *) managerPtr);
    if (emitter != NULL) {
        InitEffectEmitter((s32) managerPtr, effectId, (Unk02003260A *) owner, targetMask, strength,
                          (EffectEmitter *) emitter, (Unk0206a7d4B *) request);
        if (isSequence != 0) {
            if (func_02069c40(managerPtr, effectId, (Unk02003260A *) owner, targetMask, (Unk02069c40 *) emitter) != 0) {
                return emitter;
            }
            emitter->mUnk_00 = 0;
            return NULL;
        }
        if (duration == 0xffff) {
            endKind = 6;
            emitFrames = request->mUnk_32;
            lifeFrames = 0xffff;
        } else if (request->mUnk_32 == 1) {
            emitFrames = 1;
            lifeFrames = duration;
        } else {
            emitFrames = duration;
            lifeFrames = 0xffff;
        }
        emitter->mUnk_28 = emitFrames;
        emitter->mUnk_2a = lifeFrames;
        emitter->mUnk_3d_4 = (u8) endKind;
        rawDirection = direction;
        __clear(&zeroVec, 12);
        if (pos == NULL) {
            pos = &zeroVec;
        }
        if (offset == NULL) {
            offset = &zeroVec;
        }
        if (direction == NULL) {
            u8 pattern = request->mUnk_2f;
            if (pattern != EFFECT_EMIT_ALL_AROUND && pattern != EFFECT_EMIT_UPWARD && pattern != EFFECT_EMIT_JITTERED &&
                pattern != EFFECT_EMIT_FALLING) {
                direction = &zeroVec;
            } else {
                scaled.x = MUL_FIXED12_ROUNDED(0x1000, request->mUnk_30);
                scaled.y = 0;
                scaled.z = 0;
                direction = &scaled;
            }
        } else {
            scaled.x = MUL_FIXED12_ROUNDED(direction->x, request->mUnk_30);
            scaled.y = MUL_FIXED12_ROUNDED(direction->y, request->mUnk_30);
            scaled.z = MUL_FIXED12_ROUNDED(direction->z, request->mUnk_30);
            direction = &scaled;
        }
        if (func_0206e848((u32) (u16) effectId) != 0) {
            if (func_020699d0((s32) managerPtr, effectId, (Unk02003260A *) owner, pos, direction, emitFrames,
                              targetMask, (Unk020698d4_Q *) emitter, (Unk020698d4_P *) request) != 0) {
                if (request->mUnk_38_11 != 0) {
                    func_0206f048(&childHandle, func_0206a390(managerPtr, request->mUnk_38_11, owner, pos, rawDirection,
                                                              NULL, 0xffff, 0, 0, 6));
                }
                return emitter;
            }
            emitter->mUnk_00 = 0;
            return NULL;
        }
        emitter->mUnk_04 = *pos;
        emitter->mUnk_10 = *offset;
        emitter->mUnk_1c = *direction;
        emitter->mUnk_2c = request->mUnk_2d;
        emitter->mUnk_3c = request->mUnk_2e;
        emitter->mUnk_3b = 0;
        if (request->mUnk_38_11 != 0) {
            func_0206f048(&childHandle2, func_0206a390(managerPtr, request->mUnk_38_11, owner, pos, rawDirection, NULL,
                                                       0xffff, 0, 0, 6));
        }
        emitter->mUnk_48 = 0;
        if (request->mUnk_3c != 0xffff) {
            if (func_0206e688(pos) != 0) {
                func_0206e734((Unk020698d4_Q *) emitter, (Unk020698d4_P *) request);
            }
        }
        emitter->mUnk_3f = request->mUnk_03;
        return emitter;
    }
    return NULL;
}
