#pragma once

#include "types.h"

struct LoadedSoundGroup {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
};

class ModeSoundLoad {
public:
    virtual ~ModeSoundLoad();
    s32 func_0201e4b4();
    s32 func_0201e4c4(s32 b);
    void func_0201e4d4(s32 b, s32 c, s32 d);
    void func_0201e54c(s32 b);
    void func_0201e578(s32 b);
    void func_0201e584(s32 b);
    void func_0201e590(s32 b);
    s32 func_0201e59c(s32 b, s32 c);
    s32 func_0201e5d0(s32 b, s32 c);
    void func_0201e65c(s32 b);
    void func_0201e6e4();
    void func_0201e6f0();
    void func_0201e6fc(s32 b);
    void func_0201e754();
    s32 func_0201e784(s32 b);
    s32 func_0201e7a4(s32 b, s32 c);
    s32 func_0201e7cc(s32 b);

    /* 04 */ s32 mPendingHeapState;
    /* 08 */ s32 mGroupCount;
    /* 0c */ s32 mKindHeapStates[4];
    /* 1c */ LoadedSoundGroup mGroups[8];
};
