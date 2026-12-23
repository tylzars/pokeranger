#include "main/code_0209215c.h"
#include "main/code_02092d04.h"

#pragma thumb off

void ClearYakumonoTotals(Yakumono *view) {
    s32 i;
    s32 j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            view->mReactionSpawns[i].mTotals[j] = 0;
        }
    }
}
