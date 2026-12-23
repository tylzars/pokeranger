#pragma once

#include "types.h"
#include "Sprite/anim_player.h"
#include "Graphics/obj_chars_vram_mgr.h"

struct ObjDescEntry;

struct PaletteVramRef;

struct ObjDataBlock {
    /* 00 */ signed char *mData;
    /* 04 */ u16 mSize;
};

// ObjStreamPart::mFlipBits, the texture axes mirrored
#define OBJ_PART_FLIP_S 1
#define OBJ_PART_FLIP_T 2
struct ObjStreamPart {
    /* 00 */ u16 mTileIndex;
    /* 02 */ u8 mSizeShiftS;
    /* 03 */ u8 mSizeShiftT;
    /* 04 */ u16 mPaletteByteOffset;
    /* 06 */ u16 mFlipBits;
    /* 08 */ s16 mX;
    /* 0a */ s16 mY;
};

struct ObjStreamFrame {
    /* 00 */ ObjStreamPart *mParts;
    /* 04 */ u16 mCount;
    /* 06 */ u8 pad_06[0x2];
};

struct ObjStreamTiles {
    /* 00 */ u32 *mWords;
    /* 04 */ s32 mUnk_04;
};

struct ObjDescStreamView {
    /* 00 */ u8 pad_00[4];
    /* 04 */ ObjStreamFrame **mFrameTable;
// on the parked list, not updated or drawn
#define OBJ_FLAG_PARKED 1
// the animation does not step
#define OBJ_FLAG_ANIM_PAUSED 8
// tile and palette blocks may be shared with a copy
#define OBJ_FLAG_SHARES_VRAM 0x10
// belongs to the sub screen manager
#define OBJ_FLAG_SUB_SCREEN 0x20
// tiles are loaded frame by frame
#define OBJ_FLAG_STREAM_CHARS 0x40
// reload the current frame's tiles
#define OBJ_FLAG_CHARS_DIRTY 0x80
// keep the tile block when the description changes
#define OBJ_FLAG_KEEP_CHARS_VRAM 0x100
// keep the palette block when the description changes
#define OBJ_FLAG_KEEP_PALETTE_VRAM 0x200
// write a frame's parts from the last
#define OBJ_FLAG_REVERSE_PARTS 0x400
// join lists at the tail
#define OBJ_FLAG_LINK_AT_TAIL 0x800
// do not restart the animation at its end
#define OBJ_FLAG_ANIM_ONCE 0x1000
// parking and unparking change only the parked flag
#define OBJ_FLAG_STAY_LINKED 0x2000
    /* 08 */ ObjStreamTiles **mTiles;
};

struct ObjPartAttr {
    /* 00 */ u16 mAttr0;
    /* 02 */ u16 mAttr1;
    /* 04 */ u16 mAttr2;
};

struct ObjFrame {
    /* 00 */ ObjPartAttr *mParts;
    /* 04 */ u16 mCount;
    /* 06 */ u8 pad_06[0x2];
};

struct ObjDescFrameView {
    /* 00 */ u8 pad_00[4];
    /* 04 */ ObjFrame **mFrameTable;
};

struct Obj;

void AdvanceObjAnim(Obj *obj);

struct Obj {
    Obj(u32 flags);
    Obj(Obj &source);
    virtual ~Obj();
    virtual void UpdateObj() {}
    virtual void AnimateObj() {
        AdvanceObjAnim(this);
    }
    virtual void DrawObj();
    /* 0x04 */ s32 mX;
    /* 0x08 */ s32 mY;
    /* 0x0c */ u32 mVelocityX;
    /* 0x10 */ u32 mVelocityY;
    /* 0x14 */ u32 mAccelerationX;
    /* 0x18 */ u32 mAccelerationY;
    /* 0x1c */ ObjDescEntry *mDesc;
    /* 0x20 */ CharsVramRef *mCharsVram;
    /* 0x24 */ PaletteVramRef *mPaletteVram;
    /* 0x28 */ u16 mFlags;
    /* 0x2a */ signed char mUploadedCellIndex;
    /* 0x2b */ signed char mMatrixIndex;
    /* 0x2c */ signed char mPriority;
    /* 0x2d */ signed char mPaletteOffset;
    /* 0x2e */ u8 mAttr0Mode;
    /* 0x2f */ u8 pad_2f;
    /* 0x30 */ s32 mAttrBits;
    /* 0x34 */ AnimPlayer mAnim;
    /* 0x44 */ Obj *mNext;
    /* 0x48 */ Obj *mPrev;
};

void RewindObjAnim(Obj *obj);
void ResetObj(Obj *obj);
