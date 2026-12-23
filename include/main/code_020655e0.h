#pragma once

#include "types.h"

#include "main/code_0206549c.h"
#include "main/code_0206a318.h"
#include "main/code_0206f484.h"
#include "main/code_020020d4.h"
#include "main/code_0206e77c.h"
#include "main/code_020b20e8.h"
#include "main/code_020b2bfc.h"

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

struct Unk0206a944;

class EffectControl;

typedef struct Unk020655e0C : Unk0206a318C {
} Unk020655e0C;

u8 IsHitEffectKept(HitArea *area);
u32 GetHitEffectBonus(HitArea *area);
