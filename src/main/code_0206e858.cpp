#include "main/code_0206e858.h"
#include "main/code_0206a318.h"
#include "main/code_0206efd8.h"
#include "main/code_0206b94c.h"
#include "main/code_0206efac.h"
#include "main/code_0206b90c.h"
#include "main/code_0206eefc.h"
#include "main/code_0206e838.h"
#include "main/code_0206ee78.h"
#include "main/code_0206e808.h"
#include "main/code_0206ed30.h"
#include "main/code_0206eca8.h"
#include "main/code_0206b564.h"
#include "main/code_0206ec50.h"
#include "main/code_0206e34c.h"
#include "main/code_0206ec18.h"
#include "main/code_0206b8cc.h"
#include "main/code_0206eb40.h"
#include "main/code_0206b798.h"
#include "main/code_0206eb08.h"
#include "main/code_0206b748.h"
#include "main/code_0206e888.h"
#include "main/code_0206b158.h"
#include "main/code_0206b530.h"
#include "main/code_0206b59c.h"
#include "main/code_0206b4ac.h"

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
