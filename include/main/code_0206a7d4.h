#pragma once

#include "types.h"
#include "main/code_02007818.h"
#include "main/code_0206549c.h"
#include "main/code_0206a318.h"
#include "main/code_020697bc.h"

#define EFFECT_EMIT_NONE 0
#define EFFECT_EMIT_SINGLE 1
#define EFFECT_EMIT_RING 2
#define EFFECT_EMIT_ALL_AROUND 3
#define EFFECT_EMIT_SINGLE_4 4
#define EFFECT_EMIT_UPWARD 5
#define EFFECT_EMIT_JITTERED 6
#define EFFECT_EMIT_FAN_NARROW 7
#define EFFECT_EMIT_FAN_MEDIUM 8
#define EFFECT_EMIT_FAN_WIDE 9
#define EFFECT_EMIT_SINGLE_10 10
#define EFFECT_EMIT_FALLING 11
void InitEffectEmitter(Unk020519ccH *manager, u32 effectId, Unk02003260A *owner, u16 targetMask, u16 strength,
                       EffectEmitter *emitter, EffectReqCsvRow *request);
