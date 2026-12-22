#include "main/code_02065244.h"
#include "main/code_020654c4.h"
#include "main/code_02065688.h"

#pragma thumb off

void RequestHitAreaRemoval(Unk0206549cB *list, Unk0206549c *area) {
    area->mUnk_44 = 4;
}

void SetHitAreaEnabled(Unk0206549cB *list, s32 areaId, s32 enabled) {
    Unk0206549c *area = func_0206549c(list, areaId);
    if (area == NULL) {
        return;
    }
    if (enabled != 0) {
        area->mUnk_44 |= 1;
    } else {
        area->mUnk_44 &= ~1;
    }
}

// Also returns the areas flagged for removal to the free list.
void func_02065244(Unk020519ccD *pool) {
    Unk0206549c *area;
    Unk0206549c *next;
    for (area = (&pool->mUnk_0000)->mUnk_00; area != NULL; area = area->mUnk_3c) {
        CollideHitAreaWithLater(area, pool);
    }

    Unk0206549cB *activeList;
    activeList = &pool->mUnk_0000;
    Unk0206549cB *freeList = &pool->mUnk_0004;
    Unk0206549c *current = activeList->mUnk_00;
    while (current != NULL) {
        next = current->mUnk_3c;
        if ((current->mUnk_44 & 4) != 0) {
            RequestHitEffectFinish((Unk020655e0 *) current);
            UnlinkHitArea(current, &pool->mUnk_0000);
            LinkHitArea(current, &pool->mUnk_0004);
        }
        current = next;
    }
}
