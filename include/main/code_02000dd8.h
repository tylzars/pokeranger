#pragma once

#include "types.h"
#include "main/code_020b2624.h"
#include "main/code_02000d88.h"
#include "main/code_02000b88.h"

s32 func_02000ec0();

namespace HSN {

class HeapExpBase : public HeapBase {
public:
    HeapExpBase(u32 *a, s32 b);
    virtual ~HeapExpBase();

    /* 20 */ u8 mUnk_20;
    /* 21 */ u8 mUnk_21;
    /* 22 */ u8 mUnk_22;
    /* 23 */ u8 mUnk_23;
};

inline HeapExpBase::HeapExpBase(u32 *a, s32 b) : HeapBase(a, b) {
    mUnk_20 = 4;
    mUnk_21 = 0;
    mUnk_22 = 1;
    mUnk_23 = 0;
}

} // namespace HSN

class UnkStruct_02000e10 : public UnkStruct_02000e10B {
public:
    UnkStruct_02000e10();
    ~UnkStruct_02000e10();

    /* 04 */ HSN::HeapBase mUnk_04;
};

namespace HSN {

class HeapExp : public HeapExpBase {
public:
    HeapExp(u32 *a, s32 b);
    virtual ~HeapExp();
    virtual s32 func_v9();
    virtual s32 func_v10();
    virtual s32 func_v11();
    virtual s32 func_v12();
    virtual u32 *func_v13(s32 a);
    virtual void func_v14(u32 *a);
    virtual void func_v15();
    virtual s32 func_v16();
    virtual s32 func_v17(u32 a);
    virtual s32 func_v18(u32 a);
    virtual s32 func_v19(u32 a);

    /* 24 */ TwoEndHeap mUnk_24;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
};

inline HeapExp::HeapExp(u32 *a, s32 b) : HeapExpBase(a, b) {
    InitTwoEndHeap(&mUnk_24, a, b);
    mUnk_2c = (s32) a;
    mUnk_30 = b;
}

} // namespace HSN
