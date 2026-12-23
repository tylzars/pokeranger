#pragma once

#include "types.h"

typedef void (*MIDmaCallback)(void *arg);

#ifdef __cplusplus
extern "C" {
#endif

void EndLoadOBJExtPlttSub(void);
void GXS_LoadOBJExtPltt(const void *src, u32 offset, u32 size);
void BeginLoadOBJExtPltt(void);
void EndLoadBGExtPltt(void);
void GXS_LoadBGExtPltt(const void *src, u32 offset, u32 size);
void BeginLoadBGExtPltt(void);
void EndLoadOBJExtPltt(void);
void LoadOBJExtPltt(const void *src, u32 offset, u32 size);
void GX_BeginLoadOBJExtPltt(void);
void GX_EndLoadBGExtPltt(void);
void GX_LoadBGExtPltt(const void *src, u32 offset, u32 size);
void GX_BeginLoadBGExtPltt(void);
void LoadBG3CharSub(const void *src, u32 offset, u32 size);
void LoadBG3Char(const void *src, u32 offset, u32 size);
void LoadBG2CharSub(const void *src, u32 offset, u32 size);
void LoadBG2Char(const void *src, u32 offset, u32 size);
void LoadBG1CharSub(const void *src, u32 offset, u32 size);
void LoadBG1Char(const void *src, u32 offset, u32 size);
void LoadBG0CharSub(const void *src, u32 offset, u32 size);
void LoadBG0Char(const void *src, u32 offset, u32 size);
void LoadBG3ScrSub(const void *src, u32 offset, u32 size);
void LoadBG3Scr(const void *src, u32 offset, u32 size);
void LoadBG2ScrSub(const void *src, u32 offset, u32 size);
void LoadBG2Scr(const void *src, u32 offset, u32 size);
void LoadBG1ScrSub(const void *src, u32 offset, u32 size);
void LoadBG1Scr(const void *src, u32 offset, u32 size);
void LoadBG0ScrSub(const void *src, u32 offset, u32 size);
void LoadBG0Scr(const void *src, u32 offset, u32 size);
void GXS_LoadOBJ(const void *src, u32 offset, u32 size);
void GX_LoadOBJ(const void *src, u32 offset, u32 size);
void GXS_LoadOAM(const void *src, u32 offset, u32 size);
void GX_LoadOAM(const void *src, u32 offset, u32 size);
void GXS_LoadOBJPltt(const void *src, u32 offset, u32 size);
void GX_LoadOBJPltt(const void *src, u32 offset, u32 size);
void GXS_LoadBGPltt(const void *src, u32 offset, u32 size);
void GX_LoadBGPltt(const void *src, u32 offset, u32 size);

#ifdef __cplusplus
}
#endif
