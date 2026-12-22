#pragma once

#include "types.h"

extern u32 data_020f6904;
extern u32 data_020f68ec;

#ifdef __cplusplus
extern "C" {
#endif

void func_020c4468(void);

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

void func_020c4528(void);
void func_020c454c(void);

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

void func_020c460c(void);
void func_020c4630(void);
void func_020c4688(const void *a, u32 b, u32 c);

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
