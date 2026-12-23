#include "Effect/effect_handle.h"
#include "Effect/emitter_alloc.h"
#include "Effect/effect_alive_test.h"
#include "Effect/effect_alive_by_serial.h"
#include "Effect/effect_finishing_test.h"
#include "Effect/effect_finishing_by_serial.h"
#include "Effect/emitter_position_set.h"
#include "Effect/effect_id_kind_tests.h"
#include "Effect/emitter_offset_set.h"
#include "Effect/effect_id_kind.h"
#include "Effect/emitter_scale_and_alpha.h"
#include "Effect/effect_timer_test.h"
#include "Effect/effect_life_by_serial.h"
#include "Effect/effect_aim.h"
#include "Effect/effect_control_dtor.h"
#include "Effect/effect_position_set.h"
#include "Effect/effect_position_set_by_serial.h"
#include "Effect/effect_position_read.h"
#include "Effect/effect_position_read_by_serial.h"
#include "Effect/effect_uniform_scale.h"
#include "Effect/effect_uniform_scale_by_serial.h"
#include "Effect/effect_scale_alpha_and_flags.h"
#include "Effect/effect_mgr_by_serial_and_owner.h"
#include "Effect/effect_finish_by_serial.h"
#include "Effect/effect_scale_alpha_by_serial.h"
#include "Effect/effect_stop_by_serial.h"

#pragma thumb off

void SetEffectHandle(EffectHandle *handle, EffectEmitter *emitter) {
    handle->mEmitter = emitter;
    if (emitter != NULL) {
        handle->mSerial = emitter->mSerial;
    } else {
        handle->mSerial = 0;
    }
}

BOOL IsEffectAlive(EffectHandle *handle) {
    BOOL isSame = FALSE;
    BOOL isUsed = FALSE;
    EffectEmitter *emitter = handle->mEmitter;
    if (emitter && emitter->mEffectId != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        if (emitter->mSerial == handle->mSerial) {
            isSame = TRUE;
        }
    }
    if (!isSame) {
        if (emitter == NULL) {
            return FALSE;
        }
        return IsEffectAliveBySerial(emitter->mManager, handle);
    }
    return TRUE;
}

BOOL IsEffectFinishing(EffectHandle *handle) {
    if (handle->mEmitter == NULL) {
        return FALSE;
    }
    return IsEffectFinishingBySerial(handle->mEmitter->mManager, handle);
}

void SetEmitterPos(EffectHandle *handle, Vec3 *position) {
    EffectEmitter *emitter;
    BOOL isSame;
    BOOL isUsed;
    isSame = FALSE;
    isUsed = FALSE;
    emitter = handle->mEmitter;
    if (emitter && emitter->mEffectId != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        if (emitter->mSerial == handle->mSerial) {
            isSame = TRUE;
        }
    }
    if (!isSame) {
        emitter = NULL;
    }
    if (emitter) {
        if (IsPolygonEffectId(emitter->mEffectId)) {
            emitter->mPos.x = position->x;
            emitter->mPos.y = position->y;
            emitter->mPos.z = position->z;
        } else if (!IsSequenceEffectId(emitter->mEffectId)) {
            emitter->mPos.x = position->x;
            emitter->mPos.y = position->y;
            emitter->mPos.z = position->z;
        }
    }
}

void SetEmitterOffset(EffectHandle *handle, const Vec3 *offset) {
    BOOL isSame;
    BOOL isUsed;
    EffectEmitter *emitter;
    isSame = FALSE;
    isUsed = FALSE;
    emitter = handle->mEmitter;
    if (emitter && emitter->mEffectId != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        if (emitter->mSerial == handle->mSerial) {
            isSame = TRUE;
        }
    }
    if (!isSame) {
        emitter = NULL;
    }
    if (emitter) {
        if (IsBillboardEffectId(emitter->mEffectId)) {
            emitter->mOffset.x = offset->x;
            emitter->mOffset.y = offset->y;
            emitter->mOffset.z = offset->z;
        }
    }
}

void SetEmitterUniformScale(EffectHandle *handle, s32 scale) {
    s32 serial;
    EffectEmitter *emitter;
    BOOL isSame = FALSE;
    BOOL isUsed = FALSE;
    emitter = handle->mEmitter;
    if (emitter != NULL && emitter->mEffectId != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        serial = handle->mSerial;
        if (emitter->mSerial == serial) {
            isSame = TRUE;
        }
    }
    if (!isSame) {
        emitter = NULL;
    }
    if (emitter != NULL) {
        emitter->mScaleX = scale;
        emitter->mScaleY = scale;
        emitter->mScaleZ = scale;
    }
}

void SetEmitterScale(EffectHandle *handle, Vec3 *scale) {
    EffectEmitter *emitter;
    BOOL isSame;
    BOOL isUsed;
    isSame = FALSE;
    isUsed = FALSE;
    emitter = handle->mEmitter;
    if (emitter && emitter->mEffectId != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        if (emitter->mSerial == handle->mSerial) {
            isSame = TRUE;
        }
    }
    if (!isSame) {
        emitter = NULL;
    }
    if (emitter) {
        emitter->mScaleX = scale->x;
        emitter->mScaleY = scale->y;
        emitter->mScaleZ = scale->z;
    }
}

void SetEmitterAlphaMax(EffectHandle *handle, s32 alpha) {
    EffectEmitter *emitter;
    BOOL isSame;
    BOOL isUsed;
    isSame = FALSE;
    isUsed = FALSE;
    emitter = handle->mEmitter;
    if (emitter && emitter->mEffectId != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        if (emitter->mSerial == handle->mSerial) {
            isSame = TRUE;
        }
    }
    if (!isSame) {
        emitter = NULL;
    }
    if (emitter) {
        emitter->mAlphaMax = alpha;
    }
}

BOOL IsEffectTimerZero(EffectHandle *handle) {
    BOOL isUsed;
    BOOL isSame;
    EffectEmitter *emitter;
    isSame = FALSE;
    isUsed = FALSE;
    emitter = handle->mEmitter;
    if (emitter && emitter->mEffectId != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        if (emitter->mSerial == handle->mSerial) {
            isSame = TRUE;
        }
    }
    if (isSame) {
        if (emitter->mDurationTimer == 0) {
            return TRUE;
        }
    } else if (emitter) {
        if (GetEffectLifeBySerial(emitter->mManager, handle) == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

void AimEffectAtPoint(EffectHandle *handle, Vec3 *point) {
    EffectEmitter *emitter;
    BOOL isSame;
    BOOL isUsed;
    isSame = FALSE;
    isUsed = FALSE;
    emitter = handle->mEmitter;
    if (emitter && emitter->mEffectId != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        if (emitter->mSerial == handle->mSerial) {
            isSame = TRUE;
        }
    }
    if (!isSame) {
        emitter = NULL;
    }
    AimEmitterAtPoint(emitter, point);
}

void SetEffectPos(EffectHandle *handle, Vec3 *position) {
    SetEmitterPos(handle, position);
    if (handle->mEmitter != NULL) {
        SetEffectPosBySerial(handle->mEmitter->mManager, handle, position);
    }
}

Vec3 *GetEffectPos(EffectHandle *handle) {
    if (handle->mEmitter != NULL) {
        if (handle->mEmitter != NULL && handle->mEmitter->mEffectId != 0 &&
            handle->mEmitter->mSerial == handle->mSerial) {
            if (IsSequenceEffectId(handle->mEmitter->mEffectId) == FALSE) {
                return &handle->mEmitter->mPos;
            }
        }
        return GetEffectPosBySerial(handle->mEmitter->mManager, handle);
    }
    return NULL;
}

// Moves the emitter, and puts the effects of move kind 9 at their offset from the point.
void PlaceFollowEffect(EffectHandle *handle, Vec3 *position) {
    SetEmitterPos(handle, position);
    if (handle->mEmitter != NULL) {
        PlaceFollowEffectBySerial(handle->mEmitter->mManager, handle, position);
    }
}

void SetEffectOffset(EffectHandle *handle, const Vec3 &offset) {
    SetEmitterOffset(handle, &offset);
    if (handle->mEmitter != NULL) {
        SetEffectOffsetBySerial(handle->mEmitter->mManager, handle, &offset);
    }
}

void SetEffectUniformScale(EffectHandle *handle, s32 scale) {
    SetEmitterUniformScale(handle, scale);
    if (handle->mEmitter != NULL) {
        SetEffectUniformScaleBySerial(handle->mEmitter->mManager, handle, scale);
    }
}

// A handle outlives its emitter slot: the effects it made are still found by serial.
void SetEffectScale(EffectHandle *handle, Vec3 *scale) {
    SetEmitterScale(handle, scale);
    if (handle->mEmitter != NULL) {
        SetEffectScaleBySerial(handle->mEmitter->mManager, handle, scale);
    }
}

s32 GetEffectScaleX(EffectHandle *handle) {
    BOOL isSame;
    BOOL isUsed;
    EffectEmitter *emitter;
    EffectEmitter *liveEmitter;
    isSame = FALSE;
    isUsed = FALSE;
    emitter = handle->mEmitter;
    if (emitter && emitter->mEffectId != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        if (emitter->mSerial == handle->mSerial) {
            isSame = TRUE;
        }
    }
    if (isSame) {
        liveEmitter = emitter;
    } else {
        liveEmitter = NULL;
    }
    if (liveEmitter) {
        return liveEmitter->mScaleX;
    }
    if (emitter == NULL) {
        return 0x1000;
    }
    return GetEffectScaleXBySerial(emitter->mManager, handle);
}

s32 GetEffectScaleY(EffectHandle *handle) {
    BOOL isSame;
    BOOL isUsed;
    EffectEmitter *emitter;
    EffectEmitter *liveEmitter;
    isSame = FALSE;
    isUsed = FALSE;
    emitter = handle->mEmitter;
    if (emitter && emitter->mEffectId != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        if (emitter->mSerial == handle->mSerial) {
            isSame = TRUE;
        }
    }
    if (isSame) {
        liveEmitter = emitter;
    } else {
        liveEmitter = NULL;
    }
    if (liveEmitter) {
        return liveEmitter->mScaleY;
    }
    if (emitter == NULL) {
        return 0x1000;
    }
    return GetEffectScaleYBySerial(emitter->mManager, handle);
}

s32 GetEffectScaleZ(EffectHandle *handle) {
    BOOL isSame;
    BOOL isUsed;
    EffectEmitter *emitter;
    EffectEmitter *liveEmitter;
    isSame = FALSE;
    isUsed = FALSE;
    emitter = handle->mEmitter;
    if (emitter && emitter->mEffectId != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        if (emitter->mSerial == handle->mSerial) {
            isSame = TRUE;
        }
    }
    if (isSame) {
        liveEmitter = emitter;
    } else {
        liveEmitter = NULL;
    }
    if (liveEmitter) {
        return liveEmitter->mScaleZ;
    }
    if (emitter == NULL) {
        return 0x1000;
    }
    return GetEffectScaleZBySerial(emitter->mManager, handle);
}

void SetEffectAlphaMax(EffectHandle *handle, s32 alpha) {
    SetEmitterAlphaMax(handle, alpha);
    if (handle->mEmitter != NULL && handle->mEmitter->mManager != NULL) {
        SetEffectAlphaMaxBySerial(handle->mEmitter->mManager, handle, alpha);
    }
}

void SetEffectHidden(EffectHandle *handle, BOOL hidden) {
    if (handle->mEmitter != NULL && handle->mEmitter->mManager != NULL) {
        SetEffectHiddenBySerial(handle->mEmitter->mManager, handle, hidden);
    }
}

void SetEffectViewCull(EffectHandle *handle, BOOL canCull) {
    if (handle->mEmitter != NULL && handle->mEmitter->mManager != NULL) {
        SetEffectViewCullBySerial(handle->mEmitter->mManager, handle, canCull);
    }
}

void RequestEffectFinish(EffectHandle *handle) {
    if (handle->mEmitter != NULL && handle->mEmitter->mManager != NULL) {
        RequestEffectFinishBySerial(handle->mEmitter->mManager, handle);
    }
}

void StopEffect(EffectHandle *handle) {
    EffectEmitter *emitter = handle->mEmitter;
    if (emitter != NULL) {
        if (emitter->mManager != NULL) {
            StopEffectBySerial(emitter->mManager, handle);
        }
    }
}

#pragma thumb on
