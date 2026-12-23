#pragma once

#include "types.h"
#include "Input/demo_pen_script.h"

struct StaffrollGlyph;
struct StaffrollBack;

struct ByteTable {
    /* 00 */ u8 *mItems;
    /* 04 */ u32 mCount;
    /* 08 */ u32 mCapacity;
};

struct ByteTableTag;

struct StaffrollKomaPos {
    /* 00 */ s8 mX;
    /* 01 */ s8 mY;
};

struct StaffrollKomaTable {
    /* 00 */ StaffrollKomaPos mPositions[0xfe];
    /* 1fc */ s32 pad_1fc;
};

s32 GetAbsoluteValue(s32 value);
u32 RoundUpToWord(u32 size);
u32 RoundDownToWord(u32 value);
void AppendNullPointers(PtrTable *list, u32 count, ByteTableTag tag);
ByteTable *DestructStaffrollByteTable(ByteTable *vector);
void AppendZeroBytes(ByteTable *vector, u32 count, ByteTableTag tag);
void ReallocateAndAppendPointers(PtrTable *list, u32 count);
void ReallocateAndAppendBytes(ByteTable *vector, u32 count);
u32 ComputeByteTableCapacity(ByteTable *vector, u32 extraSize);
ByteTable *ClearAndDestructByteTable(ByteTable *vector);
ByteTable *DestructByteTable(ByteTable *vector);
void InitByteTableStorage(ByteTable *vector, u32 capacity, ByteTableTag tag);
void DrawStaffrollKoma(s32 x, s32 y, s32 alpha, u32 frame);
void DrawStaffrollEndPicture(u32 entryIndex);
void DrawStaffrollQuad(s32 x, s32 y, s32 depth, s32 width, s32 height);

struct ByteTableGrowBuffer : ByteTable {
    /* 0c */ u32 *mOwnerCapacity;
    /* 10 */ u32 mFrontOffset;
};

class StaffrollEnd {
public:
    void DrawStaffrollEnd(u32 endFrames);
    void UploadStaffrollEndPalette(s32 endFrames);
};

StaffrollEnd *InitStaffrollEnd(StaffrollEnd *end);

#include "Mode/mode_bank.h"
#include "Mode/mode_mgr.h"
#include "Memory/new_and_delete.h"

class ModeStaffroll;

void ModeStaffrollVBlank();

struct OamEntry {
    void SetOamEntry(s16 x, s16 y, u32 attr2Bits, u32 attr0Bits, u32 flag2Set, u32 attrBits, u32 sizeBits,
                     u32 flag13Set, u32 tile, u32 palette, u32 matrixIndex);
    /* 00 */ u32 mAttrs;
    /* 04 */ u16 mTileAndPalette;
    /* 06 */ s16 mAffineParam;
};

struct StaffrollGlyph {
    void UpdateStaffrollGlyph(s32 touchX, s32 touchY, BOOL isPressed, bool isHeld, s32 centerX, s32 centerY,
                              s32 micStrength);
    s32 GetDrawY();
    s32 GetDrawX();
    StaffrollGlyph();
    StaffrollGlyph(s32 x, s32 y, u16 charCode, u8 isPinned) {
        mX = x;
        mY = y;
        mOffsetX = 0;
        mOffsetY = 0;
        mVelocityX = 0;
        mVelocityY = 0;
        mAngle = 0;
        mAngleSpeed = 0;
        mCharCode = charCode;
        mIsPinned = isPinned;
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
    StaffrollBack(u32 numberOrSize);
    void QueueStaffrollBack();

    /* 00 */ ByteTable mChars;
    /* 0c */ ByteTable mScreenMap;
    /* 18 */ ByteTable mPalette;
};

struct StaffrollEndRef {
    /* 00 */ StaffrollEnd *mStaffrollEnd;
};

struct StaffrollEndPointer {
    StaffrollEndPointer(StaffrollEnd *staffrollEnd) : mStaffrollEnd(staffrollEnd) {}
    ~StaffrollEndPointer() {
        if (mStaffrollEnd != 0) {
            ::operator delete(mStaffrollEnd);
        }
    }
    StaffrollEndRef Detach() {
        StaffrollEnd *p = mStaffrollEnd;
        mStaffrollEnd = 0;
        StaffrollEndRef r;
        r.mStaffrollEnd = p;
        return r;
    }

    /* 00 */ StaffrollEnd *mStaffrollEnd;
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
    /* 54 */ OamEntry *mBottomOam;
    /* 58 */ OamEntry *mTopOam;
};

struct ByteTableTag {
    /* 00 */ u8 mUnk_00;
};
