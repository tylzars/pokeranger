#pragma once

#include "main/code_020697bc.h"
#include "main/code_02067cf4.h"
#include "main/code_02007818.h"
#include "main/code_020b11c4.h"
#include "main/code_020655e0.h"
#include "main/code_0206e29c.h"
#include "main/code_0206e77c.h"

typedef struct Unk020698d4_R : public PolygonEffectRef {
    /* 08 */ Vec3 mUnk_08;
} Unk020698d4_R;

BOOL StopLowPriorityEffect(Unk020519ccH *manager, u32 priority);
void StopOwnerEffectsByIds(Unk020519ccH *manager, s32 id0, s32 id1, s32 id2, s32 id3, s32 id4, s32 owner);
BOOL CreateJaggedBeamEffect(Unk020519ccH *manager, s32 effectId, Unk02003260A *owner, Vec3 *position, Vec3 *direction,
                            s32 lifetime, u16 hitTargets, EffectEmitter *emitter, EffectReqCsvRow *request);
s16 GetBeamWidthByKind(s32 kind);
