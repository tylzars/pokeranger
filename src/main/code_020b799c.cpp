#include "main/code_020b799c.h"
#include "code_020bc990.h"
#include "main/code_02001184.h"
#include "main/code_020b7ac8.h"
#include "main/code_020b7b9c.h"

#pragma thumb on
#pragma optimization_level 0

s32 HSN::FgmHandle::func_v2(s32 number) {
    s32 isStarted = StartSoundSeqArc(data_020f500c, &mUnk_0c, mUnk_04, number);
    if (isStarted != 0) {
        mUnk_08 = number;
    }
    return isStarted;
}

s32 HSN::FgmHandle::func_v3(s32 number) {
    func_v4(0);
    return func_v2(number);
}

void HSN::FgmHandle::func_v4(s32 fadeFrames) {
    StopSoundHandle(data_020f500c, &mUnk_0c, fadeFrames);
    mUnk_08 = -1;
}

s32 HSN::FgmHandle::func_v5(s32 number) {
    if (number != mUnk_08) {
        return 0;
    }
    return IsSoundHandlePlaying(data_020f500c, &mUnk_0c);
}

s32 HSN::FgmHandle::func_v6(...) {
    return IsSoundHandlePlaying(data_020f500c, &mUnk_0c);
}

void HSN::FgmHandle::func_v8(s32 volume) {
    SetSoundHandleVolume(data_020f500c, &mUnk_0c, volume);
}

void HSN::FgmHandle::func_v9(s32 pitch) {
    SetSoundHandlePitch(data_020f500c, &mUnk_0c, pitch);
}

void HSN::FgmHandle::func_v10(s32 pan) {
    SetSoundHandlePan(data_020f500c, &mUnk_0c, pan);
}
