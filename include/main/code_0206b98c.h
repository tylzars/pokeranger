#pragma once

#include "types.h"

struct Unk020655e0B;
class Unk020519ccH;
class UnkStruct_020346f0;

void RequestEffectFinishByIdOwner(Unk020519ccH *manager, s32 effectId, s32 owner);
void SetEffectAlphaMaxByIdOwner(Unk020519ccH *manager, s32 effectId, UnkStruct_020346f0 *owner, s32 alpha);
Unk020655e0B *FindFirstEffectByIdOwner(Unk020519ccH *manager, s32 effectId, s32 owner);
Unk020655e0B *FindNextEffectByIdOwner(Unk020519ccH *manager, s32 effectId, s32 owner);
s32 GetEffectBaseHitExtent(Unk020519ccH *manager, s32 effectId);
