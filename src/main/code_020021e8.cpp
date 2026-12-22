#include "main/code_020021e8.h"
#include "main/code_020d93b4.h"
#include "itcm/code_01ff8000.h"

#pragma thumb off

s32 func_020021e8(void *player, u32 source, s32 animIndex) {
    AnimPlayer *anim = (AnimPlayer *) player;
    Unk02007048B *table = (Unk02007048B *) source;
    u32 velocity[2];
    u32 accel[2];
    s32 count;
    s16 timer;
    if (anim->mAnimIndex == animIndex) {
        return FALSE;
    }
    count = table->mUnk_00->mCount;
    if (count != 0) {
        if (count < animIndex) {
            animIndex = 0;
        }
    }
    anim->mAnimIndex = animIndex;
    if (anim->mCommandPos >= 0) {
        __clear(velocity, 8);
        __clear(accel, 8);
        timer = anim->mFrameTimer;
        ExecAnimCommands(anim, table, velocity, accel);
        anim->mFrameTimer = timer;
        return TRUE;
    }
    return FALSE;
}
