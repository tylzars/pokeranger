#pragma once

#include "types.h"

struct Unk020fa3a0B {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 mUnk_02;
    /* 03 */ s8 mUnk_03;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
};

#include "main/code_0202c330.h"
#include "main/code_02098a3c.h"
#include "main/code_02096248.h"
#include "main/code_0206fd84.h"

class ModeTitleMsgWindow : public MessageWindow {
public:
    ModeTitleMsgWindow(Unk0209a3a8 *a, u8 b, u8 c) : MessageWindow(a) {
        mUnk_108 = b;
        mUnk_109 = c;
    }
    virtual ~ModeTitleMsgWindow() {}
    s32 func_ov000_020fc9e4(s32 a, s32 b);

    /* 108 */ u8 mUnk_108;
    /* 109 */ u8 mUnk_109;
};

class MenuFileSelect : private MenuBase {
public:
    MenuFileSelect(const Unk020737c8D &a, s32 b);
    virtual ~MenuFileSelect();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual void func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9(s32 a, s32 b);
    virtual void func_v10();
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual s32 func_v18();
    virtual s32 func_v19();
    virtual void func_v20();
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25();

    void func_ov000_020fa3b4(s32 b);
    void func_ov000_020fa3cc(s32 b);
    void func_ov000_020fa3e4(s32 b);
    void func_ov000_020fa414(s32 b);
    void func_ov000_020fa448();
    void func_ov000_020fa5ac();
    void func_ov000_020faa54();
    void func_ov000_020fab38(s32 a);
    void func_ov000_020fac28(s32 a, s32 b);

    /* 0042 */ u8 pad_0042[0x2];
    /* 0044 */ u32 mUnk_0044;
    /* 0048 */ u8 pad_0048[0x77c];
    /* 07c4 */ Unk02096248 mUnk_07c4;
    /* 07e8 */ u8 mUnk_07e8[0x800];
    /* 0fe8 */ u8 mUnk_0fe8[0x800];
    /* 17e8 */ void *mUnk_17e8;
    /* 17ec */ void *mUnk_17ec;
    /* 17f0 */ Bg mUnk_17f0;
    /* 1818 */ Bg mUnk_1818;
    /* 1840 */ void *mUnk_1840;
    /* 1844 */ Unk020b5214B **mUnk_1844;
    /* 1848 */ Unk020b5214B **mUnk_1848;
    /* 184c */ ModeTitleMsgWindow *mUnk_184c[4];
    /* 185c */ MessageWindow *mUnk_185c;
    /* 1860 */ UnkStruct_0208eebc mUnk_1860;
    /* 18d0 */ u8 pad_18d0[0x2610];
    /* 3ee0 */ u32 mUnk_3ee0;
    /* 3ee4 */ u32 mUnk_3ee4;
    /* 3ee8 */ u8 pad_3ee8[0x30c8];
    /* 6fb0 */ s32 mUnk_6fb0;
    /* 6fb4 */ void *mUnk_6fb4;
    /* 6fb8 */ void *mUnk_6fb8;
    /* 6fbc */ void *mUnk_6fbc;
    /* 6fc0 */ void *mUnk_6fc0;
    /* 6fc4 */ void *mUnk_6fc4;
    /* 6fc8 */ void *mUnk_6fc8;
    /* 6fcc */ Obj *mUnk_6fcc[10];
    /* 6ff4 */ Obj *mUnk_6ff4;
    /* 6ff8 */ Obj *mUnk_6ff8;
    /* 6ffc */ Obj *mUnk_6ffc;
    /* 7000 */ Obj *mUnk_7000;
    /* 7004 */ u16 mUnk_7004;
    /* 7006 */ u16 mUnk_7006;
    /* 7008 */ u8 mUnk_7008;
    /* 7009 */ u8 mUnk_7009;
    /* 700a */ u8 mUnk_700a;
    /* 700b */ u8 mUnk_700b;
    /* 700c */ u8 mUnk_700c;
    /* 700d */ u8 mUnk_700d;
    /* 700e */ u8 pad_700e[0x2];
    /* 7010 */ u64 mUnk_7010;
    /* 7018 */ u16 mUnk_7018[28];
    /* 7050 */ u8 mUnk_7050;
};

#include "main/code_020b2624.h"
#include "main/code_02064648.h"
#include "main/code_02097f4c.h"
#include "main/code_020aee8c.h"
#include "main/code_0201f150.h"
#include "main/code_0202ad04.h"
#include "main/code_020b7ac8.h"
#include "ov000/code_020fca74.h"
#include "main/code_02003260.h"

class Unk020f4724B;

void func_ov000_020fc9cc();

class ModeTitleInit : public Mode {
public:
    static void operator delete(void *a) {
        ::operator delete(a);
    }
    ModeTitleInit();
};

struct Unk020f4754B : public Unk020f4754 {
    Unk020f4754B() {
        func_02098fac(this);
    }
    ~Unk020f4754B() {
        func_02098f18(this);
    }
};

class ModeTitle : public ModeTitleInit {
public:
    ModeTitle();
    virtual ~ModeTitle();
    virtual UnkStruct_0201e8d0B *func_v118();
    virtual void func_v119();
    void func_ov000_020fc20c();
    void func_ov000_020fc26c(s32 a, s32 b);
    void func_ov000_020fc298(s32 a, s32 b);

    /* 034 */ UnkStruct_02064648 mUnk_34;
    /* 03c */ BgMgr mUnk_3c;
    /* 08c */ Unk020f4fd0 mUnk_8c;
    /* 090 */ UnkStruct_02097f74 mUnk_90;
    /* 0c0 */ Unk020f4754B mUnk_c0;
    /* 12c */ UnkStruct_020fdb7c mUnk_12c;
    /* 15c */ HSN::HeapExpBuf mUnk_15c;
    /* 194 */ Unk020f4724B *mUnk_194;
    /* 198 */ s32 mUnk_198;
    /* 19c */ s32 mUnk_19c;
};
