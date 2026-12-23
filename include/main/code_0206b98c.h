#pragma once

#include "types.h"

class EffectControl;
class EffectMgr;
class Pokemon;

void RequestEffectFinishByIdOwner(EffectMgr *manager, s32 effectId, s32 owner);
void SetEffectAlphaMaxByIdOwner(EffectMgr *manager, s32 effectId, Pokemon *owner, s32 alpha);
EffectControl *FindFirstEffectByIdOwner(EffectMgr *manager, s32 effectId, s32 owner);
EffectControl *FindNextEffectByIdOwner(EffectMgr *manager, s32 effectId, s32 owner);
s32 GetEffectBaseHitExtent(EffectMgr *manager, s32 effectId);
