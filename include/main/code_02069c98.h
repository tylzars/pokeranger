#pragma once

#include "types.h"
#include "main/code_0206a944.h"
#include "main/code_0206a318.h"

void EmitEffects(Unk0206a944 *manager, EffectEmitter *emitter);
void EmitFallingEffects(Unk0206a944 *manager, EffectEmitter *emitter);
void EmitEffectsJittered(Unk0206a944 *manager, EffectEmitter *emitter);
void EmitEffectsUpward(Unk0206a944 *manager, EffectEmitter *emitter);
void EmitEffectsAllAround(Unk0206a944 *manager, EffectEmitter *emitter);
void EmitEffectRing(Unk0206a944 *manager, EffectEmitter *emitter);
void EmitEffectFan(Unk0206a944 *manager, EffectEmitter *emitter, s32 angle);
void AdvanceEffectEmitters(void *mgrPtr);
