#pragma once

#include "types.h"
#include "Effect/effect_handle.h"
#include "Effect/effect_emitter.h"
#include "Effect/jagged_beam_create_and_stops.h"
#include "Collision/hit_area.h"
#include "Effect/effect_control.h"
#include "Effect/emitter_functions.h"
#include "Sprite/billboard.h"
#include "Effect/polygon_effect.h"
#include "Character/character.h"

void SetEffectHitCallbackBySerial(EffectMgr *manager, EffectHandle *handle, void (*callback)(HitArea *, HitArea *));
void SetEffectViewCullBySerial(EffectMgr *manager, EffectHandle *handle, s32 cull);
EffectControl *FindFirstEffectBySerial(EffectMgr *manager, EffectHandle *handle);
void AddEffectHitArea(EffectMgr *manager, EffectEmitter *emitter, EffectControl *effect);

void RequestEffectFinishBySerial(EffectMgr *manager, EffectHandle *handle);

u16 GetEffectLifeBySerial(EffectMgr *manager, EffectHandle *handle);

#define EFFECT_AXIS_Y 1
#define EFFECT_AXIS_Z 2

void SetEffectScaleBySerial(EffectMgr *manager, EffectHandle *handle, Vec3 *scale);
s32 GetEffectScaleXBySerial(EffectMgr *manager, EffectHandle *handle);
s32 GetEffectAxisScaleBySerial(EffectMgr *manager, EffectHandle *handle, s32 axis);
s32 GetEffectScaleYBySerial(EffectMgr *manager, EffectHandle *handle);
s32 GetEffectScaleZBySerial(EffectMgr *manager, EffectHandle *handle);
void SetEffectAlphaMaxBySerial(EffectMgr *manager, EffectHandle *handle, s32 alpha);
void SetEffectHiddenBySerial(EffectMgr *manager, EffectHandle *handle, BOOL hidden);

void SetEffectUniformScaleBySerial(EffectMgr *manager, EffectHandle *handle, s32 scale);

Vec3 *GetEffectPosBySerial(EffectMgr *manager, EffectHandle *handle);
void PlaceFollowEffectBySerial(EffectMgr *manager, EffectHandle *handle, Vec3 *anchor);
void SetEffectOffsetBySerial(EffectMgr *manager, EffectHandle *handle, const Vec3 *offset);

void SetEffectPosBySerial(EffectMgr *manager, EffectHandle *handle, Vec3 *pos);

BOOL IsEffectFinishingBySerial(EffectMgr *manager, EffectHandle *handle);

BOOL IsEffectAliveBySerial(EffectMgr *manager, EffectHandle *handle);

class Character;

void RequestEffectFinishByOwner(EffectMgr *manager, Character *owner);

void StopFollowEffectsByOwner(EffectMgr *manager, Character *owner);

void StopEffectByIdOwner(EffectMgr *manager, s16 effectId, Character *owner);

void RemoveEffectEmittersByIdOwner(EffectMgr *manager, u32 effectId, Character *owner);

void StopAllEffectsByOwner(EffectMgr *manager, Character *owner);

void RemoveEffectEmittersByOwner(EffectMgr *manager, Character *owner);
void StopEffectFamilyByOwner(EffectMgr *manager, u16 effectId, Character *owner);

void RequestEffectFinishByIdOwner(EffectMgr *manager, s32 effectId, Character *owner);
void SetEffectAlphaMaxByIdOwner(EffectMgr *manager, s32 effectId, Character *owner, s32 alpha);
EffectControl *FindFirstEffectByIdOwner(EffectMgr *manager, s32 effectId, Character *owner);
EffectControl *FindNextEffectByIdOwner(EffectMgr *manager, s32 effectId, Character *owner);
s32 GetEffectBaseHitExtent(EffectMgr *manager, s32 effectId);
void StopEffectBySerial(EffectMgr *manager, EffectHandle *handle);

class EffectControl;
class EffectMgr;
