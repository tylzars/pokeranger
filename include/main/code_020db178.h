#pragma once

#include "types.h"
#include "main/code_02003260.h"

class UnkStruct_020db2ac {
public:
    static void operator delete(void *a) {
        ::operator delete(a);
    }
    UnkStruct_020db2ac();
    virtual ~UnkStruct_020db2ac();
    /* 04 */ const char *mUnk_04;
};

s32 func_020db270(UnkStruct_020db2ac *a, UnkStruct_020db2ac *b);

class UnkStruct_020db208 : public UnkStruct_020db2ac {
public:
    UnkStruct_020db208();
    virtual ~UnkStruct_020db208();
};

class UnkStruct_020db178 : public UnkStruct_020db208 {
public:
    virtual ~UnkStruct_020db178();
};

class UnkStruct_020db1c0 : public UnkStruct_020db208 {
public:
    virtual ~UnkStruct_020db1c0();
};
