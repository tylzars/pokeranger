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

class CommuAntennaObj : public Obj {
public:
    static void operator delete(void *a) {
        func_020b20cc(a);
    }
    CommuAntennaObj(u16 a) : Obj(a) {
        mUnk_4c = 0;
        mUnk_4d = 0;
    }
    virtual ~CommuAntennaObj();
    void func_ov013_02106eb8(u8 a);
    void func_ov013_02106ed4();

    /* 4c */ u8 mUnk_4c;
    /* 4d */ u8 mUnk_4d;
};

inline BgMgrBase::~BgMgrBase() {}

inline BgMgr::~BgMgr() {
    data_020f3988 = 0;
}
