#pragma once

#include "types.h"
#include "main/code_020698d4.h"
#include "main/code_0206d444.h"

void SetEffectScaleBySerial(Unk020519ccH *manager, Unk0206a318C *handle, Vec3 *scale);
s32 GetEffectScaleXBySerial(Unk020519ccH *manager, Unk0206a318C *handle);
s32 GetEffectAxisScaleBySerial(Unk020519ccH *manager, Unk0206a318C *handle, s32 axis);
s32 GetEffectScaleYBySerial(Unk020519ccH *manager, Unk0206a318C *handle);
s32 GetEffectScaleZBySerial(Unk020519ccH *manager, Unk0206a318C *handle);
void SetEffectAlphaMaxBySerial(Unk020519ccH *manager, Unk0206a318C *handle, s32 alpha);
void SetEffectHiddenBySerial(Unk020519ccH *manager, Unk0206a318C *handle, s32 hidden);
