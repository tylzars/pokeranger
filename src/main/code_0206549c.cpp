#include "main/code_0206549c.h"

#pragma thumb off

Unk0206549c *func_0206549c(Unk0206549cB *list, s32 areaId) {
    Unk0206549c *area = list->mUnk_00;
    while (area != NULL) {
        if (area->mUnk_4c == areaId) {
            return area;
        }
        area = area->mUnk_3c;
    }
    return NULL;
}
