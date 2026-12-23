#include "Graphics/shadow_mgr.h"
#include "Graphics/shadow_settings.h"
#include "Yakumono/yakumono_reactions.h"
#include "Menu/menu_screens.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "File/compressible_file_open.h"
#include "File/file_init_and_open.h"
#include "File/data_file_entry_get.h"
#include "File/data_file_load.h"
#include "Graphics/vram_upload.h"
#include "Runtime/array_cleanup.h"
#include "Runtime/array_construct.h"
#include "Runtime/array_new.h"
#include "Graphics/texture_vram.h"
#include "processor_copy_and_fill_loops.h"
#include "registers.h"
#include "Map/map_base_and_mgr_parts.h"
#include "File/compressible_file.h"

#pragma thumb off

u16 gLastShadowAlpha;
u16 gLastShadowTexture;
ShadowMgr *gShadowMgr;

#define SHADOW_TEX_FIRST_SPAN_S 1
#define SHADOW_TEX_FIRST_SPAN_T 2
Shadow *InitDefaultShadow(Shadow *shadow) {
    return InitShadow(shadow, 0);
}

ShadowMgr::ShadowMgr() {
    gShadowMgr = this;
    mHidden = 0;
    LoadShadowTextures(this);
    MI_CpuFill8(mShadowQueued, 0, SHADOW_COUNT);
    mShadows = (Shadow *) __cxa_vec_new(SHADOW_COUNT, sizeof(Shadow), 0, (void (*)(void *)) InitDefaultShadow, 0);
}

ShadowMgr::~ShadowMgr() {
    FreeBlock(mShadows);
    FreeBlock(mTextureFiles[3]);
    FreeBlock(mTextureFiles[2]);
    FreeBlock(mTextureFiles[1]);
    FreeBlock(mTextureFiles[0]);
    gShadowMgr = NULL;
}

void DrawQueuedShadows(ShadowMgr *mgr) {
    u32 i;
    for (i = 0; i < SHADOW_COUNT; i++) {
        if (mgr->mShadowQueued[i] == 1) {
            DrawShadowQuad(&mgr->mShadows[i]);
            mgr->mShadowQueued[i] = 0;
        }
    }
}

// Per axis, a flag picks which span of the texture the corners use: the first or the one after it.
void SetupShadowTexture(ShadowMgr *mgr, ShadowFile *file, s32 sizeClass) {
    ShadowHeader *header;
    TextureVram *texture;
    header = file->mHeader->mRef->mHeader;
    texture = &mgr->mTextures[sizeClass];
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

void LoadShadowTextures(ShadowMgr *mgr) {
    DataFile table;
    CompressibleFile file;
    void *data;
    ClearDataFile(&table);
    InitAndOpenFile(&file, "shadow_ss.dat");
    mgr->mTextureFiles[0] = AllocBlock(((GetFileDataSize(&file) >> 2) + 1) << 2);
    data = mgr->mTextureFiles[0];
    ReadFileData(&file, data, 0);
    DC_FlushRange(data, GetFileDataSize(&file));
    LoadDataFileData(&table, data, GetFileDataSize(&file));
    SetupShadowTexture(mgr, (ShadowFile *) GetDataFileEntry(&table, 0), SHADOW_SIZE_SS);
    OpenCompressibleFile(&file, "shadow_s.dat");
    mgr->mTextureFiles[1] = AllocBlock(((GetFileDataSize(&file) >> 2) + 1) << 2);
    data = mgr->mTextureFiles[1];
    ReadFileData(&file, data, 0);
    DC_FlushRange(data, GetFileDataSize(&file));
    LoadDataFileData(&table, data, GetFileDataSize(&file));
    SetupShadowTexture(mgr, (ShadowFile *) GetDataFileEntry(&table, 0), SHADOW_SIZE_S);
    OpenCompressibleFile(&file, "shadow_m.dat");
    mgr->mTextureFiles[2] = AllocBlock(((GetFileDataSize(&file) >> 2) + 1) << 2);
    data = mgr->mTextureFiles[2];
    ReadFileData(&file, data, 0);
    DC_FlushRange(data, GetFileDataSize(&file));
    LoadDataFileData(&table, data, GetFileDataSize(&file));
    SetupShadowTexture(mgr, (ShadowFile *) GetDataFileEntry(&table, 0), SHADOW_SIZE_M);
    OpenCompressibleFile(&file, "shadow_l.dat");
    mgr->mTextureFiles[3] = AllocBlock(((GetFileDataSize(&file) >> 2) + 1) << 2);
    data = mgr->mTextureFiles[3];
    ReadFileData(&file, data, 0);
    DC_FlushRange(data, GetFileDataSize(&file));
    LoadDataFileData(&table, data, GetFileDataSize(&file));
    SetupShadowTexture(mgr, (ShadowFile *) GetDataFileEntry(&table, 0), SHADOW_SIZE_L);
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

void SetupShadowDraw(ShadowMgr *mgr) {
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & ~0x3000) | 8;
    gLastShadowAlpha = 0xffff;
    gLastShadowTexture = 0xffff;
}
