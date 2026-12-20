#pragma once

#include "types.h"

struct Unk02003260A;
class Unk02040018E;
struct Unk02048accD;
struct Unk02059db8I;
class UnkStruct_020519cc;

class Unk0205611cA {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2();
    virtual void vfunc_3();
    virtual void vfunc_4();
    virtual void vfunc_5();
    virtual void vfunc_6();
    virtual void vfunc_7();
    virtual void vfunc_8();
    virtual void vfunc_9();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual s32 vfunc_23();
    virtual s32 vfunc_24();
    virtual s32 vfunc_25();
};

extern u8 data_020e6ff4[];
extern u8 data_020e7004[];
extern u8 data_020e7010[];

void func_0205611c(Unk02059db8I *a, Unk02003260A *b, s32 c);
s32 func_020561bc(Unk02059db8I *a, s32 b);
void func_020561ec(Unk02059db8I *a, UnkStruct_020519cc *b);
s32 func_0205657c();
s32 func_02056580();
s32 func_02056584();
void func_02056588(Unk02059db8I *a);
Unk02059db8I *func_0205658c(Unk02059db8I *a);
u32 func_02056634(Unk02048accD *a, u32 b);
u32 func_02056650(Unk02048accD *a, s32 b);
s32 func_02056750(Unk02040018E **a, u32 b);
Vec3 func_0205675c(Unk02040018E **a, s32 b);
u32 func_02056768(Unk02040018E **a);
u32 func_02056784(Unk02040018E **a);
s32 func_020567a0(Unk02040018E **a, s32 b);
s32 func_020567ac(Unk02040018E **a, s32 b);
s32 func_020567b8(Unk02040018E **a, s32 b);

typedef struct Unk020f44d0 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 pad_08[0x4];
    /* 0c */ void *mUnk_0c;
    /* 10 */ s32 mUnk_10;
} Unk020f44d0;

extern Unk020f44d0 *data_020f44d0;
