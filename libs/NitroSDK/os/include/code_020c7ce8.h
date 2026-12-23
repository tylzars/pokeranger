#pragma once

#include "types.h"

struct Unk020f6c14;

typedef struct UnkExContext {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u32 mUnk_04[13];
    /* 38 */ u32 mUnk_38;
    /* 3c */ u32 mUnk_3c;
    /* 40 */ u32 mUnk_40;
    /* 44 */ u8 mUnk_44[0x20];
    /* 64 */ u32 mUnk_64;
    /* 68 */ u32 mUnk_68;
    /* 6c */ u32 mUnk_6c;
    /* 70 */ u32 mUnk_70;
    /* 74 */ u32 mUnk_74;
    /* 78 */ u32 mUnk_78;
    /* 7c */ u32 mUnk_7c;
} UnkExContext;

struct ExceptionContext;
#ifdef __cplusplus
extern "C" {
#endif

void InitException(void);
void SetUserExceptionHandler(void (*a)(struct ExceptionContext *), s32 b);

#ifdef __cplusplus
}
#endif

extern void (*gUserExceptionHandler)(struct ExceptionContext *a);
extern s32 OSi_UserExceptionHandlerArg;
extern struct Unk020f6c14 *gDebugExceptionVector;
extern UnkExContext OSi_ExContext;
