#pragma once

#include "types.h"
#include "main/code_02000dd8.h"
#include "main/code_020b20e8.h"

class UnkStruct_020aee8cB {
public:
    UnkStruct_020aee8cB(u32 a);
    ~UnkStruct_020aee8cB();

    /* 00 */ void *mUnk_00;
};

inline UnkStruct_020aee8cB::UnkStruct_020aee8cB(u32 a) {
    mUnk_00 = func_020b20e8(a);
}

inline UnkStruct_020aee8cB::~UnkStruct_020aee8cB() {
    ::operator delete(mUnk_00);
}

class UnkStruct_020636ac : public UnkStruct_020aee8cB, public UnkStruct_02000dd8 {
public:
    UnkStruct_020636ac(u32 a);
    virtual ~UnkStruct_020636ac();
};
