#pragma once

#include "types.h"
#include "main/code_020655e0.h"

void SetEffectScale(Unk0206a318C *handle, Vec3 *scale);
s32 GetEffectScaleX(Unk0206a318C *handle);
s32 GetEffectScaleY(Unk0206a318C *handle);
s32 GetEffectScaleZ(Unk0206a318C *handle);
void SetEffectAlphaMax(Unk0206a318C *handle, s32 alpha);
void SetEffectHidden(Unk0206a318C *handle, BOOL hidden);
void SetEffectViewCull(Unk0206a318C *handle, BOOL canCull);
void RequestEffectFinish(Unk0206a318C *handle);
