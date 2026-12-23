#pragma once

#include "types.h"

class EffectControl;
class EffectMgr;
class Character;
class Character;

void RequestEffectFinishByIdOwner(EffectMgr *manager, s32 effectId, Character *owner);
void SetEffectAlphaMaxByIdOwner(EffectMgr *manager, s32 effectId, Character *owner, s32 alpha);
EffectControl *FindFirstEffectByIdOwner(EffectMgr *manager, s32 effectId, Character *owner);
EffectControl *FindNextEffectByIdOwner(EffectMgr *manager, s32 effectId, Character *owner);
s32 GetEffectBaseHitExtent(EffectMgr *manager, s32 effectId);
