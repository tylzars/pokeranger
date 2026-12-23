#pragma once

#include "types.h"
#include "vram_bank_assign_reset_and_disable.h"
#include "background_sprite_and_palette_loading.h"

typedef struct TextureBlockLayout {
    /* 00 */ u16 mFirstBlock;
    /* 02 */ u16 mSecondBlock;
    /* 04 */ u16 mFirstSize;
} TextureBlockLayout;

#ifdef __cplusplus
extern "C" {
#endif

void EndLoadClearImage(void);
void GX_LoadClearImageDepth(const void *src, u32 size);
void GX_LoadClearImageColor(const void *src, u32 size);
void GX_BeginLoadClearImage(void);
void EndLoadTexPltt(void);
void LoadTexPltt(const void *src, u32 offset, u32 size);
void GX_BeginLoadTexPltt(void);
void LoadTexPlttToBank(s32 bankMask, const void *src, u32 offset, u32 size);
void GX_EndLoadTex(void);
void GX_LoadTex(const void *src, u32 offset, u32 size);
void GX_BeginLoadTex(void);
void LoadTexToBank(s32 bankMask, const void *src, u32 offset, u32 size);

#ifdef __cplusplus
}
#endif

extern const TextureBlockLayout gTextureBlockTable[16];
