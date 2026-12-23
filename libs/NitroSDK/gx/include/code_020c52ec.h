#pragma once

#include "types.h"
#include "code_020c2910.h"
#include "code_020c4468.h"

#ifdef __cplusplus
extern "C" {
#endif

void EndLoadClearImage(void);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void GX_LoadClearImageDepth(const void *src, u32 size);
void GX_LoadClearImageColor(const void *src, u32 size);
void GX_BeginLoadClearImage(void);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void EndLoadTexPltt(void);
void LoadTexPltt(const void *src, u32 offset, u32 size);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void GX_BeginLoadTexPltt(void);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void LoadTexPlttToBank(s32 bankMask, const void *src, u32 offset, u32 size);

#ifdef __cplusplus
}
#endif

typedef struct TextureBlockLayout {
    /* 00 */ u16 mFirstBlock;
    /* 02 */ u16 mSecondBlock;
    /* 04 */ u16 mFirstSize;
} TextureBlockLayout;

extern const TextureBlockLayout gTextureBlockTable[16];

#ifdef __cplusplus
extern "C" {
#endif

void GX_EndLoadTex(void);
void GX_LoadTex(const void *src, u32 offset, u32 size);
void GX_BeginLoadTex(void);

#ifdef __cplusplus
}
#endif
