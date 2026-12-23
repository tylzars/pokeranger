#include "code_020bd38c.h"
#include "sound_player_control.h"

void SetSoundPlayerChannelMask(u32 playerNo, u32 chBitFlag) {
    sPlayer[playerNo].mAllocChBitFlag = chBitFlag;
}
