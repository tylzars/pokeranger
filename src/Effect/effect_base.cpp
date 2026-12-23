#include "Effect/effect_base.h"
#include "Sprite/billboard_draw.h"

#pragma thumb off

inline Billboard::Billboard() {
    InitBillboard(this);
}

inline Billboard::~Billboard() {}

EffectBase::EffectBase(char *path) {
    InitEffectBase(this);
    LoadEffectBaseFile(this, path);
}

EffectBase::EffectBase(u32 size, s32 flags) {
    InitEffectBase(this);
    mDataFileRef = new CachedDataFileRef(size, flags);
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
        BOOL flagSet = file != NULL && (file->mFlags & DATA_FILE_RELOAD_IN_PLACE) != 0;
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
    effect->mDataFileRef = new CachedDataFileRef(path);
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

static inline void SetEffectPolygonAttr(EnumInt polygonId, EnumInt alpha) {
    reg_G3_POLYGON_ATTR = POLYGON_ID(polygonId) | POLYGON_FACES(3) | POLYGON_ALPHA(alpha);
}

void DrawEffectBase(EffectBase *effect) {
    if (effect->mAlpha != 0) {
        reg_G3_DIF_AMB = PACK_HALFWORDS(0x8000 | COLOR15_WHITE, COLOR15_WHITE);
        reg_G3_SPE_EMI = PACK_HALFWORDS(COLOR15_WHITE, 0);
        SetEffectPolygonAttr((EnumInt) effect->mPolygonId, (EnumInt) effect->mAlpha);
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
