#pragma once

#include "main/code_020697bc.h"
#include "main/code_02067cf4.h"
#include "main/code_02007818.h"
#include "main/code_020b11c4.h"
#include "main/code_020655e0.h"
#include "main/code_0206e29c.h"
#include "main/code_0206e77c.h"

class Character;

typedef struct Unk020698d4_R : public PolygonEffectRef {
    /* 08 */ Vec3 mUnk_08;
} Unk020698d4_R;

BOOL StopLowPriorityEffect(EffectMgr *manager, u32 priority);
void StopOwnerEffectsByIds(EffectMgr *manager, s32 id0, s32 id1, s32 id2, s32 id3, s32 id4, Character *owner);
BOOL CreateJaggedBeamEffect(EffectMgr *manager, s32 effectId, Character *owner, Vec3 *position, Vec3 *direction,
                            s32 lifetime, u16 hitTargets, EffectEmitter *emitter, EffectReqCsvRow *request);
s16 GetBeamWidthByKind(s32 kind);
