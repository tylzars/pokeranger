#pragma once

#include "types.h"
#include "main/code_020295fc.h"
#include "main/code_02007354.h"
#include "main/unk_types.h"
#include "main/code_0208fc40.h"
#include "main/code_02096248.h"
#include "main/code_02007048.h"
#include "main/code_0208e818.h"
#include "main/code_020b20e8.h"

class UnkStruct_0206fdb4;
class UnkStruct_0209a610;

struct Unk021074ac {
    /* 00 */ const u8 *mUnk_00;
    /* 04 */ const u8 *mUnk_04;
};

class UnkStruct_02105420 {
public:
    UnkStruct_02105420();
    virtual void func_v0();
    virtual s32 func_v1(s32 a);
    virtual void func_v2(s32 a, s32 b);
    virtual void func_v3();
    virtual s32 func_v4(s32 a, s32 b);
    virtual s32 func_v5(s32 a, s32 b);

    /* 04 */ u8 pad_04[0x10];
    /* 14 */ s8 mUnk_14;
    /* 15 */ s8 mUnk_15;
    /* 16 */ u8 mUnk_16;
    /* 17 */ u8 mUnk_17;
    /* 18 */ u8 mUnk_18;
    /* 19 */ u8 mUnk_19;
    /* 1a */ u8 mUnk_1a;
    /* 1b */ u8 mUnk_1b;
    /* 1c */ void *mUnk_1c;
    /* 20 */ void *mUnk_20;
    /* 24 */ void *mUnk_24;
    /* 28 */ void *mUnk_28;
    /* 2c */ void *mUnk_2c;
};

class UnkStruct_021073c4 {
public:
    virtual s32 func_v0();
    virtual s32 func_v1();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();

    /* 04 */ u8 pad_04[0x6c];
    /* 70 */ void *mUnk_70;
};

class UnkStruct_021048b0 : public Unk020295fc {
public:
    UnkStruct_021048b0();
    virtual ~UnkStruct_021048b0();
    void func_ov013_02104df8();
};

class UnkStruct_02104a6c : public Unk02007354 {
public:
    virtual ~UnkStruct_02104a6c();
};

class UnkStruct_0210570c : public Unk02007048 {
public:
    virtual ~UnkStruct_0210570c();
    void func_ov013_02105ef4(Unk02007048B *a);
    void func_ov013_02105f08(u8 a);

    /* 2b0 */ void *mUnk_2b0;
    /* 2b4 */ Unk02007048B *mUnk_2b4[4];
    /* 2c4 */ u8 mUnk_2c4;
    /* 2c5 */ u8 mUnk_2c5;
};

class UnkStruct_0210600c : public Unk02007048 {
public:
    virtual ~UnkStruct_0210600c();
    s32 func_ov013_02106228(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
    void func_ov013_02106b00(s32 a);
    void func_ov013_02106bc0(u8 a);

    /* 2b0 */ void *mUnk_2b0;
    /* 2b4 */ Unk02007048B *mUnk_2b4[13];
    /* 2e8 */ u8 mUnk_2e8;
};

class UnkStruct_02106cf0 : public Unk02007354 {
public:
    virtual ~UnkStruct_02106cf0();

    /* 02d */ u8 pad_02d[0x283];
    /* 2b0 */ void *mUnk_2b0;
};

class UnkStruct_ov013_020fa3a0 : public Unk020295fc {
public:
    virtual ~UnkStruct_ov013_020fa3a0();
    void func_ov013_02106eb8(u8 a);

    /* 4c */ u8 mUnk_4c;
    /* 4d */ u8 mUnk_4d;
};

class UnkStruct_02104588 : public UnkStruct_0201f360 {
public:
    UnkStruct_02104588();
    virtual ~UnkStruct_02104588();
};

class UnkStruct_0208e818B : public UnkStruct_0208e818 {
public:
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
};

class UnkStruct_ov013_020fcb10B {
public:
    virtual void func_v0();
    virtual void func_v1(s32 a);
    virtual void func_v2(s32 a);
    virtual void func_v3();
    virtual void func_v4(s32 a);
};

class UnkStruct_021033d4 : public UnkStruct_02104588 {
public:
    UnkStruct_021033d4();
    virtual ~UnkStruct_021033d4();
    virtual UnkStruct_0201e8d0B * func_v118();
    virtual void func_v119();
    void func_ov013_020fa420(s32 a, s32 b);
    s32 func_ov013_020fa55c(u8 *a);
    s32 func_ov013_020fac8c();
    void func_ov013_020fade4(s32 a, s32 b, s32 c, s32 d, s32 e);
    void func_ov013_020faeac();
    void func_ov013_020fafb4(u8 a);
    s32 func_ov013_020ff9e4(s32 a, s32 b);
    void func_ov013_02100398(u16 *a);
    void func_ov013_021009ac(u16 *a);
    void func_ov013_021013d0(u32 a);
    void func_ov013_02101878(u32 a);
    void func_ov013_02101a1c();
    void func_ov013_02102c84(s32 a);
    void func_ov013_02102ee8(const u8 *a, s16 b, s32 c);

    /* 0034 */ u8 pad_0034[0xa8];
    /* 00dc */ s32 mUnk_00dc;
    /* 00e0 */ s32 mUnk_00e0;
    /* 00e4 */ s32 mUnk_00e4;
    /* 00e8 */ s32 mUnk_00e8;
    /* 00ec */ s32 mUnk_00ec;
    /* 00f0 */ u8 pad_00f0[0x1c];
    /* 010c */ void *mUnk_010c;
    /* 0110 */ u8 pad_0110[0x2c];
    /* 013c */ s32 mUnk_013c;
    /* 0140 */ s32 mUnk_0140;
    /* 0144 */ s32 mUnk_0144;
    /* 0148 */ s32 mUnk_0148;
    /* 014c */ s32 mUnk_014c;
    /* 0150 */ u8 pad_0150[0x48];
    /* 0198 */ void *mUnk_0198;
    /* 019c */ s32 mUnk_019c;
    /* 01a0 */ s32 mUnk_01a0;
    /* 01a4 */ void *mUnk_01a4;
    /* 01a8 */ void *mUnk_01a8;
    /* 01ac */ u8 pad_01ac[0xe0];
    /* 028c */ void *mUnk_028c;
    /* 0290 */ void *mUnk_0290;
    /* 0294 */ u8 pad_0294[0xf6c];
    /* 1200 */ void *mUnk_1200;
    /* 1204 */ void *mUnk_1204;
    /* 1208 */ s32 mUnk_1208;
    /* 120c */ s32 mUnk_120c;
    /* 1210 */ u8 pad_1210[0x4fa8];
    /* 61b8 */ Unk02096248 mUnk_61b8;
    /* 61dc */ void *mUnk_61dc;
    /* 61e0 */ u8 pad_61e0[0x9c];
    /* 627c */ UnkStruct_0209a610 *mUnk_627c;
    /* 6280 */ u8 pad_6280[0x180];
    /* 6400 */ u8 mUnk_6400[0x1000];
    /* 7400 */ u8 pad_7400[0x1000];
    /* 8400 */ u8 mUnk_8400[0x1000];
    /* 9400 */ u8 mUnk_9400[0x1000];
    /* a400 */ u8 pad_a400[0x1000];
    /* b400 */ void *mUnk_b400;
    /* b404 */ void *mUnk_b404;
    /* b408 */ void *mUnk_b408;
    /* b40c */ void *mUnk_b40c;
    /* b410 */ void *mUnk_b410;
    /* b414 */ void *mUnk_b414;
    /* b418 */ void *mUnk_b418;
    /* b41c */ Unk0202ba08 mUnk_b41c;
    /* b444 */ Unk0202ba08 mUnk_b444;
    /* b46c */ u8 pad_b46c[0x28];
    /* b494 */ Unk0202ba08 mUnk_b494;
    /* b4bc */ Unk0202ba08 mUnk_b4bc;
    /* b4e4 */ u8 pad_b4e4[0x50];
    /* b534 */ void *mUnk_b534;
    /* b538 */ void *mUnk_b538;
    /* b53c */ void *mUnk_b53c;
    /* b540 */ UnkStruct_0208eebc mUnk_b540;
    /* b5b0 */ UnkStruct_0208e818 *mUnk_b5b0;
    /* b5b4 */ void *mUnk_b5b4;
    /* b5b8 */ void *mUnk_b5b8;
    /* b5bc */ void *mUnk_b5bc;
    /* b5c0 */ void *mUnk_b5c0;
    /* b5c4 */ void *mUnk_b5c4;
    /* b5c8 */ void *mUnk_b5c8;
    /* b5cc */ void *mUnk_b5cc;
    /* b5d0 */ void *mUnk_b5d0;
    /* b5d4 */ void *mUnk_b5d4;
    /* b5d8 */ Unk0208fc40 *mUnk_b5d8[3];
    /* b5e4 */ Unk0208fc40 *mUnk_b5e4[5];
    /* b5f8 */ Unk0208fc40 *mUnk_b5f8;
    /* b5fc */ Unk0208fc40 *mUnk_b5fc;
    /* b600 */ Unk0208fc40 *mUnk_b600;
    /* b604 */ Unk020295fc *mUnk_b604[5];
    /* b618 */ UnkStruct_ov013_020fa3a0 *mUnk_b618;
    /* b61c */ void *mUnk_b61c;
    /* b620 */ UnkStruct_ov013_020fa3a0 *mUnk_b620;
    /* b624 */ Unk020295fc *mUnk_b624;
    /* b628 */ void *mUnk_b628;
    /* b62c */ void *mUnk_b62c;
    /* b630 */ s32 mUnk_b630;
    /* b634 */ s32 mUnk_b634;
    /* b638 */ s32 mUnk_b638;
    /* b63c */ s32 mUnk_b63c;
    /* b640 */ s32 mUnk_b640;
    /* b644 */ s32 mUnk_b644;
    /* b648 */ void *mUnk_b648;
    /* b64c */ u8 pad_b64c[0x1c];
    /* b668 */ void *mUnk_b668;
    /* b66c */ u8 pad_b66c[0x2cb];
    /* b937 */ u8 mUnk_b937;
    /* b938 */ u8 pad_b938[0x2c7];
    /* bbff */ u8 mUnk_bbff;
    /* bc00 */ u8 pad_bc00[0x30];
    /* bc30 */ void *mUnk_bc30;
    /* bc34 */ void *mUnk_bc34;
    /* bc38 */ s32 mUnk_bc38;
    /* bc3c */ s32 mUnk_bc3c;
    /* bc40 */ s32 mUnk_bc40;
    /* bc44 */ void *mUnk_bc44;
    /* bc48 */ void *mUnk_bc48;
    /* bc4c */ void *mUnk_bc4c;
    /* bc50 */ u8 mUnk_bc50;
    /* bc51 */ u8 pad_bc51[0x3];
    /* bc54 */ void *mUnk_bc54;
    /* bc58 */ void *mUnk_bc58;
    /* bc5c */ void *mUnk_bc5c;
    /* bc60 */ s32 mUnk_bc60;
    /* bc64 */ u8 mUnk_bc64;
    /* bc65 */ u8 pad_bc65[0xcb];
    /* bd30 */ u16 **mUnk_bd30;
    /* bd34 */ s32 mUnk_bd34[8];
    /* bd54 */ u8 mUnk_bd54;
    /* bd55 */ u8 pad_bd55[0x3];
    /* bd58 */ void *mUnk_bd58;
    /* bd5c */ s32 mUnk_bd5c;
    /* bd60 */ u16 mUnk_bd60;
    /* bd62 */ u16 mUnk_bd62;
    /* bd64 */ s16 mUnk_bd64;
    /* bd66 */ s16 mUnk_bd66;
    /* bd68 */ u8 mUnk_bd68;
    /* bd69 */ u8 mUnk_bd69;
    /* bd6a */ s8 mUnk_bd6a;
    /* bd6b */ s8 mUnk_bd6b;
    /* bd6c */ u8 mUnk_bd6c;
    /* bd6d */ u8 mUnk_bd6d;
    /* bd6e */ u8 mUnk_bd6e;
    /* bd6f */ u8 mUnk_bd6f;
    /* bd70 */ s32 mUnk_bd70;
    /* bd74 */ u8 mUnk_bd74;
    /* bd75 */ u8 pad_bd75[0x3];
    /* bd78 */ s32 mUnk_bd78;
    /* bd7c */ u8 mUnk_bd7c;
    /* bd7d */ u8 mUnk_bd7d;
    /* bd7e */ u8 pad_bd7e[0x2];
    /* bd80 */ s32 mUnk_bd80;
    /* bd84 */ s32 mUnk_bd84;
    /* bd88 */ s32 mUnk_bd88;
    /* bd8c */ s32 mUnk_bd8c;
    /* bd90 */ s32 mUnk_bd90;
    /* bd94 */ u8 mUnk_bd94;
    /* bd95 */ u8 pad_bd95[0x3];
    /* bd98 */ Unk020f18ac *mUnk_bd98;
    /* bd9c */ s32 mUnk_bd9c;
    /* bda0 */ u8 mUnk_bda0;
    /* bda1 */ u8 mUnk_bda1;
    /* bda2 */ u8 mUnk_bda2;
};

extern s32 data_ov013_021083e0;
extern Unk021074ac data_ov013_021074ac[];
