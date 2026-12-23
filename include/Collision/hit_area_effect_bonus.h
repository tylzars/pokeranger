#pragma once

#include "types.h"

#include "Collision/hit_area_find.h"
#include "Effect/emitter_alloc.h"
#include "Effect/effect_color_anim_list_links.h"
#include "Sprite/anim_player.h"
#include "Effect/emitter_release.h"
#include "Memory/new_and_block_alloc.h"
#include "Math/random_next.h"

#define EFFECT_MOVE_STRAIGHT 1
#define EFFECT_MOVE_ARC_UP 2
#define EFFECT_MOVE_ARC_DOWN 3
#define EFFECT_MOVE_OUT_AND_BACK 5
#define EFFECT_MOVE_WAVE 6
#define EFFECT_MOVE_ARC_TO_GROUND 7
#define EFFECT_MOVE_SLOWING 8
#define EFFECT_MOVE_FOLLOW_OWNER 9
#define EFFECT_MOVE_FOLLOW_OWNER_XZ 10
#define EFFECT_STATE_FREE 0
#define EFFECT_STATE_ACTIVE 1
#define EFFECT_STATE_ENDED 2
#define EFFECT_FINISH_REQUESTED 2
class EffectMgr;

class EffectMgr;

class EffectControl;

BOOL IsHitEffectKept(HitArea *area);
u32 GetHitEffectBonus(HitArea *area);
