#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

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

#ifdef __cplusplus
}
#endif
