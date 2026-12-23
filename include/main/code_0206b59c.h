#pragma once

#include "types.h"
#include "main/code_020698d4.h"
#include "main/code_0206d444.h"

void SetEffectScaleBySerial(EffectMgr *manager, Unk0206a318C *handle, Vec3 *scale);
s32 GetEffectScaleXBySerial(EffectMgr *manager, Unk0206a318C *handle);
s32 GetEffectAxisScaleBySerial(EffectMgr *manager, Unk0206a318C *handle, s32 axis);
s32 GetEffectScaleYBySerial(EffectMgr *manager, Unk0206a318C *handle);
s32 GetEffectScaleZBySerial(EffectMgr *manager, Unk0206a318C *handle);
void SetEffectAlphaMaxBySerial(EffectMgr *manager, Unk0206a318C *handle, s32 alpha);
void SetEffectHiddenBySerial(EffectMgr *manager, Unk0206a318C *handle, s32 hidden);
