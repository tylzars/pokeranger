#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern void *(*data_020f5010)(u32);
extern void (*data_020f5014)(void *);

void func_020b7f44(void *(*a)(u32), void (*b)(void *));
void func_020b7f60(void *a);
void *func_020b7fa8(u32 a);
s32 func_020b7ff0(u8 *a, s32 b, u8 *c, const u8 *d);
s32 func_020b8034(u8 *a, u8 *b, const u8 *c);
s32 func_020b8134(u8 *a, u32 b, u8 **c, u32 *d, u8 **e, u32 *f);
s32 func_020b82d8(u8 *a, u32 b, u8 **c, u32 *d);
s32 func_020b839c(u8 **a, u32 *b, s32 c, u32 *d);
s32 func_020b8470(u8 *a, s32 b, u8 *c, s32 d, const u8 *e, s32 f, u32 g);

#ifdef __cplusplus
}
#endif
