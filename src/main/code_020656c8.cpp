#include "main/code_0206549c.h"

#pragma thumb off

void LinkHitArea(Unk0206549c *area, Unk0206549cB *list) {
    if (list->mUnk_00 != NULL) {
        list->mUnk_00->mUnk_38 = area;
        area->mUnk_3c = list->mUnk_00;
    } else {
        area->mUnk_3c = NULL;
    }
    area->mUnk_38 = NULL;
    list->mUnk_00 = area;
}

void UnlinkHitArea(Unk0206549c *area, Unk0206549cB *list) {
    if (area->mUnk_3c != NULL) {
        area->mUnk_3c->mUnk_38 = area->mUnk_38;
    }
    if (area->mUnk_38 != NULL) {
        area->mUnk_38->mUnk_3c = area->mUnk_3c;
    } else if (list->mUnk_00 == area) {
        list->mUnk_00 = area->mUnk_3c;
    }
}
