#include "Sprite/anim_channel_reset.h"

#pragma thumb on

void ResetAnimChannel(AnimChannel *channels, s32 channel) {
    channels[channel].mCommand = NULL;
    channels[channel].mUnk_08 = 0;
    channels[channel].mWaitTimer = 1;
    channels[channel].mLoopCount = 0;
    channels[channel].mLoopLimit = 0;
}
