#pragma once

#include "types.h"

typedef struct ExceptionRegisters {
    /* 00 */ u32 mCpsr;
    /* 04 */ u32 mRegisters[13];
    /* 38 */ u32 mSp;
    /* 3c */ u32 mLr;
    /* 40 */ u32 mPc;
    /* 44 */ u8 pad_44[0x20];
    /* 64 */ u32 mFirstStackWord;
    /* 68 */ u32 mUnk_68;
    /* 6c */ u32 mStackBit0;
    /* 70 */ u32 mPushedRegisters;
    /* 74 */ u32 mHandlerCpsr;
    /* 78 */ u32 mUnk_78;
    /* 7c */ u32 mSpsr;
} ExceptionRegisters;

struct ExceptionContext;

#ifdef __cplusplus
extern "C" {
#endif

void InitException(void);
void SetUserExceptionHandler(void (*handler)(struct ExceptionContext *), s32 arg);
extern void (*gUserExceptionHandler)(struct ExceptionContext *a);
extern void (*gDebugExceptionVector)(void);

#ifdef __cplusplus
}
#endif

extern s32 OSi_UserExceptionHandlerArg;
extern ExceptionRegisters OSi_ExContext;
