#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern void *(*gSignatureAlloc)(u32);
extern void (*gSignatureFree)(void *);

void SetSignatureWorkAllocator(void *(*alloc)(u32), void (*free)(void *));
void FreeSignatureMemory(void *block);
void *AllocSignatureMemory(u32 size);
s32 DoesSignatureMatchData(u8 *data, s32 size, u8 *signature, const u8 *key);
s32 DoesSignatureMatchDigest(u8 *expected, u8 *signature, const u8 *key);
s32 FindSignatureDigest(u8 *data, u32 size, u8 **objectId, u32 *objectIdSize, u8 **digest, u32 *digestSize);
s32 FindSignaturePayload(u8 *block, u32 blockSize, u8 **payload, u32 *payloadSize);
s32 ReadTagAndLength(u8 **cursor, u32 *remaining, s32 tag, u32 *length);
s32 ComputeModPowFromBytes(u8 *out, s32 outSize, u8 *input, s32 inputSize, const u8 *modulus, s32 modulusSize,
                           u32 exponent);

#ifdef __cplusplus
}
#endif
