#include "main/code_02065328.h"
#include "main/code_020346f0.h"
#include "main/code_020d93b4.h"
#include "main/code_02007818.h"

#pragma thumb off

s32 gLastHitAreaId;

s32 func_02065328(Unk0206549cB *list, void *owner, Vec3 *position, Vec3 *velocity, s32 extent, s32 scale,
                  s32 strength) {
    Unk0206549c *area = list[1].mUnk_00;
    if (area != NULL) {
        UnlinkHitArea(area, &list[1]);
        LinkHitArea(area, list);
        SetCharacterHandle(&area->mUnk_2c, (Unk02003260A *) owner);
        area->mUnk_34 = NULL;
        area->mUnk_40 = NULL;
        if (position != NULL) {
            area->mUnk_00 = position->x;
            area->mUnk_04 = position->y;
            area->mUnk_08 = position->z;
        } else {
            Vec3 zero;
            __clear(&zero, 12);
            area->mUnk_00 = zero.x;
            area->mUnk_04 = zero.y;
            area->mUnk_08 = zero.z;
        }
        if (velocity != NULL) {
            area->mUnk_0c = velocity->x;
            area->mUnk_10 = velocity->y;
            area->mUnk_14 = velocity->z;
        } else {
            Vec3 zero;
            __clear(&zero, 12);
            area->mUnk_0c = zero.x;
            area->mUnk_10 = zero.y;
            area->mUnk_14 = zero.z;
        }
        area->mUnk_46 = strength;
        area->mUnk_18 = extent;
        area->mUnk_20 = scale;
        area->mUnk_24 = MUL_FIXED12_ROUNDED(area->mUnk_20, area->mUnk_18);
        area->mUnk_28 = MUL_FIXED12_ROUNDED(area->mUnk_20, area->mUnk_1c);
        area->mUnk_44 = 0x11;
        gLastHitAreaId = gLastHitAreaId + 1;
        area->mUnk_4c = gLastHitAreaId;
        return area->mUnk_4c;
    }
    return 0;
}
