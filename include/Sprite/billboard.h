#pragma once

#include "types.h"
#include "Sprite/anim_player.h"
#include "Graphics/palette_blend.h"
#include "Graphics/zsort_and_polygon_attr.h"
#include "Graphics/vram_upload.h"

struct ObjDescPalette {
    /* 0x00 */ u16 *mColors;
    /* 0x04 */ u16 mSize;
};

struct TexturePieceSet {
    /* 0x00 */ TexturePiece *mPieces;
    /* 0x04 */ u16 mSize;
};

struct ObjStreamFrame;

struct ObjStreamFrameSet {
    /* 0x00 */ ObjStreamFrame *mFrames;
    /* 0x04 */ u16 mSize;
};

struct ObjDescEntry {
    /* 0x00 */ AnimList *mAnimList;
    /* 0x04 */ ObjStreamFrameSet *mCells;
    /* 0x08 */ TexturePieceSet *mTextures;
    /* 0x0c */ ObjDescPalette *mPalette;
};

// Billboard::mDrawFlags
#define BILLBOARD_FLAG_HIDDEN 1
#define BILLBOARD_FLAG_CLIPPED 2
#define BILLBOARD_FLAG_REVERSE_PARTS 4
#define BILLBOARD_FLAG_STREAM_CHARS 0x10
#define BILLBOARD_FLAG_CHARS_DIRTY 0x40
#define BILLBOARD_FLAG_ANIM_ADVANCED 0x80
#define BILLBOARD_FLAG_PALETTE_DIRTY 0x100
#define BILLBOARD_FLAG_HIDDEN_AS_OTHER 0x200
struct Billboard : public ZSort {
    Billboard();
    Billboard(ObjDescEntry *data);
    virtual void Draw();
    inline virtual Vec3 *GetPosition();
    inline virtual ~Billboard();

    /* 0x030 */ ObjDescEntry *mObjDesc;
    /* 0x034 */ TexturePiece *mTexturePieces;
    /* 0x038 */ ObjStreamFrame *mCells;
    /* 0x03c */ TextureVram mTexture;
    /* 0x048 */ s32 mPaletteOverride;
    /* 0x04c */ Vec3 mBillboardPos;
    /* 0x058 */ u32 mOffsetVelocityX;
    /* 0x05c */ u32 mOffsetVelocityY;
    /* 0x060 */ u32 mOffsetVelocityZ;
    /* 0x064 */ u32 mOffsetAccelerationX;
    /* 0x068 */ u32 mOffsetAccelerationY;
    /* 0x06c */ u32 mOffsetAccelerationZ;
    /* 0x070 */ Vec3 mScale;
    /* 0x07c */ s16 mPivotX;
    /* 0x07e */ s16 mPivotY;
    /* 0x080 */ s16 mAngle;
    /* 0x082 */ s16 mClipHeight;
    /* 0x084 */ u16 mDrawFlags;
    /* 0x086 */ u8 mLoadedCell;
    /* 0x087 */ u8 mPaletteRow;
    /* 0x088 */ u16 mColor;
    /* 0x08a */ u8 pad_08a[0x2];
    /* 0x08c */ PaletteBlend mPaletteBlend;
    /* 0x2a0 */ AnimPlayer mAnim;
};

void ResetBillboardAnim(Billboard *billboard);
void RestartBillboardAnim(Billboard *billboard);

inline void *operator new(unsigned long, void *place) {
    return place;
}

inline void *operator new[](unsigned long, void *place) {
    return place;
}

struct BillboardPool {
    BillboardPool();
    ~BillboardPool();

    /* 0x00 */ u32 mUsedMask[2];
    /* 0x08 */ Billboard mBillboards[32];
};

Billboard *AllocBillboard(BillboardPool *pool);

// Returns a billboard's slot to the pool and destroys the billboard.
void FreeBillboard(BillboardPool *pool, Billboard *billboard);

void SetBillboardDescAndRestart(Billboard &billboard, ObjDescEntry *desc);

Billboard *CreateBillboard(BillboardPool *pool, ObjDescEntry *data);

void InitBillboard(Billboard *billboard);

struct Billboard;

TextureVram *GetBillboardTexture(Billboard &billboard);

void SetBillboardColor(Billboard &billboard, u16 color);

u16 GetBillboardColor(Billboard &billboard);

// Applies the palette blend after an animation step has asked for it.
s32 UpdateBillboardPalette(Billboard *billboard);

void ResetBillboardColors(Billboard *billboard);
void SetBillboardPosition(Billboard &billboard, const Vec3 &position);

void SetBillboardDesc(Billboard *billboard, ObjDescEntry *desc);

struct BillboardPool;
extern BillboardPool *gBillboardPool;
