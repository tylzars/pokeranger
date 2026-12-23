#include "main/code_020904dc.h"
#include "main/code_02090a0c.h"
#include "main/code_02091280.h"
#include "main/code_0206fd84.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b5148.h"
#include "main/code_020b5bec.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_020dac8c.h"
#include "main/code_020b62ac.h"
#include "cpu_copy_fill_2.h"
#include "registers.h"
#include "main/code_02048acc.h"
#include "main/code_020b44a0.h"

#pragma thumb off

u16 gLastShadowAlpha;
u16 gLastShadowTexture;
Unk020f4730 *gShadowMgr;

#define SHADOW_TEX_FIRST_SPAN_S 1
#define SHADOW_TEX_FIRST_SPAN_T 2
Shadow *InitDefaultShadow(Shadow *shadow) {
    return InitShadow(shadow, 0);
}

ShadowMgr::ShadowMgr() {
    __cxa_vec_ctor((u8 *) mUnk_04, 4, 12, (void (*)(void *)) ConstructTextureVram,
                   (void (*)(void *)) DestructTextureVram);
    gShadowMgr = this;
    mHidden = 0;
    LoadShadowTextures(this);
    MI_CpuFill8(mUnk_98, 0, SHADOW_COUNT);
    mUnk_94 = (Shadow *) __cxa_vec_new(SHADOW_COUNT, sizeof(Shadow), 0, (void (*)(void *)) InitDefaultShadow, 0);
}

ShadowMgr::~ShadowMgr() {
    FreeBlock(mUnk_94);
    FreeBlock(mUnk_84[3]);
    FreeBlock(mUnk_84[2]);
    FreeBlock(mUnk_84[1]);
    FreeBlock(mUnk_84[0]);
    gShadowMgr = NULL;
    __cxa_vec_cleanup((u8 *) mUnk_04, 4, 12, (void (*)(void *)) DestructTextureVram);
}

void DrawQueuedShadows(Unk020f4730 *mgr) {
    u32 i;
    for (i = 0; i < SHADOW_COUNT; i++) {
        if (mgr->mUnk_98[i] == 1) {
            DrawShadowQuad(&mgr->mUnk_94[i]);
            mgr->mUnk_98[i] = 0;
        }
    }
}

void SetupShadowTexture(Unk020f4730 *mgr, ShadowFile *file, s32 sizeClass) {
    ShadowHeader *header;
    Unk020b63a0 *texture;
    header = file->mHeader->mRef->mHeader;
    texture = &mgr->mUnk_04[sizeClass];
    UploadVramTexture(texture, 3, file->mImage->mData->mData, file->mImage->mByteCount, file->mImage->mData, 0);
    UploadVramPalette(texture, file->mPalette->mData, file->mPalette->mByteCount);
    mgr->mSizeClasses[sizeClass].mOffsetX = header->mOffsetX;
    mgr->mSizeClasses[sizeClass].mOffsetY = header->mOffsetY;
    mgr->mSizeClasses[sizeClass].mSizeShiftS = header->mSizeShiftS;
    mgr->mSizeClasses[sizeClass].mSizeShiftT = header->mSizeShiftT;
    mgr->mSizeClasses[sizeClass].mTexRight = (8 << header->mSizeShiftS << 12) - 0x800;
    mgr->mSizeClasses[sizeClass].mTexBottom = (8 << header->mSizeShiftT << 12) - 0x800;
    if ((header->mFlags & SHADOW_TEX_FIRST_SPAN_S) != 0) {
        mgr->mSizeClasses[sizeClass].mTexLeft = -0x800;
    } else {
        mgr->mSizeClasses[sizeClass].mTexLeft = mgr->mSizeClasses[sizeClass].mTexRight;
        mgr->mSizeClasses[sizeClass].mTexRight = mgr->mSizeClasses[sizeClass].mTexRight << 1;
    }
    if ((header->mFlags & SHADOW_TEX_FIRST_SPAN_T) != 0) {
        mgr->mSizeClasses[sizeClass].mTexTop = -0x800;
    } else {
        mgr->mSizeClasses[sizeClass].mTexTop = mgr->mSizeClasses[sizeClass].mTexBottom;
        mgr->mSizeClasses[sizeClass].mTexBottom = mgr->mSizeClasses[sizeClass].mTexBottom << 1;
    }
}

static inline s32 IsShadowFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? 1 : 0;
}

void LoadShadowTextures(Unk020f4730 *mgr) {
    DataFile table;
    CompressibleFile file;
    void *data;
    ClearDataFile(&table);
    InitAndOpenFile(&file, "shadow_ss.dat");
    mgr->mUnk_84[0] = AllocBlock(((GetFileDataSize(&file) >> 2) + 1) << 2);
    data = mgr->mUnk_84[0];
    ReadFileData(&file, data, 0);
    DC_FlushRange(data, GetFileDataSize(&file));
    LoadDataFileData(&table, data, GetFileDataSize(&file));
    SetupShadowTexture(mgr, (ShadowFile *) GetDataFileEntry(&table, 0), SHADOW_SIZE_SS);
    OpenCompressibleFile(&file, "shadow_s.dat");
    mgr->mUnk_84[1] = AllocBlock(((GetFileDataSize(&file) >> 2) + 1) << 2);
    data = mgr->mUnk_84[1];
    ReadFileData(&file, data, 0);
    DC_FlushRange(data, GetFileDataSize(&file));
    LoadDataFileData(&table, data, GetFileDataSize(&file));
    SetupShadowTexture(mgr, (ShadowFile *) GetDataFileEntry(&table, 0), SHADOW_SIZE_S);
    OpenCompressibleFile(&file, "shadow_m.dat");
    mgr->mUnk_84[2] = AllocBlock(((GetFileDataSize(&file) >> 2) + 1) << 2);
    data = mgr->mUnk_84[2];
    ReadFileData(&file, data, 0);
    DC_FlushRange(data, GetFileDataSize(&file));
    LoadDataFileData(&table, data, GetFileDataSize(&file));
    SetupShadowTexture(mgr, (ShadowFile *) GetDataFileEntry(&table, 0), SHADOW_SIZE_M);
    OpenCompressibleFile(&file, "shadow_l.dat");
    mgr->mUnk_84[3] = AllocBlock(((GetFileDataSize(&file) >> 2) + 1) << 2);
    data = mgr->mUnk_84[3];
    ReadFileData(&file, data, 0);
    DC_FlushRange(data, GetFileDataSize(&file));
    LoadDataFileData(&table, data, GetFileDataSize(&file));
    SetupShadowTexture(mgr, (ShadowFile *) GetDataFileEntry(&table, 0), SHADOW_SIZE_L);
    if (IsShadowFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void SetupShadowDraw(Unk020f4730 *mgr) {
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & ~0x3000) | 8;
    gLastShadowAlpha = 0xffff;
    gLastShadowTexture = 0xffff;
}
