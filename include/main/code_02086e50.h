#pragma once

#include "types.h"
#include "main/code_0202c330.h"
#include "main/code_02096248.h"
#include "main/code_02072d54.h"
#include "main/code_0208e818.h"
#include "main/code_0208eebc.h"
#include "main/code_0208fbf8.h"

class UnkStruct_0208ddd4;

class UnkStruct_020873ec : public UnkStruct_02071058 {
public:
    UnkStruct_020873ec(const Unk020737c8D &a);
    virtual ~UnkStruct_020873ec();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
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
    virtual s32 func_v26() = 0;
    virtual void func_v27(s32 a) = 0;
    virtual s32 func_v28() = 0;
    virtual void func_v29();
    s32 func_02086aec(u16 a, u16 b);
    void func_02086b78(s32 a);
    void func_02086ba4();
    void func_02086bd4();
    void func_02086cec();
    void func_020872ec(u16 *a, const u16 *b);

    /* 0042 */ u8 pad_0042[0x2082];
    /* 20c4 */ Unk02096248 mUnk_20c4;
    /* 20e8 */ u8 pad_20e8[0x1800];
    /* 38e8 */ void *mUnk_38e8;
    /* 38ec */ void *mUnk_38ec;
    /* 38f0 */ Unk0202c330 mUnk_38f0;
    /* 3918 */ Unk0202c330 mUnk_3918;
    /* 3940 */ UnkStruct_0208e818 mUnk_3940;
    /* 4798 */ UnkStruct_0208eebc mUnk_4798;
    /* 4808 */ UnkStruct_0208fbf8 mUnk_4808;
    /* 54d0 */ s32 mUnk_54d0;
    /* 54d4 */ s32 mUnk_54d4;
    /* 54d8 */ s32 mUnk_54d8;
    /* 54dc */ u8 mUnk_54dc;
    /* 54dd */ u8 mUnk_54dd;
    /* 54de */ u8 pad_54de[0x2];
    /* 54e0 */ void *mUnk_54e0;
    /* 54e4 */ Unk020295fc *mUnk_54e4[2];
    /* 54ec */ UnkStruct_0208ddd4 *mUnk_54ec;
    /* 54f0 */ u16 mUnk_54f0;
    /* 54f2 */ u16 mUnk_54f2;
    /* 54f4 */ u8 mUnk_54f4;
};
