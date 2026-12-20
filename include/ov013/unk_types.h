#pragma once

#include "types.h"
#include "ov015/code_02108000.h"
#include "ov015/unk_types.h"
#include "main/code_020295fc.h"
#include "main/code_02007354.h"
#include "main/unk_types.h"
#include "main/code_0208fc40.h"
#include "main/code_02096248.h"
#include "main/code_02007048.h"
#include "main/code_0208e818.h"
#include "main/code_020b20e8.h"
#include "main/code_02007340.h"
#include "main/code_02097160.h"
#include "main/code_020b2bfc.h"
#include "main/code_02053f40.h"
#include "main/code_02064648.h"
#include "main/code_0208eebc.h"
#include "main/code_0202c330.h"
#include "main/code_02097f74.h"
#include "main/code_02098ad4.h"
#include "main/code_020147d4.h"
#include "main/code_020697bc.h"
#include "main/code_02048acc.h"
#include "main/code_02067a20.h"
#include "ov013/code_02106ed4.h"

class UnkStruct_02106cf0;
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
    /* 20 */ Unk020295fc *mUnk_20[4];
};

class UnkStruct_021073c4 : public UnkStruct_0206fe3c {
public:
    static void operator delete(void *a) {
        func_020b20cc(a);
    }
    virtual ~UnkStruct_021073c4();

    /* 70 */ void *mUnk_70;
};

class Unk021033d4B {
public:
    virtual void func_v0();
    virtual void func_v1(s32 a);
    virtual void func_v2(s32 a);
    virtual void func_v3();
    virtual void func_v4(s32 a);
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
    UnkStruct_0210570c(u8 a);
    virtual ~UnkStruct_0210570c();
    void func_ov013_02105858();
    void func_ov013_021059c8(s32 a);
    void func_ov013_02105a88(s32 a);
    void func_ov013_02105aac(Unk02007048B *a);
    void func_ov013_02105b1c();

    /* 2b0 */ void *mUnk_2b0;
    /* 2b4 */ void *mUnk_2b4;
    /* 2b8 */ void *mUnk_2b8;
    /* 2bc */ UnkStruct_020b7ac8 mUnk_2bc;
    /* 2cc */ s32 mUnk_2cc;
    /* 2d0 */ s32 mUnk_2d0;
    /* 2d4 */ s32 mUnk_2d4;
    /* 2d8 */ s32 mUnk_2d8;
    /* 2dc */ s32 mUnk_2dc;
    /* 2e0 */ s32 mUnk_2e0;
    /* 2e4 */ s32 mUnk_2e4;
    /* 2e8 */ s32 mUnk_2e8;
    /* 2ec */ s32 mUnk_2ec;
    /* 2f0 */ s32 mUnk_2f0;
    /* 2f4 */ s32 mUnk_2f4;
    /* 2f8 */ s32 mUnk_2f8;
    /* 2fc */ s32 mUnk_2fc;
    /* 300 */ u16 mUnk_300;
    /* 302 */ u16 mUnk_302;
    /* 304 */ u8 mUnk_304;
    /* 305 */ u8 mUnk_305;
};

class UnkStruct_0210600c : public Unk02007048 {
public:
    UnkStruct_0210600c(s32 a);
    virtual ~UnkStruct_0210600c();
    void func_ov013_02105d88(s32 a, s32 b);
    void func_ov013_02105ef4(Unk02007048B *a);
    void func_ov013_02105f08(s8 a);
    void func_ov013_02105f34();
    void func_ov013_02105f6c();

    /* 2b0 */ void *mUnk_2b0;
    /* 2b4 */ Unk02007048B *mUnk_2b4[2];
    /* 2bc */ s32 mUnk_2bc;
    /* 2c0 */ s32 mUnk_2c0;
    /* 2c4 */ u8 mUnk_2c4;
    /* 2c5 */ u8 mUnk_2c5;
};

class UnkStruct_02105e88 {
public:
    UnkStruct_02105e88();
    void func_ov013_02105de4(s32 a);
    void func_ov013_02105e08(s32 a);
    void func_ov013_02105e58();
    void func_ov013_02105e70();

    /* 000 */ UnkStruct_0210600c mUnk_00;
    /* 2c8 */ UnkStruct_0210600c mUnk_2c8;
};

class UnkStruct_02106a30 {
public:
    UnkStruct_02106a30();
    ~UnkStruct_02106a30();
    void func_ov013_02106840(s32 a);
    s32 func_ov013_02106228(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
    void func_ov013_02106340(s32 a, s32 b);
    void func_ov013_0210685c();
    void func_ov013_02106878(s32 a, s32 b);

    /* 00 */ Unk020b2bfc *mUnk_00;
    /* 04 */ UnkStruct_02106cf0 *mUnk_04[2];
    /* 0c */ u8 mUnk_0c[2];
    /* 0e */ u8 mUnk_0e[2];
};

class UnkStruct_02106cf0 : public Unk02007048 {
public:
    UnkStruct_02106cf0(s32 a);
    virtual ~UnkStruct_02106cf0();
    void func_ov013_02106b00(s32 a);
    void func_ov013_02106bc0(s8 a);
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    void func_ov013_02106be8();
    void func_ov013_02106c2c();
    s32 func_ov013_02106a84(s32 a, s32 b);

    /* 2b0 */ void *mUnk_2b0;
    /* 2b4 */ Unk02007048B *mUnk_2b4[9];
    /* 2d8 */ s32 mUnk_2d8;
    /* 2dc */ s32 mUnk_2dc;
    /* 2e0 */ s32 mUnk_2e0;
    /* 2e4 */ s32 mUnk_2e4;
    /* 2e8 */ u8 mUnk_2e8;
    /* 2e9 */ u8 mUnk_2e9;
    /* 2ea */ u8 mUnk_2ea;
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

struct Unk02007340B {
    Unk02007340B() {
        func_02007340(mUnk_00);
    }

    /* 00 */ u32 mUnk_00[7];
};

struct Unk020f46b4C : public Unk020f46b4 {
    Unk020f46b4C() {
        func_02069824(this);
    }

    /* 08 */ u8 pad_08[0x24];
};

struct Unk020f1898B : public Unk020f1898 {
    Unk020f1898B() {
        func_020147d4(this);
    }
};

struct Unk020f4754B : public Unk020f4754 {
    Unk020f4754B() {
        func_02098fac(this);
    }
};

struct Unk020f4fd0B {
    Unk020f4fd0B() {
        data_020f4fd0 = (Unk020f4fd0 *) this;
        mUnk_00 = 0;
        func_02097440(&mUnk_00, 0);
    }

    /* 00 */ Unk02096248B *mUnk_00;
};

class UnkStruct_020b4d5cB : public UnkStruct_020b4d5c {
public:
    virtual s32 func_v0();
    virtual void func_v1();
};

class UnkStruct_02105468 : public UnkStruct_02105420 {
public:
    UnkStruct_02105468(s32 a);
};


class UnkStruct_02105784 {
public:
    UnkStruct_02105784();
    ~UnkStruct_02105784();
    void func_ov013_02105618(s32 a);

    /* 00 */ void *mUnk_00;
    /* 04 */ u8 pad_04[0x8];
    /* 0c */ UnkStruct_0210570c *mUnk_0c[2];
    /* 14 */ u8 pad_14[0x4];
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

struct Unk020fa500B {
    /* 00 */ u8 pad_00[0x10];
    /* 10 */ s32 mUnk_10;
    /* 14 */ u32 mUnk_14;
    /* 18 */ s32 mUnk_18;
};

struct Unk021033d4D {
    /* 00 */ u8 pad_00[0x20];
    /* 20 */ u32 **mUnk_20;
};

struct Unk021033d4C {
    /* 00 */ u8 pad_00[0x1c];
    /* 1c */ Unk021033d4D *mUnk_1c;
};

class UnkStruct_021033d4 : public UnkStruct_02104588 {
public:
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    UnkStruct_021033d4();
    virtual ~UnkStruct_021033d4();
    virtual UnkStruct_0201e8d0B * func_v118();
    virtual void func_v119();
    void func_ov013_020fa420(s32 a, s32 b);
    void func_ov013_020fa500(Unk020fa500B *a);
    s32 func_ov013_020fa55c(u8 *a);
    s32 func_ov013_020fa598(s32 a);
    s32 func_ov013_020fa5d0(s32 a, s32 b, s32 c);
    void func_ov013_020fa704(s32 a);
    void func_ov013_020fa758();
    s32 func_ov013_020fac8c();
    void func_ov013_020fade4(s32 a, s32 b, s32 c, s32 d, s32 e);
    void func_ov013_020faeac();
    void func_ov013_020faf54();
    void func_ov013_020faf98(u8 a);
    void func_ov013_020fafb4(u8 a);
    s32 func_ov013_020ff9e4(s32 a, s32 b);
    void func_ov013_02100398(u16 *a);
    void func_ov013_021009ac(u16 *a);
    void func_ov013_02100f94();
    void func_ov013_02101260();
    void func_ov013_021013d0(u32 a);
    void func_ov013_0210153c(u32 a, u16 *b);
    void func_ov013_021016b4(u32 a, u16 *b, s32 c);
    void func_ov013_02101878(u32 a);
    void func_ov013_021019e4();
    void func_ov013_02101a1c();
    void func_ov013_02101a54();
    void func_ov013_02101a98();
    void func_ov013_02101adc();
    void func_ov013_02101b18();
    void func_ov013_0210214c();
    void func_ov013_02102c84(s32 a);
    void func_ov013_02102ee8(const u8 *a, s16 b, s32 c);

    /* 0034 */ UnkStruct_02064648 mUnk_0034;
    /* 003c */ UnkStruct_0202b57c mUnk_003c;
    /* 008c */ UnkStruct_020b7ac8 mUnk_008c;
    /* 009c */ UnkStruct_020b7ac8 mUnk_009c;
    /* 00ac */ UnkStruct_020b4d5cB mUnk_00ac;
    /* 00f0 */ Unk02007340B mUnk_00f0;
    /* 010c */ UnkStruct_020b4d5cB mUnk_010c;
    /* 0150 */ Unk02007340B mUnk_0150;
    /* 016c */ Unk020f46b4C mUnk_016c;
    /* 0198 */ Unk02048accJ mUnk_0198;
    /* 01ac */ Unk02048accF mUnk_01ac;
    /* 0294 */ Unk02048accE mUnk_0294;
    /* 02a0 */ Unk020f46b0 mUnk_02a0;
    /* 1228 */ Unk020f1898B mUnk_1228;
    /* 1238 */ u8 pad_1238[0x4f80];
    /* 61b8 */ Unk02096248 mUnk_61b8;
    /* 61dc */ Unk020f4fd0B mUnk_61dc;
    /* 61e0 */ UnkStruct_02097f74 mUnk_61e0;
    /* 6210 */ Unk020f4754B mUnk_6210;
    /* 627c */ UnkStruct_0209a610 *mUnk_627c;
    /* 6280 */ u16 mUnk_6280[5][12];
    /* 62f8 */ u8 pad_62f8[0x108];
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
    /* b41c */ Unk0202c330 mUnk_b41c;
    /* b444 */ Unk0202c330 mUnk_b444;
    /* b46c */ Unk0202c330 mUnk_b46c;
    /* b494 */ Unk0202c330 mUnk_b494;
    /* b4bc */ Unk0202c330 mUnk_b4bc;
    /* b4e4 */ Unk0202c330 mUnk_b4e4;
    /* b50c */ Unk0202c330 mUnk_b50c;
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
    /* b61c */ UnkStruct_ov013_020fa3a0 *mUnk_b61c;
    /* b620 */ UnkStruct_ov013_020fa3a0 *mUnk_b620;
    /* b624 */ Unk020295fc *mUnk_b624;
    /* b628 */ Unk020295fc *mUnk_b628;
    /* b62c */ UnkStruct_0208ddd4 *mUnk_b62c;
    /* b630 */ s32 mUnk_b630;
    /* b634 */ s32 mUnk_b634;
    /* b638 */ s32 mUnk_b638;
    /* b63c */ s32 mUnk_b63c;
    /* b640 */ s32 mUnk_b640;
    /* b644 */ s32 mUnk_b644;
    /* b648 */ UnkStruct_02105468 mUnk_b648;
    /* b678 */ UnkStruct_02106a30 mUnk_b678;
    /* b688 */ UnkStruct_02105e88 mUnk_b688;
    /* bc18 */ UnkStruct_02105784 mUnk_bc18;
    /* bc30 */ Unk020b2bfc *mUnk_bc30;
    /* bc34 */ void *mUnk_bc34;
    /* bc38 */ u16 *mUnk_bc38;
    /* bc3c */ s32 mUnk_bc3c;
    /* bc40 */ s32 mUnk_bc40;
    /* bc44 */ void *mUnk_bc44;
    /* bc48 */ u8 *mUnk_bc48;
    /* bc4c */ u32 mUnk_bc4c;
    /* bc50 */ u8 mUnk_bc50;
    /* bc51 */ u8 pad_bc51[0x3];
    /* bc54 */ void *mUnk_bc54;
    /* bc58 */ void *mUnk_bc58;
    /* bc5c */ void *mUnk_bc5c;
    /* bc60 */ s32 mUnk_bc60;
    /* bc64 */ u8 mUnk_bc64;
    /* bc65 */ u8 pad_bc65;
    /* bc66 */ u16 mUnk_bc66[101];
    /* bd30 */ u16 **mUnk_bd30;
    /* bd34 */ s32 mUnk_bd34[8];
    /* bd54 */ u8 mUnk_bd54;
    /* bd55 */ u8 pad_bd55[0x3];
    /* bd58 */ u32 *mUnk_bd58;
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
    /* bd74 */ s8 mUnk_bd74;
    /* bd75 */ u8 pad_bd75[0x3];
    /* bd78 */ u32 mUnk_bd78;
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

extern UnkStruct_021033d4 *data_ov013_021083e0;
extern Unk0210922c data_ov013_0210702c;
extern Vec4 data_ov013_02107038;
extern Vec4 data_ov013_02107048;
extern u8 data_ov013_02108050[];
extern u8 data_ov013_02107060[];
extern u8 data_ov013_0210711c[];
extern u8 data_ov013_02107ea0[];
extern u8 data_ov013_021074dc[];
extern u8 data_ov013_02107eb0[];
extern u8 data_ov013_02107ec8[];
extern u8 data_ov013_02107f10[];
extern u8 data_ov013_02107ee0[];
extern u8 data_ov013_02107ef8[];
extern u8 data_ov013_021072a8[];

void func_ov013_020fa848(UnkStruct_021033d4 *a, s32 b, s32 c, u16 **d);
s32 func_ov013_020ffa38(UnkStruct_021033d4 *a, s32 b, s32 c);
void func_ov013_0210153c(UnkStruct_021033d4 *a, s32 b, u16 *c);
void func_ov013_0210214c(UnkStruct_021033d4 *a);
s32 func_ov013_02104b70(void *a, u16 *b, s16 c, s16 d);
void func_ov013_02100b00(UnkStruct_021033d4 *a, u16 *b);
void func_ov013_020ffaec(UnkStruct_021033d4 *a);
void *func_ov013_02104e70(void *a, u8 b);
void func_ov013_02104e0c(void *a);
void func_ov013_020fabac(UnkStruct_021033d4 *a, s32 b, u16 **c);
void func_ov013_020faeec(UnkStruct_021033d4 *a);
void func_ov013_020faf54(UnkStruct_021033d4 *a);
void func_ov013_020ffc40(UnkStruct_021033d4 *a, s32 b);
void func_ov013_020fff18(UnkStruct_021033d4 *a, s32 b, s32 c);
void func_ov013_021004f0(UnkStruct_021033d4 *a, u16 *b);
void func_ov013_02100648(UnkStruct_021033d4 *a, s32 b);
void func_ov013_02100858(UnkStruct_021033d4 *a, u16 *b);
void func_ov013_02100cc0(UnkStruct_021033d4 *a);
void func_ov013_021019e4(UnkStruct_021033d4 *a);
void func_ov013_02101a98(UnkStruct_021033d4 *a);
void func_ov013_02101adc(UnkStruct_021033d4 *a);
void func_ov013_02101b54(UnkStruct_021033d4 *a);
void func_ov013_02101b94(UnkStruct_021033d4 *a);
void func_ov013_02101bc8(UnkStruct_021033d4 *a);
void func_ov013_02101c38(UnkStruct_021033d4 *a, s32 b, s32 c);
void func_ov013_02101c6c(UnkStruct_021033d4 *a);
void func_ov013_02101d70(UnkStruct_021033d4 *a);
void func_ov013_02101ff8(UnkStruct_021033d4 *a, u32 b, s32 c, s32 d, u8 e);
void func_ov013_02102964(UnkStruct_021033d4 *a, s32 b);
void func_ov013_021055fc(void *a, s32 b);


extern Unk021074ac data_ov013_021074ac[];
