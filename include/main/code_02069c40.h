#pragma once

#include "types.h"
#include "main/code_0206e77c.h"
#include "main/code_02003260.h"
#include "main/code_0206f4cc.h"

extern EffectSequencePool *gEffectSequencePool;

BOOL StartEffectSequenceById(EffectMgr *manager, u32 effectId, Character *owner, u8 hitTargets, EffectEmitter *emitter);
