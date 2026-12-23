#pragma once

#include "types.h"

struct ModeBank {
    ModeBank();
    /* 00 */ s32 mBgBank;
    /* 04 */ s32 mObjBank;
    /* 08 */ s32 mBgExtPlttBank;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mTexBank;
    /* 14 */ s32 mTexPlttBank;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mSubBgBank;
    /* 20 */ s32 mSubObjBank;
    /* 24 */ s32 mSubBgExtPlttBank;
    /* 28 */ s32 mUnk_28;
};

void SetBgBank(ModeBank &bank, s32 value);
void SetObjBank(ModeBank &bank, s32 value);
void SetBgExtPlttBank(ModeBank &bank, s32 value);
void SetTexBank(ModeBank &bank, s32 value);
void SetTexPlttBank(ModeBank &bank, s32 value);
void SetSubBgBank(ModeBank &bank, s32 value);
void SetSubObjBank(ModeBank &bank, s32 value);
void SetSubBgExtPlttBank(ModeBank &bank, s32 value);
