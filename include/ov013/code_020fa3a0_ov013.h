#pragma once

#include "types.h"
#include "main/code_020295fc.h"
#include "main/code_0202ad04.h"
#include "main/code_0206facc.h"

class UnkStruct_021073c4 : public UnkStruct_0206fe3c {
public:
    static void operator delete(void *a) {
        func_020b20cc(a);
    }
    virtual ~UnkStruct_021073c4();
    virtual void func_v2();
    void func_ov013_021054b0();

    /* 70 */ void *mUnk_70;
};

class UnkStruct_ov013_020fa3a0 : public Unk020295fc {
public:
    static void operator delete(void *a) {
        func_020b20cc(a);
    }
    UnkStruct_ov013_020fa3a0(u16 a) : Unk020295fc(a) {
        mUnk_4c = 0;
        mUnk_4d = 0;
    }
    virtual ~UnkStruct_ov013_020fa3a0();
    void func_ov013_02106eb8(u8 a);
    void func_ov013_02106ed4();

    /* 4c */ u8 mUnk_4c;
    /* 4d */ u8 mUnk_4d;
};

inline UnkStruct_0202b5b0::~UnkStruct_0202b5b0() {}

inline UnkStruct_0202b57c::~UnkStruct_0202b57c() {
    data_020f3988 = 0;
}
