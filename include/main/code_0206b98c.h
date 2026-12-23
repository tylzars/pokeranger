#pragma once

#include "types.h"

struct Unk020655e0B;
struct Unk020698d4;
class UnkStruct_020346f0;

void RequestEffectFinishByIdOwner(Unk020698d4 *manager, s32 effectId, s32 owner);
void SetEffectAlphaMaxByIdOwner(Unk020698d4 *manager, s32 effectId, UnkStruct_020346f0 *owner, s32 alpha);
Unk020655e0B *FindFirstEffectByIdOwner(Unk020698d4 *manager, s32 effectId, s32 owner);
Unk020655e0B *FindNextEffectByIdOwner(Unk020698d4 *manager, s32 effectId, s32 owner);
s32 GetEffectBaseHitExtent(Unk020698d4 *manager, s32 effectId);
