#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

void EndLoadOBJExtPlttSub(void);

#ifdef __cplusplus
}
#endif

typedef void (*MIDmaCallback)(void *arg);

#ifdef __cplusplus
extern "C" {
#endif

void GXS_LoadOBJExtPltt(const void *src, u32 offset, u32 size);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void BeginLoadOBJExtPltt(void);
void EndLoadBGExtPltt(void);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void GXS_LoadBGExtPltt(const void *src, u32 offset, u32 size);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void BeginLoadBGExtPltt(void);
void EndLoadOBJExtPltt(void);
void LoadOBJExtPltt(const void *src, u32 offset, u32 size);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void GX_BeginLoadOBJExtPltt(void);
void GX_EndLoadBGExtPltt(void);
void GX_LoadBGExtPltt(const void *src, u32 offset, u32 size);
void GX_BeginLoadBGExtPltt(void);

#ifdef __cplusplus
}
#endif
