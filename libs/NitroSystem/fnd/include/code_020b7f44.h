#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern void *(*gSignatureAlloc)(u32);
extern void (*gSignatureFree)(void *);

void SetSignatureWorkAllocator(void *(*alloc)(u32), void (*free)(void *));
void FreeSignatureMemory(void *a);
void *AllocSignatureMemory(u32 a);
s32 DoesSignatureMatchData(u8 *data, s32 size, u8 *signature, const u8 *key);
s32 DoesSignatureMatchDigest(u8 *a, u8 *b, const u8 *c);
s32 FindSignatureDigest(u8 *a, u32 b, u8 **c, u32 *d, u8 **e, u32 *f);
s32 FindSignaturePayload(u8 *a, u32 b, u8 **c, u32 *d);
s32 ReadTagAndLength(u8 **a, u32 *b, s32 c, u32 *d);
s32 ComputeModPowFromBytes(u8 *a, s32 b, u8 *c, s32 d, const u8 *e, s32 f, u32 g);

#ifdef __cplusplus
}
#endif
