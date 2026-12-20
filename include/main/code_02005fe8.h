#pragma once

#include "types.h"
#include "main/code_02003260G.h"
#include "main/code_020027b8.h"
#include "main/code_02002760.h"
#include "main/code_020065d0.h"

extern u8 data_020e48a8[];
extern u8 data_020e4b30[];
extern u8 data_020e4a70[];

class UnkStruct_02005fe8 : public UnkStruct_02002760 {
public:
    virtual ~UnkStruct_02005fe8();
    virtual void func_v2(s32 a);
    virtual s32 func_v3();
    virtual s32 func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7(s32 a, s32 b);
    virtual void func_v8();
    virtual void func_v9();

    /* 05 */ u8 pad_05[0x3];
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ u8 mUnk_1c;
    /* 1d */ u8 mUnk_1d;
    /* 1e */ s16 mUnk_1e;
};

class UnkStruct_020028f4 : public UnkStruct_020067ac {
public:
    UnkStruct_020028f4();
    virtual ~UnkStruct_020028f4();
    virtual void func_v2(s32 a);
    UnkStruct_020028f4(Unk020067acB *a, s32 b);
};

class UnkStruct_02006020 : public UnkStruct_02005fe8 {
public:
    virtual ~UnkStruct_02006020();
    virtual void func_v2(s32 a);

    /* 20 */ Unk02003260G mUnk_20;
    /* 28 */ u8 mUnk_28;
};

class UnkStruct_02006098 : public UnkStruct_020067ac {
public:
    UnkStruct_02006098(s32 a, s32 b, s32 c);
    virtual ~UnkStruct_02006098();
    virtual void func_v2(s32 a);

    /* 5c */ s32 mUnk_5c;
    /* 60 */ s32 mUnk_60;
};

class UnkStruct_020060c8 : public UnkStruct_020067ac {
public:
    UnkStruct_020060c8(Unk020067acB *a, s32 b, s32 c) : UnkStruct_020067ac(a, b), mUnk_5c(c) {}
    virtual ~UnkStruct_020060c8();
    virtual void func_v2(s32 a);

    /* 5c */ s32 mUnk_5c;
};

class UnkStruct_020060f8 : public UnkStruct_020067ac {
public:
    UnkStruct_020060f8(s32 a, s32 b, s32 c, s32 d);
    virtual ~UnkStruct_020060f8();
    virtual void func_v2(s32 a);

    /* 5c */ s32 mUnk_5c;
    /* 60 */ s32 mUnk_60;
    /* 64 */ s32 mUnk_64;
};

class UnkStruct_02006128 : public UnkStruct_02005fe8 {
public:
    virtual ~UnkStruct_02006128();
    virtual void func_v2(s32 a);

    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
};
