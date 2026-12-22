#include "main/code_02065300.h"

#pragma thumb off

int func_02065300(Unk0206549cB *list, s32 areaId) {
    Unk0206549c *area = func_0206549c(list, areaId);
    if (area) {
        area->mUnk_44 = 4;
        return 1;
    }
    return 0;
}
