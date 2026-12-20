#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_02007354.h"

class UnkStruct_0209a610;

typedef struct Unk020fd690 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
} Unk020fd690;
extern Unk020fd690 data_ov005_020fd690;

class UnkStruct_020faa88 : public UnkStruct_02071058 {
public:
    UnkStruct_020faa88();
    virtual ~UnkStruct_020faa88();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual s32 func_v4();
    virtual void func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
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

    /* 0042 */ u8 pad_0042[0x1002];
    /* 1044 */ void *mUnk_1044;
    /* 1048 */ void *mUnk_1048;
    /* 104c */ u8 pad_104c[0x50];
    /* 109c */ UnkStruct_0209a610 *mUnk_109c;
    /* 10a0 */ u8 pad_10a0[0x70];
    /* 1110 */ void *mUnk_1110;
    /* 1114 */ u8 pad_1114[0x2c];
    /* 1140 */ s32 mUnk_1140;
    /* 1144 */ s32 mUnk_1144;
    /* 1148 */ s32 mUnk_1148;
    /* 114c */ s32 mUnk_114c;
    /* 1150 */ s32 mUnk_1150;
    /* 1154 */ u8 pad_1154[0x1c];
    /* 1170 */ void *mUnk_1170;
    /* 1174 */ s32 mUnk_1174;
    /* 1178 */ u8 mUnk_1178;
};

class UnkStruct_020fb264 : public UnkStruct_02071058 {
public:
    UnkStruct_020fb264();
    virtual ~UnkStruct_020fb264();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual s32 func_v4();
    virtual void func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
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

    /* 0042 */ u8 pad_0042[0x1002];
    /* 1044 */ void *mUnk_1044;
    /* 1048 */ void *mUnk_1048;
    /* 104c */ u8 pad_104c[0x50];
    /* 109c */ UnkStruct_0209a610 *mUnk_109c;
    /* 10a0 */ u8 pad_10a0[0x10];
    /* 10b0 */ void *mUnk_10b0;
    /* 10b4 */ void *mUnk_10b4;
    /* 10b8 */ void *mUnk_10b8;
    /* 10bc */ void *mUnk_10bc;
    /* 10c0 */ s8 mUnk_10c0;
    /* 10c1 */ s8 mUnk_10c1;
    /* 10c2 */ s8 mUnk_10c2;
    /* 10c3 */ u8 mUnk_10c3;
    /* 10c4 */ u8 mUnk_10c4;
    /* 10c5 */ u8 mUnk_10c5;
    /* 10c6 */ u8 pad_10c6[0x2];
    /* 10c8 */ void *mUnk_10c8;
    /* 10cc */ u8 pad_10cc[0x2c];
    /* 10f8 */ s32 mUnk_10f8;
    /* 10fc */ s32 mUnk_10fc;
    /* 1100 */ s32 mUnk_1100;
    /* 1104 */ s32 mUnk_1104;
    /* 1108 */ s32 mUnk_1108;
    /* 110c */ u8 pad_110c[0x1c];
    /* 1128 */ void *mUnk_1128;
    /* 112c */ s16 mUnk_112c;
    /* 112e */ u8 pad_112e[0x20];
    /* 114e */ u8 mUnk_114e;
    /* 114f */ u8 mUnk_114f;
};

class UnkStruct_020fba4c : public UnkStruct_02071058 {
public:
    UnkStruct_020fba4c();
    virtual ~UnkStruct_020fba4c();
    virtual void func_v2();
    virtual void func_v3();

    /* 0042 */ u8 pad_0042[0x586];
    /* 05c8 */ void *mUnk_05c8;
    /* 05cc */ u16 mUnk_05cc;
    /* 05ce */ u8 pad_05ce[0x101a];
    /* 15e8 */ void *mUnk_15e8;
    /* 15ec */ void *mUnk_15ec;
};

class UnkStruct_020fc9cc : public Unk02007354 {
public:
    virtual ~UnkStruct_020fc9cc();
};

class UnkStruct_020fd1fc : public Unk02007354 {
public:
    virtual ~UnkStruct_020fd1fc();
};

class UnkStruct_020fd230 : public Unk02007354 {
public:
    virtual ~UnkStruct_020fd230();

    /* 02d */ u8 pad_02d[0x283];
    /* 2b0 */ void *mUnk_2b0;
    /* 2b4 */ void *mUnk_2b4;
};

class UnkStruct_020fd4a8 : public Unk02007354 {
public:
    virtual ~UnkStruct_020fd4a8();

    /* 02d */ u8 pad_02d[0x283];
    /* 2b0 */ void *mUnk_2b0;
};

class UnkStruct_020fa3a0 : public UnkStruct_020fba4c {
public:
    virtual ~UnkStruct_020fa3a0();
    virtual s32 func_v4();
    virtual void func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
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

    /* 15f0 */ u8 pad_15f0[0x50];
    /* 1640 */ void *mUnk_1640;
    /* 1644 */ u8 mUnk_1644;
};

class UnkStruct_020fa4b0 : public UnkStruct_020fba4c {
public:
    UnkStruct_020fa4b0();
    virtual ~UnkStruct_020fa4b0();
    virtual s32 func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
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

    /* 15f0 */ u8 pad_15f0[0x50];
    /* 1640 */ void *mUnk_1640;
    /* 1644 */ void *mUnk_1644;
    /* 1648 */ void *mUnk_1648;
    /* 164c */ u8 pad_164c[0xc];
    /* 1658 */ void *mUnk_1658;
    /* 165c */ s32 mUnk_165c;
    /* 1660 */ u8 mUnk_1660;
};

class UnkStruct_020fc698 : public UnkStruct_0201f360 {
public:
    UnkStruct_020fc698();
    virtual ~UnkStruct_020fc698();
};

class UnkStruct_020fbf4c : public UnkStruct_020fc698 {
public:
    UnkStruct_020fbf4c();
    virtual ~UnkStruct_020fbf4c();
    virtual UnkStruct_0201e8d0B * func_v118();
    virtual s32 func_v119(s32 a, s32 b, s32 c);

    /* 0034 */ u8 pad_0034[0x58];
    /* 008c */ void *mUnk_008c;
    /* 0090 */ u8 pad_0090[0xd8];
    /* 0168 */ s32 mUnk_0168;
    /* 016c */ u8 pad_016c[0xc];
    /* 0178 */ u8 mUnk_0178;
    /* 0179 */ u8 mUnk_0179;
    /* 017a */ u8 mUnk_017a;
    /* 017b */ u8 mUnk_017b;
    /* 017c */ u8 pad_017c[0x8];
    /* 0184 */ s32 mUnk_0184;
    /* 0188 */ s32 mUnk_0188;
    /* 018c */ void *mUnk_018c;
    /* 0190 */ void *mUnk_0190;
    /* 0194 */ u8 pad_0194[0x1000];
    /* 1194 */ void *mUnk_1194;
    /* 1198 */ void *mUnk_1198;
    /* 119c */ u8 pad_119c[0x50];
    /* 11ec */ void *mUnk_11ec;
    /* 11f0 */ void *mUnk_11f0;
    /* 11f4 */ void *mUnk_11f4;
    /* 11f8 */ void *mUnk_11f8;
};
