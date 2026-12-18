#include "code_020bd38c.h"
#include "sound_player_control.h"

extern NNSSndPlayer sPlayer[32];

void func_020bd38c(u32 playerNo, u32 chBitFlag) {
    sPlayer[playerNo].mAllocChBitFlag = chBitFlag;
}
