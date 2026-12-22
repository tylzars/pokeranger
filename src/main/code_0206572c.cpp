#include "main/code_0206572c.h"
#include "main/code_020651f8.h"

#pragma thumb off

Unk0206549c *InitHitArea(Unk0206549c *area) {
    InitCollisionShape((Unk020651f8 *) area);
    area->mUnk_2c.mUnk_00 = NULL;
    area->mUnk_34 = NULL;
    area->mUnk_38 = NULL;
    area->mUnk_3c = NULL;
    area->mUnk_40 = NULL;
    area->mUnk_44 = 0;
    area->mUnk_45 = 0;
    area->mUnk_46 = 0;
    area->mUnk_48 = 0;
    area->mUnk_4c = 0;
    return area;
}
