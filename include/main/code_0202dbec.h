#pragma once

#include "types.h"
#include "main/code_020b20b0.h"

class UnkStruct_0202dbec {
public:
    static void operator delete(void *a) {
        ::operator delete(a);
    }
    UnkStruct_0202dbec() : mUnk_04(0), mUnk_08(0) {
        func_0202c618();
    }
    virtual ~UnkStruct_0202dbec();
    virtual s32 func_0202dc30();
    virtual void *func_0202dc6c();
    virtual void *func_0202dc7c();
    virtual void func_0202c618();
    virtual void func_0202dc8c();
    virtual void func_0202dcd4();
    virtual void func_0202dd28();
    virtual void func_0202ddb8(UnkStruct_0202dbec *a);

    /* 04 */ UnkStruct_0202dbec *mUnk_04;
    /* 08 */ UnkStruct_0202dbec *mUnk_08;
};
