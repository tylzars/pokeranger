#pragma once

#include "types.h"
#include "main/code_0206a944.h"
#include "main/code_0206a318.h"

void EmitEffects(Unk0206a944 *manager, Unk0206a318B *emitter);
void EmitFallingEffects(Unk0206a944 *manager, Unk0206a318B *emitter);
void EmitEffectsJittered(Unk0206a944 *manager, Unk0206a318B *emitter);
void EmitEffectsUpward(Unk0206a944 *manager, Unk0206a318B *emitter);
void EmitEffectsAllAround(Unk0206a944 *manager, Unk0206a318B *emitter);
void EmitEffectRing(Unk0206a944 *manager, Unk0206a318B *emitter);
void EmitEffectFan(Unk0206a944 *manager, Unk0206a318B *emitter, s32 angle);
void AdvanceEffectEmitters(void *a);
