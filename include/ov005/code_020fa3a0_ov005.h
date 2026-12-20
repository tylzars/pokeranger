#pragma once

#include "types.h"
#include "main/code_0202c330.h"
#include "ov005/code_020fb75c.h"
#include "main/code_02007340.h"
#include "main/code_02070808.h"
#include "main/code_02072d54.h"
#include "main/code_0208eebc.h"

typedef struct Unk020fd690 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
} Unk020fd690;

extern Unk020fd690 data_ov005_020fd690;

class UnkStruct_020faa88B : public UnkStruct_020b4d5c {
public:
    UnkStruct_020faa88B() {
        func_02007340(&mUnk_44);
    }

    /* 44 */ u32 mUnk_44;
};

class UnkStruct_020faa88 : public UnkStruct_02071058 {
public:
    UnkStruct_020faa88(const Unk020737c8D &a);
    virtual ~UnkStruct_020faa88();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(Unk020700dc *a);
    virtual s32 func_v9();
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

    s32 func_ov005_020fa66c(s32 a, s32 b);
    void func_ov005_020fa6fc();

    /* 0042 */ u8 pad_0042[0x1002];
    /* 1044 */ void *mUnk_1044;
    /* 1048 */ void *mUnk_1048;
    /* 104c */ Unk0202c330 mUnk_104c;
    /* 1074 */ Unk0202c330 mUnk_1074;
    /* 109c */ UnkStruct_0209a610 *mUnk_109c;
    /* 10a0 */ UnkStruct_0208eebc mUnk_10a0;
    /* 1110 */ UnkStruct_020faa88B mUnk_1110;
    /* 1158 */ u8 pad_1158[0x18];
    /* 1170 */ UnkStruct_020fd4a8 *mUnk_1170;
    /* 1174 */ s32 mUnk_1174;
    /* 1178 */ u8 mUnk_1178;
};

class UnkStruct_020fb264 : public UnkStruct_02071058 {
public:
    UnkStruct_020fb264(const Unk020737c8D &a);
    virtual ~UnkStruct_020fb264();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(Unk020700dc *a);
    virtual s32 func_v9();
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

    void func_ov005_020fadd4(s32 a);

    /* 0042 */ u8 pad_0042[0x1002];
    /* 1044 */ void *mUnk_1044;
    /* 1048 */ void *mUnk_1048;
    /* 104c */ Unk0202c330 mUnk_104c;
    /* 1074 */ Unk0202c330 mUnk_1074;
    /* 109c */ UnkStruct_0209a610 *mUnk_109c;
    /* 10a0 */ UnkStruct_020fcf18 mUnk_10a0;
    /* 10c8 */ UnkStruct_020faa88B mUnk_10c8;
    /* 1110 */ u8 pad_1110[0x18];
    /* 1128 */ UnkStruct_020fd230 *mUnk_1128;
    /* 112c */ s16 mUnk_112c;
    /* 112e */ u16 mUnk_112e[16];
    /* 114e */ u8 mUnk_114e;
    /* 114f */ u8 mUnk_114f;
};

class UnkStruct_020fa3a0 : public UnkStruct_020fba4c {
public:
    UnkStruct_020fa3a0(const Unk020737c8D &a) : UnkStruct_020fba4c(a), mUnk_1640(120), mUnk_1644(0) {}
    virtual ~UnkStruct_020fa3a0();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(Unk020700dc *a);
    virtual s32 func_v9();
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
    virtual s32 func_v26();

    /* 1640 */ s32 mUnk_1640;
    /* 1644 */ u8 mUnk_1644;
};

class UnkStruct_020fa4b0 : public UnkStruct_020fba4c {
public:
    UnkStruct_020fa4b0(const Unk020737c8D &a);
    virtual ~UnkStruct_020fa4b0();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(Unk020700dc *a);
    virtual s32 func_v9();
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
    virtual s32 func_v26();

    /* 1640 */ void *mUnk_1640;
    /* 1644 */ Unk020295fc *mUnk_1644;
    /* 1648 */ UnkStruct_020b7ac8 mUnk_1648;
    /* 1658 */ s32 mUnk_1658;
    /* 165c */ s32 mUnk_165c;
    /* 1660 */ u8 mUnk_1660;
};
