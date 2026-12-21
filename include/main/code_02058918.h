#pragma once

#include "types.h"
#include "main/code_02003260G.h"
#include "main/code_02002398.h"

struct Unk02003260A;
struct Unk02003260C;
struct Unk02040018R;
struct Unk02005450B;
class Unk02040018E;
struct Unk020519ccB;
class Unk020519ccG;
struct Unk02059db8;
struct Unk02059db8D;
struct Unk02059db8E;
struct Unk02059db8J;
struct Unk020f4fc8B;
struct Unk020f4fc8D;
class UnkStruct_02002970;
class UnkStruct_020519cc;

void func_02058918(UnkStruct_02002970 *a, s32 b);
void func_0205893c(UnkStruct_02002970 *a);
s32 func_02058950(UnkStruct_02002970 *a, s32 b);
s32 func_02058980(UnkStruct_02002970 *a, s32 b);
s32 func_020589b0(UnkStruct_02002970 *a);
u8 func_020589d4(Unk02059db8E *a, s32 b);
void func_02058a00(Unk02059db8E *a, Unk02003260A *b, s32 c);
s32 func_02058a80(Unk02059db8E *a, Unk02003260A *b);
s32 func_02058a94(Unk02059db8E *a, s32 b);
s32 func_02058ae0(Unk02059db8E *a, Unk02003260A *b);
s32 func_02058af4(Unk02059db8E *a, s32 b);
s32 func_02058b8c(Unk02059db8E *a, u32 b);
void func_02058c0c(Unk02059db8E *a, Unk02003260A *b, s32 c);
Unk02003260A *func_02058c70(Unk02059db8E *a, s32 b);
s32 func_02058cf0(Unk02059db8E *a, Unk02003260A *b);
s32 func_02058dcc(Unk02059db8E *a, u32 b);
s32 func_02058e0c(Unk02059db8E *a);
s32 func_02058e4c(Unk02059db8E *a, s32 b);
Unk02059db8D *func_02058e9c(Unk02059db8E *a, s32 b);
void func_02058ebc(Unk02059db8E *a, Unk02040018E *b, s32 c);
void func_02058f48(Unk02059db8E *a, UnkStruct_020519cc *b);
void func_02058f54(Unk02059db8E *a, Unk020519ccB *b, UnkStruct_020519cc *c);
Unk02003260A *func_020590e0(Unk02059db8E *a, Unk020519ccB *b, u32 c, UnkStruct_020519cc *d, s32 e);
void func_020592d4(Unk02059db8 *a, Unk020519ccB *b, u32 c, UnkStruct_020519cc *d);
void func_020592fc(Unk020519ccB *a, u32 b, Unk02003260A *c);
void func_020594d8(Unk02059db8E *a, Unk020519ccB *b, UnkStruct_020519cc *c);
s32 func_0205978c(Unk02059db8E *a, Unk020519ccB *b, u32 c, Unk02059db8 *d, Unk02003260A *e);
Unk02059db8E *func_020599e4(Unk02059db8E *a);
Unk02059db8E *func_02059a24(Unk02059db8E *a, UnkStruct_020519cc *b, Unk02059db8J *c, Unk020519ccB *d);
void func_02059d7c(Unk02059db8E *a);

class UnkStruct_020b0264 : public UnkStruct_0200568c {
public:
    UnkStruct_020b0264(Unk02040018R *b, Unk02003260C *c, Unk02003260A *d);
    virtual ~UnkStruct_020b0264();
    virtual s32 func_02002290();
    virtual s32 func_020022a4();
    virtual s32 func_020022cc();
    virtual s32 func_020022e4();
    virtual s32 func_020022f0();
    virtual s32 func_02003e88(s32 a);
    virtual void func_020023b8();
    virtual Unk02005450B **func_020023fc();
    virtual void func_02002430();
    virtual void func_020045d4();
    virtual void func_0200455c();
    virtual void vfunc_14();
    virtual s32 func_v70(s32 a, s32 b);
    virtual void func_v2(UnkStruct_02064f60 *b);

    /* 480 */ Unk020519ccG *mUnk_480;
    /* 484 */ Unk02003260A *mUnk_484;
    /* 488 */ Unk02003260A *mUnk_488;
    /* 48c */ s32 mUnk_48c;
    /* 490 */ s32 mUnk_490;
    /* 494 */ Unk020f4fc8B *mUnk_494;
    /* 498 */ Unk020f4fc8D *mUnk_498;
    /* 49c */ u16 mUnk_49c;
    /* 49e */ s16 mUnk_49e;
    /* 4a0 */ s16 mUnk_4a0;
    /* 4a2 */ u8 mUnk_4a2;
    /* 4a3 */ u8 mUnk_4a3;
    /* 4a4 */ Unk02003260G mUnk_4a4;
    /* 4ac */ s32 mUnk_4ac;
    /* 4b0 */ s32 mUnk_4b0;
    /* 4b4 */ Unk02005450B *mUnk_4b4[2];
};
