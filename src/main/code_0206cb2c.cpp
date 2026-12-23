#include "main/code_0206a944.h"
#include "main/code_0206cb2c.h"
#include "main/code_02003260.h"
#include "main/code_02048acc.h"
#include "main/code_0206e6c0.h"
#include "main/code_0206e29c.h"
#include "main/code_0206fa4c.h"
#include "main/code_020020d4.h"
#include "main/code_020346f0.h"
#include "main/code_020b2bb8.h"
#include "main/code_0206a390.h"
#include "main/code_02065244.h"
#include "main/code_0206d444.h"
#include "fixed_vector_math.h"

#pragma thumb off

s32 AdvanceEffectEndCondition(Unk020655e0B *effect, s32 animEnding) {
    BOOL isOver = FALSE;
    switch (effect->mUnk_33a_3) {
        case 0:
            if (effect->mUnk_2b8 != 0) {
                effect->mUnk_2b8 = effect->mUnk_2b8 - 1;
                if (effect->mUnk_2b8 == 0) {
                    isOver = TRUE;
                }
            }
            break;
        case 1:
            if (animEnding != 0) {
                if (effect->mUnk_2b8 != 0) {
                    effect->mUnk_2b8 = effect->mUnk_2b8 - 1;
                    if (effect->mUnk_2b8 == 0) {
                        isOver = TRUE;
                    }
                }
            }
            break;
        case 2:
            if (effect->mUnk_33a_0 != 0) {
                if (effect->mUnk_2f4_5 == 0) {
                    isOver = TRUE;
                }
            }
            break;
        case 3:
            if (effect->mUnk_2f0_0 == effect->mUnk_2f2_0) {
                isOver = TRUE;
            }
            break;
    }
    return isOver;
}

void AdvanceEffectSpin(Unk020655e0B *effect) {
    switch (effect->mUnk_33b_0) {
        case 0:
            break;
        case EFFECT_SPIN_SUBTRACT:
            effect->mUnk_2bc = effect->mUnk_2bc - effect->mUnk_2ee;
            effect->mUnk_80 = effect->mUnk_2bc;
            break;
        case EFFECT_SPIN_ADD:
            effect->mUnk_2bc = effect->mUnk_2bc + effect->mUnk_2ee;
            effect->mUnk_80 = effect->mUnk_2bc;
            break;
        case 3:
            break;
    }
}

void AdvanceEffectResize(Unk020655e0B *effect) {
    switch (effect->mUnk_33a_0) {
        case 0:
            break;
        case EFFECT_RESIZE_BOTH:
            if (effect->mUnk_2f4_5 != 0) {
                effect->mUnk_2cc =
                    effect->mUnk_2cc - FX_DivS32(effect->mUnk_2cc - effect->mUnk_2e4, effect->mUnk_2f4_5);
                effect->mUnk_2d0 = effect->mUnk_2cc;
                effect->mUnk_2f4_5--;
                if (effect->mUnk_2f4_5 == 0) {
                    effect->mUnk_2cc = effect->mUnk_2e4;
                    effect->mUnk_2d0 = effect->mUnk_2e4;
                }
                RefreshEffectScale(effect);
            }
            break;
        case EFFECT_RESIZE_Y:
            if (effect->mUnk_2f4_5 != 0) {
                effect->mUnk_2d0 =
                    effect->mUnk_2d0 - FX_DivS32(effect->mUnk_2d0 - effect->mUnk_2e4, effect->mUnk_2f4_5);
                effect->mUnk_2f4_5--;
                if (effect->mUnk_2f4_5 == 0) {
                    effect->mUnk_2d0 = effect->mUnk_2e4;
                }
                RefreshEffectScale(effect);
            }
            break;
        case EFFECT_RESIZE_X:
            if (effect->mUnk_2f4_5 != 0) {
                effect->mUnk_2cc =
                    effect->mUnk_2cc - FX_DivS32(effect->mUnk_2cc - effect->mUnk_2e4, effect->mUnk_2f4_5);
                effect->mUnk_2f4_5--;
                if (effect->mUnk_2f4_5 == 0) {
                    effect->mUnk_2cc = effect->mUnk_2e4;
                }
                RefreshEffectScale(effect);
            }
            break;
    }
}

void AdvanceEffectAlpha(Unk020655e0B *effect) {
    if (effect->mUnk_2f0_5 != 0) {
        effect->mUnk_2f0_5--;
    } else if (effect->mUnk_2f2_5 != 0) {
        effect->mUnk_2f0_0 =
            (u8) (FX_DivS32((effect->mUnk_2f2_5 - 1) * (effect->mUnk_2f0_0 - effect->mUnk_2f2_0), effect->mUnk_2f2_5) +
                  effect->mUnk_2f2_0);
        effect->mUnk_2f2_5--;
        if (effect->mUnk_2f2_5 == 0) {
            effect->mUnk_2f0_0 = effect->mUnk_2f2_0;
        }
        if (effect->mUnk_302 != 0) {
            if (effect->mUnk_2f0_0 <= 10) {
                if (effect->mUnk_364->mHitAreas != NULL) {
                    SetHitAreaEnabled(effect->mUnk_364->mHitAreas, effect->mUnk_304, 0);
                }
            } else if (effect->mUnk_33b_3 == 0) {
                if (effect->mUnk_364->mHitAreas != NULL) {
                    SetHitAreaEnabled(effect->mUnk_364->mHitAreas, effect->mUnk_304, 1);
                }
            }
        }
    }
    if (effect->mUnk_2f4_0 > effect->mUnk_2f0_0) {
        func_020669d0((EffectBase *) effect, effect->mUnk_2f0_0);
    } else {
        func_020669d0((EffectBase *) effect, effect->mUnk_2f4_0);
    }
}

void SpawnTrailEffect(Unk020655e0B *effect) {
    UnkStruct_020346f0 *owner;
    if (effect->mUnk_2fc != 0) {
        if (RandomBelow(effect->mUnk_364->mRandom, 6) == 0) {
            Vec3 pos = *((UnkStruct_0206cb2c *) effect)->func_v2();
            pos.x += RandomSigned(effect->mUnk_364->mRandom, 0x1000);
            pos.z += RandomSigned(effect->mUnk_364->mRandom, 0x1000);
            owner = (UnkStruct_020346f0 *) (IsCharacterHandleValid(&effect->mUnk_34c) != 0 ? effect->mUnk_34c : 0);
            SpawnEffect(effect->mUnk_364, effect->mUnk_2fc, owner, &pos, NULL, NULL, 0x14, 0, 0, 6);
        }
    }
}

void SpawnEffectAtObject(Unk020655e0B *effect, u32 effectId, u16 targetMask) {
    Unk0206a318B *child;
    UnkStruct_020346f0 *owner;
    Vec3 pos = *((UnkStruct_0206cb2c *) effect)->func_v2();
    Vec3 direction;
    GetQuadrantDirection(&direction, effect->mUnk_2f6_0);
    owner = (UnkStruct_020346f0 *) (IsCharacterHandleValid(&effect->mUnk_34c) != 0 ? effect->mUnk_34c : 0);
    child = SpawnEffect(effect->mUnk_364, effectId, owner, &pos, &direction, NULL, 0xffff, targetMask, 0, 6);
    if (child != NULL) {
        if (effect->mUnk_33b_4 == 1) {
            child->mUnk_34 = effect->mUnk_2e8;
            child->mUnk_36 = effect->mUnk_2ea;
            child->mUnk_38 = effect->mUnk_2ec;
        }
        if (effect->mUnk_33b_6 == 1) {
            child->mUnk_3e_7 = TRUE;
        }
    }
}

void FinishEffect(Unk020655e0B *effect) {
    StopActiveEffect(effect);
    if (effect->mUnk_330 != 0xffff) {
        QueueEffectSound(gEffectSoundQueue, effect->mUnk_330);
    }
    if (effect->mUnk_2fe != 0) {
        SpawnEffectAtObject(effect, effect->mUnk_2fe, 0);
    }
    if (effect->mUnk_300 != 0) {
        SpawnEffectAtObject(effect, effect->mUnk_300, effect->mUnk_302);
    }
}

void ShiftEffectHitArea(Unk020655e0B *effect) {
    Unk0206e45c *area;
    if (effect->mUnk_302 != 0 && effect->mUnk_33a_6 != 0) {
        area = GetEffectHitArea(effect);
        if (area != NULL) {
            Vec3 pos = area->mUnk_00;
            pos.x += effect->mUnk_2a0.mOffsetY >> 8;
            pos.z += effect->mUnk_2a0.mOffsetY >> 8;
            area->mUnk_00.x = pos.x;
            area->mUnk_00.y = pos.y;
            area->mUnk_00.z = pos.z;
        }
    }
}

void AdvanceEffectAnimAndEnd(Unk020655e0B *effect) {
    BOOL isOver;
    ((UnkStruct_0206cb2c *) effect)->func_v2();
    isOver = FALSE;
    if (effect->mUnk_358 != NULL) {
        effect->mUnk_332 =
            effect->mUnk_358->mColor[0] | (effect->mUnk_358->mColor[1] << 5) | (effect->mUnk_358->mColor[2] << 10);
        if (AdvanceEffectColorAnim(effect->mUnk_358) == 0) {
            effect->mUnk_358 = NULL;
        }
    }
    s32 animEnding = IsAnimEnding(&effect->mUnk_2a0, (void *) effect->mUnk_30);
    if (animEnding != 0) {
        if (effect->mUnk_338_4 == 1) {
            effect->mUnk_2a0.mFlags |= ANIM_FLAG_PAUSED;
        }
    }
    if (AdvanceEffectEndCondition(effect, animEnding) != 0) {
        isOver = TRUE;
    } else if (effect->mUnk_339_3 != 0) {
        isOver = TRUE;
    } else if (effect->mUnk_33b_5 == 1) {
        effect->mUnk_330 = 0xffff;
        effect->mUnk_2fe = 0;
        effect->mUnk_300 = 0;
        isOver = TRUE;
    }
    if (isOver == FALSE) {
        AdvanceEffectSpin(effect);
        AdvanceEffectResize(effect);
        AdvanceEffectAlpha(effect);
        SpawnTrailEffect(effect);
        ShiftEffectHitArea(effect);
    } else {
        FinishEffect(effect);
    }
}

// FALSE also marks the object to end
s32 IsEffectInViewOrCull(Unk020655e0B *effect) {
    if (data_020f44bc == NULL) {
        return TRUE;
    }
    if (effect->mUnk_33b_6 != 0) {
        return TRUE;
    }
    Unk0204fe90 *view = (Unk0204fe90 *) data_020f44bc->mUnk_6f30;
    if (IsPointInMapView(view, ((UnkStruct_0206cb2c *) effect)->func_v2()) != 0) {
        return TRUE;
    }
    effect->mUnk_33b_5 = TRUE;
    return FALSE;
}
