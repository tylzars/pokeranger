#pragma once

#include "types.h"
#include "main/code_0206a318.h"
#include "main/code_0206a944.h"
#include "main/code_020698d4.h"
#include "main/code_02065328.h"
#include "main/code_0206df10.h"

struct Unk02024a4c;

void SetEffectHitCallbackBySerial(Unk020519ccH *manager, Unk0206a318C *handle,
                                  void (*callback)(Unk02024a4c *, Unk020655e0 *));
void SetEffectViewCullBySerial(Unk020519ccH *manager, Unk0206a318C *handle, s32 cull);
EffectControl *FindFirstEffectBySerial(Unk020519ccH *manager, Unk0206a318C *handle);
void AddEffectHitArea(Unk0206a944 *manager, EffectEmitter *emitter, EffectControl *effect);
