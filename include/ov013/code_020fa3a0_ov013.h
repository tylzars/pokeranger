#pragma once

#include "types.h"
#include "main/code_020295fc.h"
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
    virtual ~UnkStruct_ov013_020fa3a0();
    void func_ov013_02106eb8(u8 a);
    void func_ov013_02106ed4();

    /* 4c */ u8 mUnk_4c;
    /* 4d */ u8 mUnk_4d;
};
