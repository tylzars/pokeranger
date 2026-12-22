#pragma once

#include "types.h"
#include "main/code_020295fc.h"
#include "main/code_0202ad04.h"
#include "main/code_0206facc.h"

class CommuAntennaObj : public Obj {
public:
    static void operator delete(void *a) {
        ::operator delete(a);
    }
    CommuAntennaObj(u16 a) : Obj(a) {
        mUnk_4c = 0;
        mUnk_4d = 0;
    }
    virtual ~CommuAntennaObj() {}
    void func_ov013_02106eb8(u8 a);
    virtual void vfunc_08();

    /* 4c */ u8 mUnk_4c;
    /* 4d */ u8 mUnk_4d;
};

inline BgMgrBase::~BgMgrBase() {}

inline BgMgr::~BgMgr() {
    data_020f3988 = 0;
}

#include "ov015/code_02108400.h"

struct Unk0210922c;

struct Unk020fa500B {
    /* 00 */ u8 pad_00[0x10];
    /* 10 */ s32 mUnk_10;
    /* 14 */ u32 mUnk_14;
    /* 18 */ s32 mUnk_18;
};

struct Unk0210922c {
    /* 0x00 */ Unk0210a210B mUnk_00;
    /* 0x04 */ u16 *mUnk_04;
    /* 0x08 */ u16 *mUnk_08;
};

#include "main/code_0201f150.h"

void func_ov013_02106f20(u32 a);

class ModeCommuInit : public Mode {
public:
    ModeCommuInit();
    virtual ~ModeCommuInit();
};

#include "main/code_0206fd84.h"

class UnkStruct_0208e818B : public UnkStruct_0208e818 {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
};

struct Unk021075d0 {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u32 mUnk_04;
};

#include "main/code_02096248.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "file_archive_access_7.h"
#include "main/code_02003260.h"

#include "sound_archive_load.h"

static inline u32 func_ov013_02101c6c_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

struct Unk021074ac {
    /* 00 */ const char *mUnk_00;
    /* 04 */ const char *mUnk_04;
};

#include "main/code_02007048.h"

class Unk020519ccH;

class CommuSetString {
public:
    class CommuCursor;
    class CommuCursorSub;
};

class CommuEggCtrl {
public:
    class CommuEgg;
};

class CommuMachineCtrl {
public:
    class CommuMachine;
};

class CommuCharCtrl {
public:
    class CommuChar;
};

class CommuSetString::CommuCursorSub : public Obj {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    CommuCursorSub(u8 *a);
    virtual ~CommuCursorSub();
};

class CommuSetString::CommuCursor : public Billboard {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    CommuCursor(Unk02007048B *a);
    virtual ~CommuCursor();
    void func_ov013_02104918(u8 a, s32 b, s32 c, s32 d, s8 e);
    void func_ov013_021049b0();
    void func_ov013_021049ec(s32 a);

    /* 2b0 */ s16 mUnk_2b0;
    /* 2b2 */ s16 mUnk_2b2;
    /* 2b4 */ s16 mUnk_2b4;
    /* 2b6 */ s8 mUnk_2b6;
    /* 2b7 */ s8 mUnk_2b7;
    /* 2b8 */ u8 mUnk_2b8;
};

void func_ov013_02104878();
void func_ov013_02104890(Obj *a, s8 b, s32 c, s32 d);

#include "main/code_020b7ac8.h"

class UnkStruct_021048b0 {
public:
    UnkStruct_021048b0(u8 a);
    ~UnkStruct_021048b0();
    void func_ov013_02104b64();
    s32 func_ov013_02104b70(u16 *a, s32 b, s32 c);
    void func_ov013_02104df8();

    /* 00 */ UnkStruct_020b7ac8 mUnk_00;
    /* 10 */ CommuSetString::CommuCursor *mUnk_10;
    /* 14 */ CommuSetString::CommuCursorSub *mUnk_14;
    /* 18 */ CommuSetString::CommuCursorSub *mUnk_18;
    /* 1c */ CommuSetString::CommuCursorSub *mUnk_1c;
    /* 20 */ void *mUnk_20;
    /* 24 */ void *mUnk_24;
    /* 28 */ s8 mUnk_28;
    /* 29 */ s8 mUnk_29;
    /* 2a */ u8 mUnk_2a;
    /* 2b */ u8 mUnk_2b;
    /* 2c */ s8 mUnk_2c;
};

class CommuScrollBarCtrl : public UnkStruct_020eb828 {
public:
    class CommuArrowObj : public UnkStruct_0206fe3c {
    public:
        static void operator delete(void *a) {
            ::operator delete(a);
        }
        CommuArrowObj(u16 a) : UnkStruct_0206fe3c(a) {
            mUnk_70 = 0;
        }
        CommuArrowObj(CommuArrowObj &a) : UnkStruct_0206fe3c(a) {
            mUnk_70 = a.mUnk_70;
        }
        virtual ~CommuArrowObj() {}
        virtual void vfunc_08();
        void func_ov013_021054b0();

        /* 70 */ s32 mUnk_70;
    };

    CommuScrollBarCtrl(s32 a);
    ~CommuScrollBarCtrl();
    virtual void func_v0();
    virtual void func_v1(s32 a);
    virtual void func_v2(s32 a, s32 b);
    virtual void func_v3();
    virtual s32 func_v4(s32 a, s32 b);
    virtual s32 func_v5(u32 a, u32 b);

    /* 1c */ void *mUnk_1c;
    /* 20 */ CommuArrowObj *mUnk_20[4];
};

struct Unk02007048B;

class UnkStruct_02105784 {
public:
    UnkStruct_02105784();
    ~UnkStruct_02105784();
    void func_ov013_02105618(s32 a);
    void func_ov013_021054e4(s32 a);
    void func_ov013_02105500(s32 a, s32 b);
    void func_ov013_02105664();
    void func_ov013_02105680();
    void func_ov013_021055fc(s32 b);

    /* 00 */ void *mUnk_00;
    /* 04 */ Unk02007048B *mUnk_04[2];
    /* 0c */ CommuEggCtrl::CommuEgg *mUnk_0c[2];
    /* 14 */ u8 mUnk_14[2];
    /* 16 */ u8 mUnk_16[2];
};

struct Unk0210570cB {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
};

class CommuEggCtrl::CommuEgg : public Billboard {
public:
    CommuEgg(u8 a);
    virtual ~CommuEgg() {}
    void func_ov013_02105858();
    void func_ov013_021059c8(s32 a);
    void func_ov013_02105a88(s32 a);
    void func_ov013_02105aac(Unk02007048B *a);
    void func_ov013_02105b1c();
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    void func_ov013_021059fc(s32 a, s32 b);
    void func_ov013_02105a24(s32 a, s32 b, s32 c);
    void func_ov013_02105a68(s32 a, s32 b);
    void func_ov013_02105adc();

    /* 2b0 */ Unk0210570cB *mUnk_2b0;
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
    /* 302 */ s16 mUnk_302;
    /* 304 */ u8 mUnk_304;
    /* 305 */ u8 mUnk_305;
};

class CommuMachineCtrl::CommuMachine : public Billboard {
public:
    CommuMachine(s32 a);
    virtual ~CommuMachine();
    void func_ov013_02105d88(s32 a, s32 b);
    void func_ov013_02105ef4(s32 a);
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

    /* 000 */ CommuMachineCtrl::CommuMachine mUnk_00;
    /* 2c8 */ CommuMachineCtrl::CommuMachine mUnk_2c8;
};

struct Unk020b2bfc;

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
    /* 04 */ CommuCharCtrl::CommuChar *mUnk_04[2];
    /* 0c */ u8 mUnk_0c[2];
    /* 0e */ u8 mUnk_0e[2];
};

class CommuCharCtrl::CommuChar : public Billboard {
public:
    CommuChar(s32 a);
    virtual ~CommuChar();
    void func_ov013_02106b00(s32 a);
    void func_ov013_02106bc0(s8 a);
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    void func_ov013_02106be8();
    void func_ov013_02106c2c();
    s32 func_ov013_02106a84(s32 a, s32 b);
    void func_ov013_02106b24(s32 b, s32 c, s32 d);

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

class ModeCommu;

#include "main/code_02014158.h"
#include "main/code_0202c330.h"
#include "main/code_02064648.h"
#include "main/code_02097f4c.h"
#include "main/code_02053f40.h"
#include "main/code_020147d4.h"
#include "main/code_02096af4.h"
#include "main/code_02098a3c.h"
#include "main/code_020697bc.h"

struct Unk0202ba08B;
class CursorObjBase;
class SubTextureObj;
class UnkStruct_0208e818;

struct Unk020fa500B;
class CommuAntennaObj;

struct Unk020f46b4C : public Unk020f46b4 {
    Unk020f46b4C() {
        func_02069824(this);
    }
    ~Unk020f46b4C() {
        func_02069804(this);
    }

    /* 08 */ u8 pad_08[0x24];
};

struct Unk020f1898B : public Unk020f1898 {
    Unk020f1898B() {
        func_020147d4(this);
    }
    ~Unk020f1898B() {
        func_020147b4((Unk020147b4A *) this);
    }
};

struct Unk020f4754B : public Unk020f4754 {
    Unk020f4754B() {
        func_02098fac(this);
    }
    ~Unk020f4754B() {
        func_02098f18(this);
    }
};

class ModeCommu : public ModeCommuInit {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    ModeCommu();
    virtual ~ModeCommu();
    virtual UnkStruct_0201e8d0B *func_v118();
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
    void func_ov013_02102ee8(const char *a, s16 b, s32 c);
    void func_ov013_020fa440();
    s32 func_ov013_020fa61c();
    void func_ov013_020fa788(s32 b);
    void func_ov013_020fa848(s32 b, s32 c, u16 **d);
    void func_ov013_020fabac(s32 b, u16 **c);
    void func_ov013_020faeec();
    UnkStruct_0201e8d0B *func_ov013_020faff0(s32 b, s32 c);
    UnkStruct_0201e8d0B *func_ov013_020fb2ac(s32 b, s32 c);
    UnkStruct_0201e8d0B *func_ov013_020fb490(s32 b, s32 c);
    UnkStruct_0201e8d0B *func_ov013_020fb840(s32 b, s32 c);
    UnkStruct_0201e8d0B *func_ov013_020fbebc(s32 b, s32 c);
    UnkStruct_0201e8d0B *func_ov013_020fc504(s32 b, s32 c);
    UnkStruct_0201e8d0B *func_ov013_020fcb10(s32 b, s32 c);
    UnkStruct_0201e8d0B *func_ov013_020fd164(s32 b, s32 c);
    UnkStruct_0201e8d0B *func_ov013_020fd3dc(s32 b, s32 c);
    UnkStruct_0201e8d0B *func_ov013_020fd4c4(s32 b, s32 c);
    UnkStruct_0201e8d0B *func_ov013_020fd61c(s32 b, s32 c);
    UnkStruct_0201e8d0B *func_ov013_020fd7b0(s32 b, s32 c);
    UnkStruct_0201e8d0B *func_ov013_020fdb10(s32 b, s32 c);
    UnkStruct_0201e8d0B *func_ov013_020fdcec(s32 b, s32 c);
    UnkStruct_0201e8d0B *func_ov013_020fe158(s32 b, s32 c);
    UnkStruct_0201e8d0B *func_ov013_020fe45c(s32 b, s32 c);
    UnkStruct_0201e8d0B *func_ov013_020fe7e4(s32 b, s32 c);
    UnkStruct_0201e8d0B *func_ov013_020feab8(s32 b, s32 c);
    UnkStruct_0201e8d0B *func_ov013_020ff10c(s32 b, s32 c);
    void func_ov013_020ff848();
    void func_ov013_020ff89c();
    void func_ov013_020ff940();
    s32 func_ov013_020ffa38(s32 b, s32 c);
    s32 func_ov013_020ffa98(s32 b, s32 c);
    void func_ov013_020ffaec();
    void func_ov013_020ffc40(s32 b);
    void func_ov013_020fff18(s32 b, s32 c);
    void func_ov013_021000f4(s32 b);
    void func_ov013_021004f0(u16 *b);
    void func_ov013_02100648(s32 b);
    void func_ov013_02100858(u16 *b);
    void func_ov013_02100b00(u16 *b);
    void func_ov013_02100cc0();
    void func_ov013_02101b54();
    void func_ov013_02101b94();
    void func_ov013_02101bc8();
    void func_ov013_02101c04();
    void func_ov013_02101c38(s32 b, s32 c);
    void func_ov013_02101c6c();
    void func_ov013_02101d70();
    void func_ov013_02101e78();
    void func_ov013_02101ff8(u32 b, s32 c, s32 d, u32 e);
    void func_ov013_02102278();
    void func_ov013_021023dc();
    void func_ov013_02102570();
    void func_ov013_02102964(s32 b);
    void func_ov013_021029d0();
    void func_ov013_02102af8();
    void func_ov013_02102e28(const char *b);
    void func_ov013_02102fd0(u32 b);

    /* 0034 */ UnkStruct_02064648 mUnk_0034;
    /* 003c */ BgMgr mUnk_003c;
    /* 008c */ UnkStruct_020b7ac8 mUnk_008c;
    /* 009c */ UnkStruct_020b7ac8 mUnk_009c;
    /* 00ac */ UnkStruct_020e4be8 mUnk_00ac;
    /* 010c */ UnkStruct_020e4be8 mUnk_010c;
    /* 016c */ Unk020f46b4C mUnk_016c;
    /* 0198 */ Unk02048accJ mUnk_0198;
    /* 01ac */ Unk02048accF mUnk_01ac;
    /* 0294 */ Unk02048accE mUnk_0294;
    /* 02a0 */ Unk020f46b0 mUnk_02a0;
    /* 1228 */ Unk020f1898B mUnk_1228;
    /* 1238 */ u8 pad_1238[0x4f80];
    /* 61b8 */ Unk02096248 mUnk_61b8;
    /* 61dc */ Unk020f4fd0 mUnk_61dc;
    /* 61e0 */ UnkStruct_02097f74 mUnk_61e0;
    /* 6210 */ Unk020f4754B mUnk_6210;
    /* 627c */ MessageWindow *mUnk_627c;
    /* 6280 */ u16 mUnk_6280[5][12];
    /* 62f8 */ u8 pad_62f8[0x108];
    /* 6400 */ u8 mUnk_6400[0x1000];
    /* 7400 */ u8 mUnk_7400[0x800];
    /* 7c00 */ u8 mUnk_7c00[0x400];
    /* 8000 */ u8 pad_8000[0x400];
    /* 8400 */ u8 mUnk_8400[0x1000];
    /* 9400 */ u8 mUnk_9400[0x1000];
    /* a400 */ u8 mUnk_a400[0x800];
    /* ac00 */ u8 mUnk_ac00[0x800];
    /* b400 */ void *mUnk_b400;
    /* b404 */ void *mUnk_b404;
    /* b408 */ void *mUnk_b408;
    /* b40c */ void *mUnk_b40c;
    /* b410 */ void *mUnk_b410;
    /* b414 */ void *mUnk_b414;
    /* b418 */ void *mUnk_b418;
    /* b41c */ Bg mUnk_b41c;
    /* b444 */ Bg mUnk_b444;
    /* b46c */ Bg mUnk_b46c;
    /* b494 */ Bg mUnk_b494;
    /* b4bc */ Bg mUnk_b4bc;
    /* b4e4 */ Bg mUnk_b4e4;
    /* b50c */ Bg mUnk_b50c;
    /* b534 */ Unk0202ba08B *mUnk_b534;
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
    /* b5d8 */ CursorObjBase *mUnk_b5d8[3];
    /* b5e4 */ CursorObjBase *mUnk_b5e4[5];
    /* b5f8 */ CursorObjBase *mUnk_b5f8;
    /* b5fc */ CursorObjBase *mUnk_b5fc;
    /* b600 */ CursorObjBase *mUnk_b600;
    /* b604 */ Obj *mUnk_b604[5];
    /* b618 */ CommuAntennaObj *mUnk_b618;
    /* b61c */ CommuAntennaObj *mUnk_b61c;
    /* b620 */ Obj *mUnk_b620;
    /* b624 */ Obj *mUnk_b624;
    /* b628 */ Obj *mUnk_b628;
    /* b62c */ SubTextureObj *mUnk_b62c;
    /* b630 */ s32 mUnk_b630;
    /* b634 */ s32 mUnk_b634;
    /* b638 */ s32 mUnk_b638;
    /* b63c */ s32 mUnk_b63c;
    /* b640 */ s32 mUnk_b640;
    /* b644 */ s32 mUnk_b644;
    /* b648 */ CommuScrollBarCtrl mUnk_b648;
    /* b678 */ UnkStruct_02106a30 mUnk_b678;
    /* b688 */ UnkStruct_02105e88 mUnk_b688;
    /* bc18 */ UnkStruct_02105784 mUnk_bc18;
    /* bc30 */ Unk020b2bfc *mUnk_bc30;
    /* bc34 */ UnkStruct_021048b0 *mUnk_bc34;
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
