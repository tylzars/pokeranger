#pragma once

#include "types.h"
#include "main/code_02007048.h"
#include "main/code_0201f150.h"
#include "main/code_020b7ac8.h"
#include "main/code_02003260.h"
#include "main/code_0202c330.h"
#include "main/code_02064648.h"
#include "main/code_02097f4c.h"
#include "main/code_020aee8c.h"
#include "main/code_02063534.h"
#include "main/code_02098a3c.h"
#include "main/code_02088c34.h"
#include "main/code_0207208c.h"
#include "main/code_0202ad04.h"
#include "main/code_02072d54.h"
#include "main/code_02007340.h"
#include "main/code_02070808.h"
#include "main/code_0208eebc.h"

class NameselectSetString {
public:
    class NameselectCursor : public Billboard {
    public:
        static void *operator new(unsigned long a) {
            return ::operator new(a);
        }
        static void operator delete(void *a) {
            ::operator delete(a);
        }
        NameselectCursor(Unk02007048B *b);
        virtual ~NameselectCursor();
        void func_ov005_020fc8f0(s8 a, s32 b, s32 c, s32 d, s8 e);
        void func_ov005_020fc968();
        void func_ov005_020fc9a4();

        /* 2b0 */ s8 mUnk_2b0;
        /* 2b1 */ s8 mUnk_2b1;
        /* 2b2 */ u8 mUnk_2b2;
    };

    NameselectSetString(s32 a);
    ~NameselectSetString();
    void func_ov005_020fcea0(s32 a);

    /* 00 */ UnkStruct_020b7ac8 mUnk_00;
    /* 10 */ NameselectCursor *mUnk_10;
    /* 14 */ NameselectCursor *mUnk_14;
    /* 18 */ NameselectCursor *mUnk_18;
    /* 1c */ void *mUnk_1c;
    /* 20 */ s8 mUnk_20;
    /* 21 */ s8 mUnk_21;
    /* 22 */ s8 mUnk_22;
    /* 23 */ u8 mUnk_23;
    /* 24 */ u8 mUnk_24;
    /* 25 */ u8 mUnk_25;
    /* 26 */ u8 pad_26[0x2];
};

void func_ov005_020fcab0(NameselectSetString *a);
s32 func_ov005_020fcac8(NameselectSetString *a, u16 *b);

class NameselectPlayerS : public Billboard {
public:
    class SubEffect : public Billboard {
    public:
        static void *operator new(unsigned long a) {
            return ::operator new(a);
        }
        static void operator delete(void *a) {
            ::operator delete(a);
        }
        SubEffect(Unk02007048B *a);
        virtual ~SubEffect();
    };

    NameselectPlayerS(u8 a);
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    static void operator delete(void *a) {
        ::operator delete(a);
    }
    virtual ~NameselectPlayerS();

    /* 2b0 */ void *mUnk_2b0;
    /* 2b4 */ SubEffect *mUnk_2b4;
    /* 2b8 */ UnkStruct_020b7ac8 mUnk_2b8;
    /* 2c8 */ s32 mUnk_2c8;
    /* 2cc */ s8 mUnk_2cc;
    /* 2cd */ u8 mUnk_2cd;
    /* 2ce */ u8 pad_2ce[0x2];
    /* 2d0 */ Unk02007048B *mUnk_2d0[4];
};

void func_ov005_020fd03c(NameselectPlayerS::SubEffect *a);
void func_ov005_020fd08c(NameselectPlayerS *a, s32 b);
void func_ov005_020fd148(NameselectPlayerS *a);
void func_ov005_020fd190(NameselectPlayerS *a);

class NameselectPlayer : public Billboard {
public:
    NameselectPlayer(u8 a);
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    static void operator delete(void *a) {
        ::operator delete(a);
    }
    virtual ~NameselectPlayer();

    /* 2b0 */ void *mUnk_2b0;
};

void func_ov005_020fd468(NameselectPlayer *a);
void func_ov005_020fd4a0(NameselectPlayer *a);

class ModeNameselectInit : public Mode {
public:
    static void operator delete(void *a) {
        ::operator delete(a);
    }
    ModeNameselectInit();
    virtual ~ModeNameselectInit();
};

struct Unk020700dc;

void func_ov005_020fc8d8();

class MenuNameselectBase : public MenuBase {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    MenuNameselectBase(const Unk020737c8D &a);
    virtual ~MenuNameselectBase();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4() = 0;
    virtual s32 func_v5() = 0;
    virtual s32 func_v6() = 0;
    virtual s32 func_v7() = 0;
    virtual s32 func_v8(Unk020700dc *a) = 0;
    virtual s32 func_v9() = 0;
    virtual void func_v10() = 0;
    virtual void func_v11() = 0;
    virtual void func_v12() = 0;
    virtual void func_v13() = 0;
    virtual void func_v14() = 0;
    virtual void func_v15() = 0;
    virtual void func_v16() = 0;
    virtual void func_v17() = 0;
    virtual s32 func_v18() = 0;
    virtual s32 func_v19() = 0;
    virtual void func_v20() = 0;
    virtual void func_v21() = 0;
    virtual void func_v22() = 0;
    virtual void func_v23() = 0;
    virtual void func_v24() = 0;
    virtual void func_v25() = 0;
    virtual s32 func_v26() = 0;

    void func_ov005_020fb75c();

    /* 0042 */ u8 pad_0042[0x2];
    /* 0044 */ u32 mUnk_0044[0x160];
    /* 05c4 */ Unk02096248 mUnk_05c4;
    /* 05e8 */ u8 mUnk_05e8[0x800];
    /* 0de8 */ u8 mUnk_0de8[0x800];
    /* 15e8 */ void *mUnk_15e8;
    /* 15ec */ void *mUnk_15ec;
    /* 15f0 */ Bg mUnk_15f0;
    /* 1618 */ Bg mUnk_1618;
};

struct Unk02097f4cB : public Unk02097f4c {
    Unk02097f4cB() {
        func_0209892c(this);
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

class UnkStruct_020fbf4cC {
public:
    virtual ~UnkStruct_020fbf4cC();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(Unk020700dc *a);
};

class ModeNameselect : public ModeNameselectInit {
public:
    ModeNameselect();
    virtual ~ModeNameselect();
    virtual UnkStruct_0201e8d0B *func_v118();
    virtual void func_v119();
    void func_ov005_020fbdbc(s32 a);

    /* 034 */ UnkStruct_02064648 mUnk_34;
    /* 03c */ BgMgr mUnk_3c;
    /* 08c */ Unk020f4fd0 mUnk_8c;
    /* 090 */ Unk02097f4cB mUnk_90;
    /* 0bc */ UnkStruct_02097f74 mUnk_bc;
    /* 0ec */ Unk020f4754B mUnk_ec;
    /* 158 */ HSN::HeapExpBuf mUnk_158;
    /* 190 */ UnkStruct_020fbf4cC *mUnk_190;
    /* 194 */ u8 mUnk_194[0x1000];
    /* 1194 */ u8 *mUnk_1194;
    /* 1198 */ u8 *mUnk_1198;
    /* 119c */ Bg mUnk_119c;
    /* 11c4 */ Bg mUnk_11c4;
    /* 11ec */ u8 *mUnk_11ec;
    /* 11f0 */ Obj *mUnk_11f0;
    /* 11f4 */ u8 *mUnk_11f4;
    /* 11f8 */ Obj *mUnk_11f8;
};

typedef struct Unk020fd690 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
} Unk020fd690;

struct Unk020fd6c4 {
    /* 00 */ const char *mUnk_00;
    /* 04 */ const char *mUnk_04;
};

struct Unk020fd6e4 {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
};

class UnkStruct_020faa88B : public UnkStruct_020b4d5c {
public:
    UnkStruct_020faa88B() {
        func_02007340(&mUnk_44);
    }

    /* 44 */ u32 mUnk_44;
};

class MenuNameselectConfirm : public MenuBase {
public:
    MenuNameselectConfirm(const Unk020737c8D &a);
    virtual ~MenuNameselectConfirm();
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
    /* 104c */ Bg mUnk_104c;
    /* 1074 */ Bg mUnk_1074;
    /* 109c */ MessageWindow *mUnk_109c;
    /* 10a0 */ UnkStruct_0208eebc mUnk_10a0;
    /* 1110 */ UnkStruct_020faa88B mUnk_1110;
    /* 1158 */ u8 pad_1158[0x18];
    /* 1170 */ NameselectPlayer *mUnk_1170;
    /* 1174 */ s32 mUnk_1174;
    /* 1178 */ u8 mUnk_1178;
};

class MenuNameselectInput : public MenuBase {
public:
    MenuNameselectInput(const Unk020737c8D &a);
    virtual ~MenuNameselectInput();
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
    /* 104c */ Bg mUnk_104c;
    /* 1074 */ Bg mUnk_1074;
    /* 109c */ MessageWindow *mUnk_109c;
    /* 10a0 */ NameselectSetString mUnk_10a0;
    /* 10c8 */ UnkStruct_020faa88B mUnk_10c8;
    /* 1110 */ u8 pad_1110[0x18];
    /* 1128 */ NameselectPlayerS *mUnk_1128;
    /* 112c */ s16 mUnk_112c;
    /* 112e */ u16 mUnk_112e[16];
    /* 114e */ u8 mUnk_114e;
    /* 114f */ u8 mUnk_114f;
};

class MenuNameselectFirst : public MenuNameselectBase {
public:
    MenuNameselectFirst(const Unk020737c8D &a) : MenuNameselectBase(a), mUnk_1640(120), mUnk_1644(0) {}
    virtual ~MenuNameselectFirst();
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

class MenuNameselectFinish : public MenuNameselectBase {
public:
    MenuNameselectFinish(const Unk020737c8D &a);
    virtual ~MenuNameselectFinish();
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
    /* 1644 */ Obj *mUnk_1644;
    /* 1648 */ UnkStruct_020b7ac8 mUnk_1648;
    /* 1658 */ s32 mUnk_1658;
    /* 165c */ s32 mUnk_165c;
    /* 1660 */ u8 mUnk_1660;
};
