#include "main/code_02066774.h"
#include "main/code_02066e28.h"
#include "main/code_02002274.h"
#include "main/code_02006f38.h"
#include "main/code_02007574.h"
#include "main/code_020b62ac.h"
#include "main/code_02064440.h"
#include "main/code_02064494.h"
#include "main/code_020646b4.h"
#include "main/code_02064420.h"
#include "main/code_0206445c.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_01ff8000.h"
#include "main/code_02063c04.h"
#include "main/code_02067d10.h"
#include "main/code_02067a20.h"
#include "registers.h"
#include "main/code_02096248.h"

#pragma thumb off

inline Billboard::Billboard() {
    ConstructTextureVram(&mTexture);
    InitPaletteBlend(&mPaletteBlend);
    InitAnimPlayer(&mAnim);
    InitBillboard(this);
}

inline Billboard::~Billboard() {
    DestructTextureVram(&mPaletteBlend);
    DestructTextureVram(&mTexture);
}

EffectBase::EffectBase(char *path) {
    InitEffectBase(this);
    LoadEffectBaseFile(this, path);
}

EffectBase::EffectBase(u32 size, s32 flags) {
    InitEffectBase(this);
    CachedDataFileRef *dataFileRef = (CachedDataFileRef *) ::operator new(4);
    if (dataFileRef != NULL) {
        dataFileRef = CreateEmptyDataFileRef(dataFileRef, size, flags);
    }
    mDataFileRef = dataFileRef;
}

EffectBase::EffectBase() {
    InitEffectBase(this);
}

EffectBase::~EffectBase() {
    CachedDataFileRef *dataFileRef = mDataFileRef;
    if (dataFileRef != NULL) {
        if (dataFileRef != NULL) {
            ReleaseDataFileRef(dataFileRef);
            ::operator delete(dataFileRef);
        }
    }
}

void LoadEffectBaseFile(EffectBase *effect, char *path) {
    CachedDataFileRef *ref = effect->mDataFileRef;
    if (ref != NULL) {
        CachedDataFile *file = ref->mFile;
        GetDataFileCache();
        BOOL flagSet = file != NULL && (file->mFlags & 1) != 0;
        if (flagSet != FALSE) {
            CachedDataFile *reloadFile = effect->mDataFileRef->mFile;
            GetDataFileCache();
            if (reloadFile == NULL) {
                return;
            }
            ReloadDataFile(reloadFile, path);
            return;
        }
        CachedDataFileRef *oldRef = effect->mDataFileRef;
        if (oldRef != NULL) {
            ReleaseDataFileRef(oldRef);
            ::operator delete(oldRef);
        }
    }
    CachedDataFileRef *newRef = (CachedDataFileRef *) ::operator new(4);
    if (newRef != NULL) {
        newRef = LoadDataFileRef(newRef, path);
    }
    effect->mDataFileRef = newRef;
}

ObjDescEntry *FindEffectBaseEntry(EffectBase *effect, char *name) {
    return (ObjDescEntry *) FindDataFileRefEntry(effect->mDataFileRef, name);
}

ObjDescEntry *GetEffectBaseEntry(EffectBase *effect, s32 index) {
    return (ObjDescEntry *) GetDataFileRefEntryByIndex(effect->mDataFileRef, index);
}

void AdvanceEffectBase(EffectBase *effect) {
    if (effect->mAlpha != 0) {
        AdvanceBillboardAnim(effect);
    }
}

enum Unk020669e0A {};

static inline void SetEffectPolygonAttr(Unk020669e0A polygonId, Unk020669e0A alpha) {
    reg_G3_POLYGON_ATTR = (polygonId << 24) | 0xc0 | (alpha << 16);
}

void DrawEffectBase(EffectBase *effect) {
    if (effect->mAlpha != 0) {
        reg_G3_DIF_AMB = 0x7fffffff;
        reg_G3_SPE_EMI = 0x7fff;
        SetEffectPolygonAttr((Unk020669e0A) effect->mPolygonId, (Unk020669e0A) effect->mAlpha);
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & ~0x3000) | 8;
        effect->Draw();
    }
}

void SetEffectBasePolygonId(EffectBase *effect, s32 polygonId) {
    effect->mPolygonId = polygonId;
}

void SetEffectBaseAlpha(EffectBase *effect, s32 alpha) {
    effect->mAlpha = alpha;
}

s8 GetEffectBasePolygonId(EffectBase *effect) {
    return effect->mPolygonId;
}

u8 GetEffectBaseAlpha(EffectBase *effect) {
    return effect->mAlpha;
}

void InitEffectBase(EffectBase *effect) {
    effect->mDataFileRef = NULL;
    effect->mAlpha = 30;
    effect->mPolygonId = 0;
}

void GetMainBg0Offset(u32 *outX, u32 *outY) {
    *outX = reg_G2_BG0OFS & 0x1ff;
    *outY = (reg_G2_BG0OFS & 0x1ff0000) >> 16;
}

void GetMainBg1Offset(u32 *outX, u32 *outY) {
    *outX = reg_G2_BG1OFS & 0x1ff;
    *outY = (reg_G2_BG1OFS & 0x1ff0000) >> 16;
}

void GetMainBg2Offset(u32 *outX, u32 *outY) {
    *outX = reg_G2_BG2OFS & 0x1ff;
    *outY = (reg_G2_BG2OFS & 0x1ff0000) >> 16;
}

void GetMainBg3Offset(u32 *outX, u32 *outY) {
    *outX = reg_G2_BG3OFS & 0x1ff;
    *outY = (reg_G2_BG3OFS & 0x1ff0000) >> 16;
}

void GetSubBg0Offset(u32 *outX, u32 *outY) {
    *outX = reg_G2S_DB_BG0OFS & 0x1ff;
    *outY = (reg_G2S_DB_BG0OFS & 0x1ff0000) >> 16;
}

void GetSubBg1Offset(u32 *outX, u32 *outY) {
    *outX = reg_G2S_DB_BG1OFS & 0x1ff;
    *outY = (reg_G2S_DB_BG1OFS & 0x1ff0000) >> 16;
}

void GetSubBg2Offset(u32 *outX, u32 *outY) {
    *outX = reg_G2S_DB_BG2OFS & 0x1ff;
    *outY = (reg_G2S_DB_BG2OFS & 0x1ff0000) >> 16;
}

void GetSubBg3Offset(u32 *outX, u32 *outY) {
    *outX = reg_G2S_DB_BG3OFS & 0x1ff;
    *outY = (reg_G2S_DB_BG3OFS & 0x1ff0000) >> 16;
}

s32 GetMainBgMode() {
    return reg_GX_DISPCNT & 7;
}
