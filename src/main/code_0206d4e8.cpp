#include "main/code_0206d4e8.h"
#include "main/code_0206cb2c.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_02007010.h"
#include "main/code_0206bfb4.h"
#include "fixed_vector_math.h"
#include "main/code_02047210.h"
#include "main/code_02090a0c.h"

#pragma thumb off

void UpdateEffectHitArea(Unk020655e0B *effect) {
    Unk0206e45c *area;
    s32 extent;
    s32 holeExtent;
    s32 scale;
    if (effect->mUnk_302 != 0) {
        Vec3 pos = *((UnkStruct_0206cb2c *) effect)->func_v2();
        area = GetEffectHitArea(effect);
        if (area != NULL) {
            area->mUnk_48 = effect->mUnk_2f8;
            area->mUnk_45 = effect->mUnk_302;
            pos.x += effect->mUnk_308;
            pos.z += effect->mUnk_30a;
            area->mUnk_00.x = pos.x;
            area->mUnk_00.y = pos.y;
            area->mUnk_00.z = pos.z;
            holeExtent = effect->mUnk_2cc >> 4;
            extent = holeExtent;
            if (effect->mUnk_30c != 0x1000) {
                extent = MUL_FIXED12_ROUNDED(extent, effect->mUnk_30c);
            }
            scale = effect->mUnk_2e8;
            if (scale != 0x1000) {
                extent = MUL_FIXED12_ROUNDED(extent, scale);
            }
            if (effect->mUnk_310 != 0x1000) {
                holeExtent = MUL_FIXED12_ROUNDED(holeExtent, effect->mUnk_310);
            }
            if (scale != 0x1000) {
                holeExtent = MUL_FIXED12_ROUNDED(holeExtent, scale);
            }
            area->mUnk_18 = extent;
            area->mUnk_1c = holeExtent;
            area->mUnk_24 = MUL_FIXED12_ROUNDED(area->mUnk_20, area->mUnk_18);
            area->mUnk_28 = MUL_FIXED12_ROUNDED(area->mUnk_20, area->mUnk_1c);
            s32 *velocity = &effect->mUnk_2c0;
            area->mUnk_0c.x = velocity[0];
            area->mUnk_0c.y = velocity[1];
            area->mUnk_0c.z = velocity[2];
            area->mUnk_34 = effect;
        }
    }
}

void AdvanceActiveEffect(Unk020655e0B *effect) {
    switch (effect->mUnk_339_0) {
        case 0:
            return;
        case 1:
            AdvanceEffectMotion(effect);
            UpdateEffectHitArea(effect);
            effect->mUnk_334++;
            break;
        case 2:
            break;
    }
}

void AdvanceEffectArcSpeed(Unk020655e0B *effect) {
    effect->mUnk_348 += effect->mUnk_340;
    if (effect->mUnk_348 > 0) {
        effect->mUnk_340 -= effect->mUnk_344;
    } else {
        effect->mUnk_339_3 = 2;
    }
}

void AdvanceEffectStraight(Unk020655e0B *effect) {
    Vec3 pos = *((UnkStruct_0206cb2c *) effect)->func_v2();
    pos.x += effect->mUnk_2c0;
    pos.y += effect->mUnk_2c4;
    pos.z += effect->mUnk_2c8;
    SetBillboardPosition(effect, &pos);
}

void AdvanceEffectArcPos(Unk020655e0B *effect, s32 isUp) {
    Vec3 pos = *((UnkStruct_0206cb2c *) effect)->func_v2();
    pos.x += effect->mUnk_2c0 >> 1;
    pos.z += effect->mUnk_2c8 >> 1;
    if (isUp != 0) {
        pos.y += effect->mUnk_340;
    } else {
        pos.y -= effect->mUnk_340;
    }
    SetBillboardPosition(effect, &pos);
}

void AdvanceEffectArcUp(Unk020655e0B *effect) {
    AdvanceEffectArcPos(effect, TRUE);
    AdvanceEffectArcSpeed(effect);
}

void AdvanceEffectArcDown(Unk020655e0B *effect) {
    AdvanceEffectArcPos(effect, FALSE);
    AdvanceEffectArcSpeed(effect);
}

void AdvanceEffectOutAndBack(Unk020655e0B *effect) {
    Vec3 pos = *((UnkStruct_0206cb2c *) effect)->func_v2();
    pos.x += effect->mUnk_2c0;
    pos.y += effect->mUnk_2c4;
    pos.z += effect->mUnk_2c8;
    SetBillboardPosition(effect, &pos);
    if (effect->mUnk_2b8 == effect->mUnk_2ba) {
        effect->mUnk_2c0 = effect->mUnk_340;
        effect->mUnk_2c4 = effect->mUnk_344;
        effect->mUnk_2c8 = effect->mUnk_348;
    } else if (effect->mUnk_2b8 > effect->mUnk_2ba) {
        effect->mUnk_340 = -effect->mUnk_2c0;
        effect->mUnk_344 = -effect->mUnk_2c4;
        effect->mUnk_348 = -effect->mUnk_2c8;
        effect->mUnk_2c0 -= FX_DivS32(effect->mUnk_2c0, effect->mUnk_2b8 - effect->mUnk_2ba);
        effect->mUnk_2c4 -= FX_DivS32(effect->mUnk_2c4, effect->mUnk_2b8 - effect->mUnk_2ba);
        effect->mUnk_2c8 -= FX_DivS32(effect->mUnk_2c8, effect->mUnk_2b8 - effect->mUnk_2ba);
    } else {
        effect->mUnk_2c0 += effect->mUnk_340;
        effect->mUnk_2c4 += effect->mUnk_344;
        effect->mUnk_2c8 += effect->mUnk_348;
    }
}

void AdvanceEffectWave(Unk020655e0B *effect) {
    s32 wave;
    s32 offsetY;
    s32 phase;
    if (effect->mUnk_2b6 != 0x127) {
        phase = effect->mUnk_348;
        if (phase < 0) {
            phase = -phase;
        }
        wave = data_020df688[((((phase << 16) / 0x6488) & 0xffff) >> 4) * 2 + 1];
    } else if (effect->mUnk_348 >= 0) {
        wave = data_020df688[((((effect->mUnk_348 << 16) / 0x6488) & 0xffff) >> 4) * 2];
    } else {
        wave = -data_020df688[((((-effect->mUnk_348 << 16) / 0x6488) & 0xffff) >> 4) * 2];
    }
    offsetY = MUL_FIXED12_ROUNDED(wave, effect->mUnk_340);
    effect->mUnk_348 = effect->mUnk_348 + effect->mUnk_344;
    phase = effect->mUnk_348;
    if (phase > 0x6488) {
        func_0206c598(effect);
        effect->mUnk_348 = phase - 0x6488;
    }
    AdvanceEffectStraight(effect);
    effect->mUnk_50 += offsetY;
}

void AdvanceEffectArcToGround(Unk020655e0B *effect) {
    AdvanceEffectArcPos(effect, TRUE);
    effect->mUnk_348 += effect->mUnk_340;
    if (effect->mUnk_348 > 0 || effect->mUnk_50 > 0) {
        effect->mUnk_340 -= effect->mUnk_344;
    } else {
        effect->mUnk_339_3 = 2;
    }
}

void AdvanceEffectSlowing(Unk020655e0B *effect) {
    AdvanceEffectStraight(effect);
    effect->mUnk_2c0 -= FX_DivS32(effect->mUnk_2c0, effect->mUnk_340);
    effect->mUnk_2c4 -= FX_DivS32(effect->mUnk_2c4, effect->mUnk_340);
    effect->mUnk_2c8 -= FX_DivS32(effect->mUnk_2c8, effect->mUnk_340);
    if ((u32) effect->mUnk_340 > 1) {
        effect->mUnk_340--;
    }
}

void AddEffectAnimOffset(Unk020655e0B *effect, UnkStruct_020346f0 *owner, Vec3 *pos) {
    if (effect->mUnk_33b_7 == 0) {
        return;
    }
    pos->x += (effect->mUnk_2a0.mUnk_0a >> 8) << 9;
    pos->y += (effect->mUnk_2a0.mUnk_0c >> 8) << 9;
    if (owner != NULL) {
        pos->y -= (owner->mUnk_2b4 >> 8) << 9;
    }
}

void AdvanceEffectFollowOwner(Unk020655e0B *effect) {
    UnkStruct_020346f0 *owner =
        (UnkStruct_020346f0 *) (IsCharacterHandleValid(&effect->mUnk_34c) != 0 ? effect->mUnk_34c : 0);
    if (owner != NULL) {
        Vec3 pos = *owner->vfunc_76();
        pos.x += effect->mUnk_2d8.x;
        pos.y += effect->mUnk_2d8.y;
        pos.z += effect->mUnk_2d8.z;
        AddEffectAnimOffset(effect, owner, &pos);
        SetBillboardPosition(effect, &pos);
        func_0206c2fc(effect, owner->mUnk_2a8[1], owner->mUnk_404);
    }
}

void AdvanceEffectFollowOwnerXz(Unk020655e0B *effect) {
    UnkStruct_020346f0 *owner =
        (UnkStruct_020346f0 *) (IsCharacterHandleValid(&effect->mUnk_34c) != 0 ? effect->mUnk_34c : 0);
    if (owner != NULL) {
        Vec3 pos = *((UnkStruct_0206cb2c *) effect)->func_v2();
        Vec3 target = *owner->vfunc_76();
        target.x += effect->mUnk_2d8.x;
        target.y = pos.y;
        target.z += effect->mUnk_2d8.z;
        AddEffectAnimOffset(effect, NULL, &target);
        SetBillboardPosition(effect, &target);
        func_0206c2fc(effect, owner->mUnk_2a8[1], owner->mUnk_404);
    }
}

void AdvanceEffectMotion(Unk020655e0B *effect) {
    u32 i;
    s32 size;
    Unk020f4730 *shadows;
    Unk02090a0c *shadow;
    s32 byteOffset;
    AdvanceEffectSteering(effect);
    if (effect->mUnk_33a_7 != 0 && data_020f4730 != NULL) {
        Vec3 pos = *((UnkStruct_0206cb2c *) effect)->func_v2();
        size = effect->mUnk_2cc >> 4;
        if (effect->mUnk_2e8 != 0x1000) {
            size = MUL_FIXED12_ROUNDED(size, effect->mUnk_2e8);
        }
        pos.y = 0;
        shadows = data_020f4730;
        for (i = 0; i < 12; i++) {
            if (shadows->mUnk_98[i] == 0) {
                byteOffset = i * 0x34;
                shadows->mUnk_98[i] = 1;
                ((Unk02090a0c *) (shadows->mUnk_94 + byteOffset))->mUnk_33 = 0;
                func_02090a4c((Unk02090a0c *) (shadows->mUnk_94 + byteOffset), size);
                func_02090bd4((Unk02090a0c *) (shadows->mUnk_94 + byteOffset), 0x20);
                shadow = (Unk02090a0c *) (shadows->mUnk_94 + byteOffset);
                shadow->mUnk_04.x = pos.x;
                shadow->mUnk_04.y = pos.y;
                shadow->mUnk_04.z = pos.z;
                break;
            }
        }
    }
    switch (effect->mUnk_337_4) {
        case 1:
            AdvanceEffectStraight(effect);
            break;
        case 2:
            AdvanceEffectArcUp(effect);
            break;
        case 3:
            AdvanceEffectArcDown(effect);
            break;
        case 5:
            AdvanceEffectOutAndBack(effect);
            break;
        case 6:
            AdvanceEffectWave(effect);
            break;
        case 7:
            AdvanceEffectArcToGround(effect);
            break;
        case 8:
            AdvanceEffectSlowing(effect);
            break;
        case 9:
            AdvanceEffectFollowOwner(effect);
            break;
        case 10:
            AdvanceEffectFollowOwnerXz(effect);
            break;
    }
}
