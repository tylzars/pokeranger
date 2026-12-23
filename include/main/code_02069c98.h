#pragma once

#include "types.h"
#include "main/code_0206a944.h"
#include "main/code_0206a318.h"

void EmitEffects(EffectMgr *manager, EffectEmitter *emitter);
void EmitFallingEffects(EffectMgr *manager, EffectEmitter *emitter);
void EmitEffectsJittered(EffectMgr *manager, EffectEmitter *emitter);
void EmitEffectsUpward(EffectMgr *manager, EffectEmitter *emitter);
void EmitEffectsAllAround(EffectMgr *manager, EffectEmitter *emitter);
void EmitEffectRing(EffectMgr *manager, EffectEmitter *emitter);
void EmitEffectFan(EffectMgr *manager, EffectEmitter *emitter, s32 angle);
void AdvanceEffectEmitters(EffectMgr *mgr);
