#pragma once

#include "Effect/effect_csv_tables.h"
#include "Effect/polygon_effect_set_ref.h"
#include "Character/character_handle_set.h"
#include "Math/hardware_divide.h"
#include "Collision/hit_area_effect_bonus.h"
#include "Effect/active_effect_stop.h"
#include "Effect/emitter_release.h"

class Character;


BOOL StopLowPriorityEffect(EffectMgr *manager, u32 priority);
void StopOwnerEffectsByIds(EffectMgr *manager, s32 id0, s32 id1, s32 id2, s32 id3, s32 id4, Character *owner);
BOOL CreateJaggedBeamEffect(EffectMgr *manager, s32 effectId, Character *owner, Vec3 *position, Vec3 *direction,
                            s32 lifetime, u16 hitTargets, EffectEmitter *emitter, EffectReqCsvRow *request);
s16 GetBeamWidthByKind(s32 kind);
