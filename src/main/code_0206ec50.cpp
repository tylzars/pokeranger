#include "main/code_0206ec50.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void AimEffectAtPoint(Unk0206a318C *handle, Vec3 *point) {
    Unk0206a318B *emitter;
    BOOL isSame;
    BOOL isUsed;
    isSame = FALSE;
    isUsed = FALSE;
    emitter = handle->mUnk_00;
    if (emitter && emitter->mUnk_00 != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        if (emitter->mUnk_4c == handle->mUnk_04) {
            isSame = TRUE;
        }
    }
    if (!isSame) {
        emitter = NULL;
    }
    AimEmitterAtPoint(emitter, point);
}
