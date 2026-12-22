#pragma once

#include "types.h"

class ModeTitle;

extern ModeTitle *data_ov000_02101ec0;

#include "main/code_0202c330.h"
#include "main/code_02098a3c.h"
#include "main/code_02096248.h"
#include "main/code_02072d54.h"
#include "main/code_0208eebc.h"

extern Unk0209a610B data_ov000_02100fac;
extern Unk0209a610B data_ov000_02100fb8;

class ModeTitleMsgWindow : public MessageWindow {
public:
    ModeTitleMsgWindow(Unk0209a3a8 *a, u8 b, u8 c) : MessageWindow(a) {
        mUnk_108 = b;
        mUnk_109 = c;
    }
    virtual ~ModeTitleMsgWindow();
    s32 func_ov000_020fc9e4(s32 a, s32 b);

    /* 108 */ u8 mUnk_108;
    /* 109 */ u8 mUnk_109;
};

class MenuFileSelect : public MenuBase {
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
