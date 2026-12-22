#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

void func_020c52ec(void);

#ifdef __cplusplus
}
#endif

#include "code_020c2910.h"
#include "code_020c4468.h"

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

void func_020c54f0(void);
void func_020c5548(const void *src, u32 offset, u32 size);

#ifdef __cplusplus
}
#endif
extern s32 sTexPltt;
extern u32 gTexturePaletteLoadBankMask;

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

void func_020c5604(s32 a, const void *b, u32 c, u32 d);

#ifdef __cplusplus
}
#endif

typedef struct Unk020c5678 {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
} Unk020c5678;

#ifdef __cplusplus
extern "C" {
#endif

void GX_EndLoadTex(void);
void GX_LoadTex(const void *src, u32 offset, u32 size);
void GX_BeginLoadTex(void);

#ifdef __cplusplus
}
#endif
