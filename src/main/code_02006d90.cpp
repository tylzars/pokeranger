#include "main/code_02006d90.h"
#include "main/code_0200710c.h"
#include "main/code_020b5bec.h"
#include "main/code_020070c8.h"
#include "main/code_02007048.h"
#include "main/code_02007010.h"
#include "main/code_02006fd0.h"
#include "itcm/code_01ff8a34.h"
#include "main/code_02006fc8.h"
#include "main/code_02006fc0.h"
#include "main/code_02006fb8.h"
#include "main/code_02006f38.h"
#include "main/code_02006e80.h"
#include "main/code_02007574.h"
#include "main/code_02002274.h"
#include "main/code_020b62ac.h"
#include "main/code_02006e10.h"
#include "main/code_02006dbc.h"

#pragma thumb off

void SetBillboardData(Billboard *billboard, ObjDescEntry *data) {
    billboard->mData = data;
    billboard->mTexturePieces = billboard->mData->mTextures->mPieces;
    billboard->mCells = billboard->mData->mCells->mFrames;
    billboard->mDrawFlags |= BILLBOARD_FLAG_CHARS_DIRTY;
    billboard->mDrawFlags &= ~BILLBOARD_FLAG_ANIM_ADVANCED;
    if ((billboard->mDrawFlags & BILLBOARD_FLAG_STREAM_CHARS) == 0) {
        TexturePieceSet *texture = billboard->mData->mTextures;
        UploadVramTexture(&billboard->mTexture, 3, billboard->mTexturePieces->mData, texture->mSize, texture->mPieces,
                          0);
    }
    UploadVramPalette(&billboard->mTexture, billboard->mData->mPalette->mColors, billboard->mData->mPalette->mSize);
}

void SetBillboardDataAndRestart(Billboard &billboard, ObjDescEntry *data) {
    SetBillboardData(&billboard, data);
    billboard.mAnim.ResetPlayback();
    billboard.mOffsetVelocityZ = 0;
    billboard.mOffsetVelocityY = billboard.mOffsetVelocityZ;
    billboard.mOffsetVelocityX = billboard.mOffsetVelocityY;
    billboard.mOffsetAccelerationZ = 0;
    billboard.mOffsetAccelerationY = billboard.mOffsetAccelerationZ;
    billboard.mOffsetAccelerationX = billboard.mOffsetAccelerationY;
}

void RestartBillboardAnim(Billboard *billboard) {
    billboard->mAnim.Rewind();
    billboard->mOffsetVelocityX = billboard->mOffsetVelocityY = billboard->mOffsetVelocityZ = 0;
    billboard->mOffsetAccelerationX = billboard->mOffsetAccelerationY = billboard->mOffsetAccelerationZ = 0;
}

void ResetBillboardAnim(Billboard *billboard) {
    billboard->mAnim.ResetToDefaults();
    billboard->mOffsetVelocityX = billboard->mOffsetVelocityY = billboard->mOffsetVelocityZ = 0;
    billboard->mOffsetAccelerationX = billboard->mOffsetAccelerationY = billboard->mOffsetAccelerationZ = 0;
}

void SetBillboardPosition(Billboard &billboard, const Vec3 &position) {
    billboard.mBillboardPos.x = position.x;
    billboard.mBillboardPos.y = position.y;
    billboard.mBillboardPos.z = position.z;
}

void ResetBillboardColors(Billboard *billboard) {
    billboard->mColor = 0x7fff;
    ResetPaletteBlend(&billboard->mPaletteBlend);
}

s32 UpdateBillboardPalette(Billboard *billboard) {
    s32 result;
    if ((*(const u16 *) &billboard->mDrawFlags & BILLBOARD_FLAG_PALETTE_DIRTY) > 0) {
        billboard->mDrawFlags &= ~BILLBOARD_FLAG_PALETTE_DIRTY;
        result = BlendBillboardPalette(&billboard->mPaletteBlend, billboard->mData);
    } else {
        result = 0;
    }
    return result;
}

void SetBillboardColor(Billboard &billboard, u16 color) {
    billboard.mColor = color;
}

u16 GetBillboardColor(Billboard &billboard) {
    return billboard.mColor;
}

TextureVram *GetBillboardTexture(Billboard &billboard) {
    return &billboard.mTexture;
}

void InitBillboard(Billboard *billboard) {
    billboard->mPaletteRow = 0;
    billboard->mPaletteOverride = 0;
    billboard->mData = NULL;
    billboard->mTexturePieces = NULL;
    billboard->mCells = NULL;
    billboard->mBillboardPos.z = 0;
    billboard->mBillboardPos.y = billboard->mBillboardPos.z;
    billboard->mBillboardPos.x = billboard->mBillboardPos.y;
    billboard->mAngle = 0;
    billboard->mPivotY = 0;
    billboard->mPivotX = billboard->mPivotY;
    billboard->mDrawFlags = BILLBOARD_FLAG_REVERSE_PARTS;
    billboard->mLoadedCell = 0xff;
    billboard->mClipHeight = 0;
    billboard->mScale.z = 0x1000;
    billboard->mScale.y = billboard->mScale.z;
    billboard->mScale.x = billboard->mScale.y;
    RestartBillboardAnim(billboard);
    ResetBillboardColors(billboard);
}

#pragma thumb on

BillboardPool *gBillboardPool;

#pragma thumb off

inline Billboard::Billboard() {
    InitBillboard(this);
}

Billboard *AllocBillboard(BillboardPool *pool) {
    s32 i = 0;
    s32 slot;
    u32 bits;
    Billboard *billboard;
    while (i < 2) {
        if (pool->mUsedMask[i] != -1) {
            break;
        }
        i++;
    }
    slot = i * 32;
    bits = pool->mUsedMask[i];
    while ((bits & 1) != 0) {
        bits >>= 1;
        slot++;
    }
    pool->mUsedMask[slot >> 5] |= 1 << (slot % 32);
    billboard = new (&pool->mBillboards[slot]) Billboard;
    return billboard;
}

inline Billboard::Billboard(ObjDescEntry *data) {
    InitBillboard(this);
    SetBillboardDataAndRestart(*this, data);
}

Billboard *CreateBillboard(BillboardPool *pool, ObjDescEntry *data) {
    Billboard *billboard = AllocBillboard(pool);
    if (billboard != NULL) {
        new (billboard) Billboard(data);
        return billboard;
    }
    return NULL;
}

void FreeBillboard(BillboardPool *pool, Billboard *billboard) {
    s32 slot;
    s32 word;

    if (billboard == NULL) {
        return;
    }
    slot = billboard - pool->mBillboards;
    word = slot >> 5;
    pool->mUsedMask[word] &= ~(1 << (slot % 32));
    billboard->~Billboard();
}

#pragma thumb on

inline Billboard::~Billboard() {}

static void DestructBillboard(Billboard *billboard) {
    billboard->~Billboard();
}

inline Vec3 *Billboard::GetPosition() {
    return &mBillboardPos;
}

static Vec3 *GetBillboardVec(Billboard *billboard) {
    return billboard->GetPosition();
}
