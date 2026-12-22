#include "main/code_020654c4.h"
#include "main/code_0206572c.h"
#include "main/code_02064a28.h"
#include "main/code_02065328.h"
#include "itcm/code_01ffe930.h"

#pragma thumb off

Unk0206549c *func_020655d8(Unk0206549c *area) {
    return area->mUnk_3c;
}

void CollideHitAreaWithLater(Unk0206549c *area, Unk020519ccD *pool) {
    Unk0206549c *other;
    if ((area->mUnk_45 & 0x40) == 0) {
        return;
    }
    if (area->mUnk_40 == NULL) {
        return;
    }
    for (other = area->mUnk_3c; other != NULL; other = other->mUnk_3c) {
        if ((other->mUnk_44 & 1) == 0) {
            continue;
        }
        if ((other->mUnk_45 & 0x40) == 0) {
            continue;
        }
        if (func_01ffea60(other, area) == 0) {
            continue;
        }
        if (other->mUnk_40 != NULL) {
            other->mUnk_40(other, area);
        }
        if ((area->mUnk_44 & 1) != 0) {
            area->mUnk_40(area, other);
        }
    }
}

Unk020519ccD::Unk020519ccD() {
    s32 i;
    Unk0206549c *p;
    mUnk_0000.mUnk_00 = NULL;
    mUnk_0004.mUnk_00 = NULL;
    p = &mUnk_0008[0];
    do {
        InitHitArea(p);
        p++;
    } while (p != &mUnk_0008[56]);
    gLastHitAreaId = 0;
    for (i = 0; i < 56; i++) {
        LinkHitArea(&mUnk_0008[i], &mUnk_0004);
    }
}
