#pragma once

#include "types.h"
#include "main/code_02007048.h"

struct Unk020655e0B;

void func_02066cec(Unk020655e0B *a);

struct CachedDataFileRef;
struct Unk020f46b0;

s32 func_02066774();
void func_02066784(u32 *a, u32 *b);
void func_020667c8(u32 *a, u32 *b);
void func_0206680c(u32 *a, u32 *b);
void func_02066850(u32 *a, u32 *b);
void func_02066894(u32 *a, u32 *b);
void func_020668d8(u32 *a, u32 *b);
void func_0206691c(u32 *a, u32 *b);
void func_02066960(u32 *a, u32 *b);

class EffectBase : public Billboard {
public:
    EffectBase();
    EffectBase(const void *b, s32 c);
    EffectBase(char *b);
    virtual ~EffectBase();

    /* 2b0 */ CachedDataFileRef *mUnk_2b0;
    /* 2b4 */ s8 mUnk_2b4;
    /* 2b5 */ u8 mUnk_2b5;
};

void func_020669a4(EffectBase *a);
u8 func_020669bc(EffectBase *a);
s8 func_020669c4(EffectBase *a);
void func_020669d0(EffectBase *a, s32 b);
void func_020669d8(EffectBase *a, s32 b);
void func_020669e0(EffectBase *a);
void func_02066a68(EffectBase *a);
Unk02007048B *func_02066a88(EffectBase *a, s32 b);
Unk02007048B *func_02066a98(EffectBase *a, char *b);
void func_02066aa8(EffectBase *a, char *b);
