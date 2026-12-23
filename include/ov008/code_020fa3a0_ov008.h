#pragma once

#include "types.h"
#include "main/code_020a9470.h"

struct StaffrollGlyph;
struct StaffrollBack;

void ConstructStaffrollGlyph(StaffrollGlyph *glyph);
StaffrollBack *InitStaffrollBack(StaffrollBack *back, u32 numberOrSize);

struct Unk020fc4f4A {
    /* 00 */ u8 *mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
};

struct Unk020fc4f4G;

struct StaffrollKomaPos {
    /* 00 */ s8 mX;
    /* 01 */ s8 mY;
};

struct StaffrollKomaTable {
    /* 00 */ StaffrollKomaPos mPositions[0xfe];
    /* 1fc */ s32 mUnk_1fc;
};

s32 GetAbsoluteValue(s32 value);
u32 RoundUpToWord(u32 size);
u32 RoundDownToWord(u32 value);
void AppendNullPointers(PtrTable *list, u32 count, Unk020fc4f4G tag);
Unk020fc4f4A *DestructStaffrollByteTable(Unk020fc4f4A *vector);
void AppendZeroBytes(Unk020fc4f4A *vector, u32 count, Unk020fc4f4G tag);
void ReallocateAndAppendPointers(PtrTable *list, u32 count);
void ReallocateAndAppendBytes(Unk020fc4f4A *vector, u32 count);
u32 ComputeByteTableCapacity(Unk020fc4f4A *vector, u32 extraSize);
Unk020fc4f4A *ClearAndDestructByteTable(Unk020fc4f4A *vector);
Unk020fc4f4A *DestructByteTable(Unk020fc4f4A *vector);
void InitByteTableStorage(Unk020fc4f4A *vector, u32 capacity, Unk020fc4f4G tag);
void UploadStaffrollEndPalette(void *end, s32 endFrames);
void DrawStaffrollEnd(void *end, u32 endFrames);
void DrawStaffrollKoma(s32 x, s32 y, s32 alpha, u32 frame);
void DrawStaffrollEndPicture(u32 entryIndex);
void DrawStaffrollQuad(s32 x, s32 y, s32 depth, s32 width, s32 height);

struct Unk020fc4f4E : Unk020fc4f4A {
    /* 0c */ u32 *mUnk_0c;
    /* 10 */ u32 mUnk_10;
};

void *InitStaffrollEnd(void *end);

#include "main/code_0201f150.h"
#include "main/code_020b20b0.h"

class ModeStaffroll;

void ModeStaffrollVBlank();

struct Unk020fa8b0A {
    void SetOamEntry(s16 b, s16 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i, u32 j, u32 k, u32 l);
    /* 00 */ u32 mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ s16 mUnk_06;
};

struct StaffrollGlyph {
    void UpdateStaffrollGlyph(s32 touchX, s32 touchY, u32 isPressed, bool isHeld, s32 centerX, s32 centerY,
                              s32 micStrength);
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
    void QueueStaffrollBack();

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
