#pragma once

#include "types.h"

class EffectControl;
class Unk020519ccH;
class UnkStruct_020346f0;

void RequestEffectFinishByIdOwner(Unk020519ccH *manager, s32 effectId, s32 owner);
void SetEffectAlphaMaxByIdOwner(Unk020519ccH *manager, s32 effectId, UnkStruct_020346f0 *owner, s32 alpha);
EffectControl *FindFirstEffectByIdOwner(Unk020519ccH *manager, s32 effectId, s32 owner);
EffectControl *FindNextEffectByIdOwner(Unk020519ccH *manager, s32 effectId, s32 owner);
s32 GetEffectBaseHitExtent(Unk020519ccH *manager, s32 effectId);
