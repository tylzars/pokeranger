#include "Effect/effect_base.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Sprite/anim_player_construct.h"
#include "Sprite/billboard_init.h"
#include "Graphics/palette_blend_construct.h"
#include "Graphics/texture_vram.h"
#include "File/cached_data_file_ref_release.h"
#include "File/data_file_cache_instance.h"
#include "File/cached_data_file.h"
#include "File/data_file_cache.h"
#include "File/cached_data_file_ref_ctor.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "types.h"
#include "Sprite/anim_command_runner.h"
#include "Sprite/character_and_billboard.h"
#include "Sprite/billboard_and_telop.h"
#include "Effect/polygon_effect_remove.h"
#include "Effect/polygon_effect_mgr.h"
#include "registers.h"
#include "Message/text_printer.h"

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
    reg_G3_POLYGON_ATTR = (polygonId << 24) | 0xc0 | (alpha << 16);
}

void DrawEffectBase(EffectBase *effect) {
    if (effect->mAlpha != 0) {
        reg_G3_DIF_AMB = 0x7fffffff;
        reg_G3_SPE_EMI = 0x7fff;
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
