#pragma once

#include "types.h"
#include "main/code_020a9470.h"
#include "ov008/code_020fbe64.h"
#include "main/code_0201f150.h"
#include "main/code_020b20b0.h"

class ModeStaffroll;

void ModeStaffrollVBlank();

struct Unk020fa8b0A {
    void func_ov008_020fa8b0(s16 b, s16 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i, u32 j, u32 k, u32 l);
    /* 00 */ u32 mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ s16 mUnk_06;
};

struct StaffrollGlyph {
    s32 GetDrawY();
    s32 GetDrawX();
    StaffrollGlyph(s32 a, s32 b, u16 c, u8 d) {
        mX = a;
        mY = b;
        mOffsetX = 0;
        mOffsetY = 0;
        mVelocityX = 0;
        mVelocityY = 0;
        mAngle = 0;
        mAngleSpeed = 0;
        mCharCode = c;
        mIsPinned = d;
    }
    /* 00 */ s32 mX;
    /* 04 */ s32 mY;
    /* 08 */ s32 mOffsetX;
    /* 0c */ s32 mOffsetY;
    /* 10 */ s32 mVelocityX;
    /* 14 */ s32 mVelocityY;
    /* 18 */ s32 mAngle;
    /* 1c */ s32 mAngleSpeed;
    /* 20 */ u16 mCharCode;
    /* 22 */ u8 mIsPinned;
};

struct StaffrollBack {
    /* 00 */ Unk020fc4f4A mChars;
    /* 0c */ Unk020fc4f4A mScreenMap;
    /* 18 */ Unk020fc4f4A mPalette;
};

struct StaffrollEndRef {
    /* 00 */ void *mStaffrollEnd;
};

struct StaffrollEndPointer {
    StaffrollEndPointer(void *a) : mStaffrollEnd(a) {}
    ~StaffrollEndPointer() {
        if (mStaffrollEnd != 0) {
            ::operator delete(mStaffrollEnd);
        }
    }
    StaffrollEndRef Detach() {
        void *p = mStaffrollEnd;
        mStaffrollEnd = 0;
        StaffrollEndRef r;
        r.mStaffrollEnd = p;
        return r;
    }

    /* 00 */ void *mStaffrollEnd;
};

class ModeStaffroll : public Mode {
public:
    ModeStaffroll();
    virtual ~ModeStaffroll();
    virtual FactoryBase *UpdateMode();
    virtual void DrawMode();

    /* 34 */ StaffrollGlyph *mGlyphs;
    /* 38 */ u32 mGlyphCount;
    /* 3c */ s32 mTextHeight;
    /* 40 */ u32 mStaffrollFrames;
    /* 44 */ StaffrollEndPointer mStaffrollEnd;
    /* 48 */ PtrTable mBacks;
    /* 54 */ Unk020fa8b0A *mBottomOam;
    /* 58 */ Unk020fa8b0A *mTopOam;
};

struct Unk020fc4f4G {
    /* 00 */ u8 mUnk_00;
};
