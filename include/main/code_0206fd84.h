#pragma once

#include "types.h"

struct MenuMgr;

typedef struct Unk020701d0 {
    /* 00 */ u8 pad_00[0xa8];
    /* a8 */ void *mUnk_a8;
} Unk020701d0;

void func_020701d0(MenuMgr *p, s32 q, s32 r);

#include "main/code_02091280.h"

struct MenuMgr;
struct Unk020f4734;
extern char data_020ead1c[];
extern char data_020ead2c[];
extern char data_020ead60[];

void func_020701e4(MenuMgr *a);
void func_02070208(MenuMgr *a, s32 b, s32 c);
void func_02070318(MenuMgr *a, s32 b);
void func_02070418(MenuMgr *a, s32 b, const char *c, s32 d);
void func_02070578(MenuMgr *a, s32 b, s32 c);
void func_020706f4(MenuMgr *a);
void func_02070700(MenuMgr *a, s32 b, s32 c);
void func_02070750(MenuMgr *a);
void func_02070788(MenuMgr *a);
void func_02070798(MenuMgr *a, s32 b);
void func_020707c8(MenuMgr *a);

typedef struct Unk020f4734B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ void **mUnk_08;
    /* 0c */ u8 pad_0c[0x4];
    /* 10 */ void *mUnk_10;
    /* 14 */ u16 mUnk_14;
    /* 16 */ u16 mUnk_16;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ Unk020f4734C mUnk_20[4];
} Unk020f4734B;

extern Unk020f4734 *data_020f4734;

struct MenuMgr;
class Unk020f4724B;

// Declared here until the code that defines them is added.
void func_02070808(MenuMgr *a, s32 b);
void func_02070814(MenuMgr *a, s32 b);
void func_02070820(MenuMgr *a, s32 b);
void func_0207082c(MenuMgr *a, s32 b);
void func_02070838(MenuMgr *a);
void func_0207085c(MenuMgr *a);
void func_02070878(MenuMgr *a, s32 b);
void func_02070884(MenuMgr *a, s32 b);
void func_0207089c(MenuMgr *a, s32 b, s32 c);
int func_020708b0(MenuMgr *a);
int func_020708cc(MenuMgr *a, s32 b, s32 c);
int func_020708f0(MenuMgr *a);
int func_02070920(MenuMgr *a);
void func_02070950(MenuMgr *a);
int func_02070968(MenuMgr *a);
void func_020709c4(MenuMgr *a, s32 b);
void func_020709e4(MenuMgr *a, s32 b, s32 c, s32 d, u8 e);
void func_02070a8c(MenuMgr *a, s32 b, s32 c, s32 d, u8 e);
void func_02070aac(MenuMgr *a, s32 b, s32 c, s32 d, u8 e);
void func_02070bfc(MenuMgr *a);
void func_02070c4c(MenuMgr *a, s32 b);
void func_02070c74(MenuMgr *a, s32 b);
void func_02070c90(MenuMgr *a, s32 b, s32 *c);
void func_02070fc4(MenuMgr *a, s32 b);

struct Unk020737c8D {
    /* 00 */ u32 mUnk_00;
    /* 04 */ s16 mUnk_04;
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ u8 pad_0c[0x13];
    /* 1f */ u8 mUnk_1f;
    /* 20 */ u8 mUnk_20;
    /* 21 */ u8 mUnk_21;
    /* 22 */ u8 mUnk_22;
    /* 23 */ u8 pad_23[0x1];
};

class Unk020737c8C {
public:
    virtual void vfunc_0();
    virtual void vfunc_1(s32 a);
    virtual void vfunc_2(s32 a);
};

struct MenuMgr;
class MenuDictionary;

class Unk020f4724C {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2();
};

extern u8 data_020e89d4[];
extern u8 data_020e9024[];

void func_0207107c(MenuMgr *a, s32 b);
void func_020710ec(MenuMgr *a);
void func_02071104(MenuMgr *a);

void func_020714f8(MenuDictionary *a, s32 b);
s32 func_0207152c(MenuDictionary *a, u16 b, u16 c);

class MenuDictionary;

void func_020729b8(MenuDictionary *a, u16 *b);
void func_020721ec(MenuDictionary *a, s32 b, u16 *c);
void func_02072500(MenuDictionary *a, u16 *b);
s32 func_0207218c(MenuDictionary *a, u16 b, u16 c);
s32 func_0207211c(MenuDictionary *a, u16 b, u16 c);
void func_02072b4c(MenuDictionary *a);

struct Unk02096248B;
class MenuDictionary;

s32 func_0207208c(MenuDictionary *a, u16 b, u16 c);
void func_02072390(MenuDictionary *a);
void func_02072650(MenuDictionary *a, u16 *b);
void func_02072b10(MenuDictionary *a);
void func_02072bb8(MenuDictionary *a);

typedef struct Unk020f4fd0 {
    Unk020f4fd0();
    ~Unk020f4fd0();
    /* 00 */ Unk02096248B *mUnk_00;
} Unk020f4fd0;

extern Unk020f4fd0 *data_020f4fd0;

class MenuClearChecker;
class MenuContest;
extern char data_020ead1c[];

void func_020756c4(MenuClearChecker *a);
void func_020759fc(MenuClearChecker *a);
void func_02075bf4(MenuClearChecker *a);
s32 func_02075eac(MenuContest *a, s32 b, s32 c);

extern s32 data_020e50e0;

struct Obj;

class Unk0207890cB {
public:
    virtual ~Unk0207890cB();
};

class CaptureWinObj {
public:
    CaptureWinObj();
    CaptureWinObj(s16 a, s16 b);
    virtual ~CaptureWinObj();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();

    void func_020785e4(s32 a, s32 b, s32 c);
    void func_020785fc(const char *a);
    void func_020786c4(s32 a, s32 b);
    void func_020786ec(s32 a, s32 b, s32 c, u8 d);
    void func_02078718();

    /* 04 */ Obj *mUnk_04;
    /* 08 */ void *mUnk_08;
    /* 0c */ s16 mUnk_0c;
    /* 0e */ s16 mUnk_0e;
    /* 10 */ s16 mUnk_10;
    /* 12 */ s16 mUnk_12;
    /* 14 */ s16 mUnk_14;
    /* 16 */ s16 mUnk_16;
    /* 18 */ s16 mUnk_18;
    /* 1a */ s8 mUnk_1a;
};

struct Unk0207e554C {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ s16 mUnk_0c;
};

struct Unk0207e554B {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ s16 mUnk_04;
    /* 06 */ s16 mUnk_06;
};

extern u16 data_020e8548[];

extern s32 data_020e94d0[];
extern s32 data_020e9560[];

extern s32 data_020e9338[];

struct Unk020ea5ccB {
    /* 00 */ s16 mUnk_00;
    /* 02 */ s16 mUnk_02;
};

struct Unk020ea5c4 {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 pad_05[0x3];
    /* 08 */ Unk020ea5ccB *mUnk_08;
    /* 0c */ u32 *mUnk_0c;
};

extern u8 data_020e8600[];
extern Unk020ea5c4 data_020ea5c4[];

struct Unk020ea5cc {
    /* 00 */ Unk020ea5ccB *mUnk_00;
    /* 04 */ u8 pad_04[0xc];
};

extern u8 data_020ea5c8[];
extern Unk020ea5cc data_020ea5cc[];

struct Obj;
class TouchShadowObj;

extern char data_020eb1d8[];
extern char data_020eb1f0[];
extern char data_020eb200[];
extern char data_020eb218[];
extern char data_020eb230[];
extern char data_020eb248[];
extern char data_020eb25c[];
extern u32 data_020e88e4[];

struct Unk0207e554D {
    /* 00 */ void *mUnk_00;
    /* 04 */ u8 pad_04[0x64];
    /* 68 */ signed char mUnk_68;
    /* 69 */ u8 pad_69[0x4];
    /* 6d */ u8 mUnk_6d;
    /* 6e */ u8 pad_6e[0x2];
    /* 70 */ Obj *mUnk_70;
    /* 74 */ u8 pad_74[0xb];
    /* 7f */ u8 mUnk_7f;
    /* 80 */ u8 mUnk_80;
    /* 81 */ u8 pad_81[0x3];
    /* 84 */ TouchShadowObj *mUnk_84;
};

#include "main/code_02097f4c.h"
#include "main/code_02098a3c.h"

struct Unk020b5214B;
class MessageWindow;

typedef struct Unk020f4754 : Unk02097f4c {
    /* 2c */ u16 *mUnk_2c;
    /* 30 */ u16 mUnk_30;
    /* 32 */ u8 pad_32[0x2];
    /* 34 */ MessageWindow *mUnk_34[8];
    /* 54 */ Unk020b5214B **mUnk_54;
    /* 58 */ Unk020b5214B **mUnk_58;
    /* 5c */ Unk020b5214B **mUnk_5c;
    /* 60 */ Unk020b5214B **mUnk_60;
    /* 64 */ void *mUnk_64;
    /* 68 */ void *mUnk_68;
} Unk020f4754;

// callees without a header yet

class MenuPlayerSub;

struct Unk020893d8B {
    /* 000 */ u8 pad_000[0x9d4];
    /* 9d4 */ u32 mUnk_9d4;
};

void func_020893d8(MenuPlayerSub *a);

class MenuPlayerSub;

void func_020899f4(MenuPlayerSub *a);
void func_02089a0c(MenuPlayerSub *a);

class Unk020f4724B;
class MenuBase;

void func_0208c9d4(MenuBase *a, s32 b);
s32 func_0208cb18(void *a);
s32 func_0208cb44();
s32 func_0208cb8c(void *a);
s32 func_0208cbb8();
s32 func_0208cc18(void *a, s32 b, u16 *c);

typedef struct Unk020ea2ec {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 pad_04[4];
} Unk020ea2ec;

typedef struct Unk020ea2f0 {
    /* 00 */ s16 mUnk_00;
    /* 02 */ u8 pad_02[6];
} Unk020ea2f0;

extern Unk020ea2ec data_020ea2ec[];
extern Unk020ea2f0 data_020ea2f0[];

s32 func_0208cc4c(void *p, s32 q);

#include "main/code_020aee8c.h"
#include "main/code_020b2624.h"
#include "main/code_020b7ac8.h"

struct Obj;
class TouchObj;
class UnkStruct_0206fe3c;

struct Unk0208ccecB {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s16 mUnk_04;
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ u8 mUnk_1c;
    /* 1d */ u8 pad_1d;
    /* 1e */ u8 mUnk_1e;
    /* 1f */ u8 mUnk_1f;
    /* 20 */ u8 mUnk_20;
    /* 21 */ u8 mUnk_21;
    /* 22 */ u8 mUnk_22;
};

extern void *data_020e8c74[];
extern void *data_020e9008[];
extern void *data_020e917c[];
extern void *data_020eb828[];

// Declared here until the code that defines them is added.
void func_02090068(TouchObj *a, s32 b);

void func_0208fec8(TouchObj *a, TouchObj *b);
void func_0208ff78(TouchObj *a, u8 b, s32 c, s32 d, s32 e, s32 f, u32 g);
void func_0208ccec(Unk0208ccecB *a);

struct Unk0208cca4A {
    /* 00 */ u8 pad_00[0x32];
    /* 32 */ u8 mUnk_32;
    /* 33 */ u8 mUnk_33;
    /* 34 */ u8 pad_34[0x4];
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
};

void func_0208cca4(void *a, int b, int c, int d, int e);

class MenuCompeTimer {
public:
    MenuCompeTimer();
    virtual ~MenuCompeTimer();
    virtual void func_v2();

    /* 04 */ HSN::HeapExpBuf mUnk_04;
    /* 3c */ void *mUnk_3c;
    /* 40 */ u8 *mUnk_40;
    /* 44 */ Obj *mUnk_44[7];
    /* 60 */ signed char mUnk_60;
    /* 61 */ u8 mUnk_61;
    /* 62 */ s16 mUnk_62;
    /* 64 */ s16 mUnk_64;
};

void func_0208cd18(MenuCompeTimer *a);
void func_0208cd44(MenuCompeTimer *a);
void func_0208cd80(MenuCompeTimer *a, s32 b);
void func_0208ce24(MenuCompeTimer *a);
void func_0208cf98(MenuCompeTimer *a, s32 b);

class UnkStruct_020eb828 {
public:
    UnkStruct_020eb828(s32 a) : mUnk_04() {
        mUnk_14 = 0;
        mUnk_15 = 0;
        mUnk_16 = a;
        mUnk_17 = 0;
        mUnk_18 = 0;
        mUnk_19 = 0;
        mUnk_1a = 0;
        mUnk_1b = 0;
    }

    virtual void func_v0() = 0;
    virtual void func_v1(s32 a) = 0;
    virtual void func_v2(s32 a, s32 b) = 0;
    virtual void func_v3() = 0;
    virtual s32 func_v4(s32 a, s32 b) = 0;
    virtual s32 func_v5(u32 a, u32 b) = 0;

    /* 04 */ UnkStruct_020b7ac8 mUnk_04;
    /* 14 */ signed char mUnk_14;
    /* 15 */ signed char mUnk_15;
    /* 16 */ u8 mUnk_16;
    /* 17 */ u8 mUnk_17;
    /* 18 */ u8 mUnk_18;
    /* 19 */ u8 mUnk_19;
    /* 1a */ u8 mUnk_1a;
    /* 1b */ u8 mUnk_1b;
};

class DictionaryScrollBarCtrl : public UnkStruct_020eb828 {
public:
    DictionaryScrollBarCtrl(s32 a);
    ~DictionaryScrollBarCtrl();
    virtual void func_v0();
    virtual void func_v1(s32 a);
    virtual void func_v2(s32 a, s32 b);
    virtual void func_v3();
    virtual s32 func_v4(s32 a, s32 b);
    virtual s32 func_v5(u32 a, u32 b);

    /* 1c */ void *mUnk_1c;
    /* 20 */ void *mUnk_20;
    /* 24 */ UnkStruct_0206fe3c *mUnk_24[3];
    /* 30 */ s16 mUnk_30;
};

#include "main/code_0202ba08.h"
#include "main/code_0202c330.h"
#include "main/code_02096248.h"

struct Obj;
struct Unk020737c8B;
class CursorObjBase;
class MenuDictionary;
class MenuClearChecker;

extern u8 data_020ea3fc[];

void func_02072d54(MenuDictionary *a);
void func_02072f14(MenuDictionary *a);
void func_020731a0(MenuDictionary *a, s32 b);
void func_020732d8(MenuDictionary *a);
void func_020732fc(MenuDictionary *a);
void func_02073320(MenuDictionary *a);
void func_020734f4(MenuDictionary *a);
void func_020735e8(MenuDictionary *a);
void func_02073e00(MenuClearChecker *a, int b);
void func_02073e3c(MenuClearChecker *a);

class UnkStruct_02020470 {
public:
    UnkStruct_02020470();
    virtual ~UnkStruct_02020470();
};

class MenuBase : public UnkStruct_02020470 {
public:
    MenuBase(const Unk020737c8D &a) : mUnk_0014(a), mUnk_0038(0), mUnk_003c(0), mUnk_0040(0) {}
    MenuBase(s32 *a) : mUnk_0014(*(const Unk020737c8D *) a), mUnk_0038(0), mUnk_003c(0), mUnk_0040(0) {}
    virtual ~MenuBase() {}

    /* 04 */ UnkStruct_020b7ac8 mUnk_0004;
    /* 14 */ Unk020737c8D mUnk_0014;
    /* 38 */ s32 mUnk_0038;
    /* 3c */ s32 mUnk_003c;
    /* 40 */ u16 mUnk_0040;
};

class MenuDictionary : public MenuBase, public BgHandle {
public:
    s32 func_020717f8(u16 a, u16 b);
    MenuDictionary(const Unk020737c8D &a);
    virtual ~MenuDictionary();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();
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
    virtual void vfunc_2();
    virtual void vfunc_3();

    /* 0050 */ UnkStruct_020b7ac8 mUnk_0050;
    /* 0060 */ u8 pad_0060[0x4400];
    /* 4460 */ Unk02096248 mUnk_4460;
    /* 4484 */ u8 pad_4484[0x92];
    /* 4516 */ u8 pad_4516[0x176e];
    /* 5c84 */ u8 mUnk_5c84[0x1000];
    /* 6c84 */ u8 pad_6c84[0x800];
    /* 7484 */ void *mUnk_7484;
    /* 7488 */ void *mUnk_7488;
    /* 748c */ void *mUnk_748c;
    /* 7490 */ void *mUnk_7490;
    /* 7494 */ void *mUnk_7494;
    /* 7498 */ Bg mUnk_7498;
    /* 74c0 */ Bg mUnk_74c0;
    /* 74e8 */ Bg mUnk_74e8;
    /* 7510 */ Bg mUnk_7510;
    /* 7538 */ void *mUnk_7538;
    /* 753c */ void *mUnk_753c;
    /* 7540 */ void *mUnk_7540;
    /* 7544 */ void *mUnk_7544;
    /* 7548 */ void *mUnk_7548;
    /* 754c */ void *mUnk_754c;
    /* 7550 */ void *mUnk_7550;
    /* 7554 */ void *mUnk_7554;
    /* 7558 */ s32 mUnk_7558;
    /* 755c */ s32 mUnk_755c;
    /* 7560 */ void *mUnk_7560;
    /* 7564 */ s32 mUnk_7564;
    /* 7568 */ s32 mUnk_7568;
    /* 756c */ s32 mUnk_756c;
    /* 7570 */ CursorObjBase *mUnk_7570[6];
    /* 7588 */ Obj *mUnk_7588[6];
    /* 75a0 */ CursorObjBase *mUnk_75a0;
    /* 75a4 */ CursorObjBase *mUnk_75a4[2];
    /* 75ac */ Obj *mUnk_75ac;
    /* 75b0 */ Obj *mUnk_75b0;
    /* 75b4 */ DictionaryScrollBarCtrl mUnk_75b4;
    /* 75e8 */ void *mUnk_75e8;
    /* 75ec */ Unk020737c8B *mUnk_75ec;
    /* 75f0 */ u8 mUnk_75f0[0x50];
    /* 7640 */ u8 mUnk_7640;
    /* 7641 */ u8 pad_7641[0x3];
    /* 7644 */ s32 mUnk_7644;
    /* 7648 */ s16 mUnk_7648;
    /* 764a */ u8 mUnk_764a;
    /* 764b */ u8 mUnk_764b;
    /* 764c */ u8 mUnk_764c;
    /* 764d */ u8 mUnk_764d;
    /* 764e */ u8 mUnk_764e;
};

struct Unk020737c8B {
    /* 00 */ signed char mUnk_00;
    /* 01 */ signed char mUnk_01;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
};

class UnkStruct_0206fe3c;
class UnkStruct_020eb828;

extern void *data_020e91bc[];
extern char data_020eb798[];

class ScrollBarCtrl : public UnkStruct_020eb828 {
public:
    ScrollBarCtrl(s32 a);
    ~ScrollBarCtrl();
    virtual void func_v0();
    virtual void func_v1(s32 a);
    virtual void func_v2(s32 a, s32 b);
    virtual void func_v3();
    virtual s32 func_v4(s32 a, s32 b);
    virtual s32 func_v5(u32 a, u32 b);

    /* 1c */ void *mUnk_1c;
    /* 20 */ void *mUnk_20;
    /* 24 */ UnkStruct_0206fe3c *mUnk_24[3];
    /* 30 */ s16 mUnk_30;
};

void func_0208daf4(UnkStruct_0206fe3c *a, s32 b, s32 c, s32 d);
void func_0208db1c(UnkStruct_0206fe3c *a, s32 b);
u8 func_0208db44(UnkStruct_020eb828 *a, u32 b, s32 c, s32 d);
s32 func_0208dba8(UnkStruct_020eb828 *a, s32 b);
s32 func_0208dbd4(UnkStruct_020eb828 *a, s32 b);
void func_0208dc04(UnkStruct_020eb828 *a, u8 b, u8 c);
void func_0208dc20(UnkStruct_020eb828 *a, s32 b, s32 c);

#include "main/code_020295fc.h"

class UnkStruct_0208e818 {
public:
    UnkStruct_0208e818() : mUnk_0e00(0x20) {
        mUnk_0e4c = 0;
        mUnk_0e50 = 0;
        mUnk_0e52 = 0;
        mUnk_0e54 = 24;
        mUnk_0e56 = 19;
    }

    /* 000 */ u8 mUnk_00[0xe00];
    /* e00 */ Obj mUnk_0e00;
    /* e4c */ s32 mUnk_0e4c;
    /* e50 */ u16 mUnk_0e50;
    /* e52 */ u16 mUnk_0e52;
    /* e54 */ s16 mUnk_0e54;
    /* e56 */ s16 mUnk_0e56;
};

void func_0208e818(UnkStruct_0208e818 *a, s32 b);

void func_0208e6f4(UnkStruct_0208e818 *a);

struct UnkStruct_0208eebc;

struct UnkStruct_0208802cD {
    /* 000 */ u8 pad_000[0x48];
    /* 048 */ u8 pad_048[0xc24 - 0x48];
    /* c24 */ Obj mUnk_0c24;
    /* ??? */ u8 pad_c24b[0xc88 - 0xc24 - sizeof(Obj)];
    /* c88 */ signed char mUnk_c88;
    /* c89 */ u8 pad_c89[7];
    /* c90 */ void *mUnk_c90;
    /* c94 */ Obj *mUnk_c94;
    /* c98 */ s32 mUnk_c98;
    /* c9c */ u8 mUnk_c9c;
    /* c9d */ u8 pad_c9d[3];
    /* ca0 */ s32 mUnk_ca0;
    /* ca4 */ u8 pad_ca4[4];
    /* ca8 */ u16 mUnk_ca8;
    /* caa */ u16 mUnk_caa;
    /* cac */ u8 pad_cac[0xcb8 - 0xcac];
    /* cb8 */ u16 mUnk_cb8;
    /* cba */ u16 mUnk_cba;
    /* cbc */ u16 mUnk_cbc;
    /* cbe */ u16 mUnk_cbe;
    /* cc0 */ u8 pad_cc0;
    /* cc1 */ u8 mUnk_cc1;
};

BOOL func_0208e8bc(UnkStruct_0208eebc *p);
BOOL func_0208e8e8(UnkStruct_0208eebc *p);

s32 func_0208eac8(UnkStruct_0208eebc *p, s32 q);
s32 func_0208eaf4(UnkStruct_0208eebc *p);

struct UnkStruct_0208802cD;

struct Unk0208e938C {
    /* 00 */ u32 mUnk_00;
};

struct Unk0208e938D {
    /* 00 */ Unk0208e938C *mUnk_00;
};

struct Unk0208e938B {
    /* 00 */ u8 pad_00[4];
    /* 04 */ Unk0208e938D *mUnk_04;
};

class UnkStruct_0208eebc {
public:
    UnkStruct_0208eebc(u16 a, s32 b);
    ~UnkStruct_0208eebc();

    /* 00 */ u16 mUnk_00[0x10];
    /* 20 */ u16 mUnk_20[0x10];
    /* 40 */ Unk0208e938B *mUnk_40;
    /* 44 */ Unk0208e938B *mUnk_44;
    /* 48 */ UnkStruct_0208802cD *mUnk_48[9];
    /* 6c */ s32 mUnk_6c;
};

class Unk020f4724B;

extern void *data_020e9918[];
extern u8 data_020e93a4[];
extern u8 data_020e93a5[];
extern const char *data_020e9514[];

void func_02076424(void *a);
void func_02076508(void *a, s32 b);
void func_020765e0(void *a, s32 b);
void func_0207675c(void *a);
void func_02076984(void *a);
void func_02076adc(void *a);
void func_02076dd0(void *a, u16 b, u16 c, u8 d);

class MenuContest : public MenuBase {
public:
    MenuContest(s32 *a);
    virtual ~MenuContest();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9(s32 a, s32 b);
    virtual void func_v10(s32 a);
    virtual void func_v11(s32 a);
    virtual void func_v12(s32 a);
    virtual void func_v13(s32 a);
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual void func_v18();
    virtual s32 func_v19();
    virtual void func_v20();
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25(s32 a);

    /* 0042 */ u8 pad_0042[0xac2];
    /* 0b04 */ Unk02096248 mUnk_0b04;
    /* 0b28 */ u8 pad_0b28[0x800];
    /* 1328 */ s32 mUnk_1328;
    /* 132c */ Bg mUnk_132c;
    /* 1354 */ UnkStruct_0208eebc mUnk_1354;
    /* 13c4 */ UnkStruct_0208eebc mUnk_13c4;
    /* 1434 */ s32 mUnk_1434;
    /* 1438 */ s32 mUnk_1438;
    /* 143c */ s32 mUnk_143c;
    /* 1440 */ s32 mUnk_1440;
    /* 1444 */ u8 pad_1444[0x4c];
    /* 1490 */ s32 mUnk_1490;
    /* 1494 */ s32 mUnk_1494;
    /* 1498 */ s32 mUnk_1498;
    /* 149c */ s32 mUnk_149c;
    /* 14a0 */ u8 mUnk_14a0;
    /* 14a1 */ u8 pad_14a1[3];
};

struct Obj;
class Unk020f4724B;

struct Unk02077980B {
    /* 00 */ s32 mUnk_00[9];
};

class CaptureExpWinObj : public CaptureWinObj {
public:
    CaptureExpWinObj(s16 a, s16 b);
    virtual ~CaptureExpWinObj();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();

    void func_02077f08(s32 a, s32 b, s32 c, s32 d, u8 e);
    void func_02077f80();

    /* 1b */ u8 pad_1b[0x1];
    /* 1c */ void *mUnk_1c;
    /* 20 */ Obj *mUnk_20;
    /* 24 */ void *mUnk_24;
    /* 28 */ void **mUnk_28;
    /* 2c */ s16 mUnk_2c;
};

class CaptureTimeWinObj : public CaptureWinObj {
public:
    CaptureTimeWinObj(s16 a, s16 b);
    virtual ~CaptureTimeWinObj();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();

    void func_02078150(u32 a);
    void func_02078154();
    void func_02078238(s32 a, s32 b, s32 c, u32 d, u8 e);
    void func_020782a0();

    /* 1b */ u8 pad_1b[0x1];
    /* 1c */ void *mUnk_1c;
    /* 20 */ Obj *mUnk_20[5];
    /* 34 */ u32 mUnk_34;
};

class CaptureNameWinObj : public CaptureWinObj {
public:
    CaptureNameWinObj(s16 a, s16 b);
    virtual ~CaptureNameWinObj();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();

    void func_020784ec();

    /* 1b */ u8 pad_1b[0x1];
    /* 1c */ void *mUnk_1c;
    /* 20 */ void **mUnk_20;
    /* 24 */ s16 mUnk_24;
};

struct Unk02077694C {
    /* 0000 */ u8 pad_0000[0x1344];
    /* 1344 */ Unk02096248 mUnk_1344;
    /* 1368 */ u8 pad_1368[0x824 - sizeof(Unk02096248)];
    /* 1b68 */ u8 mUnk_1b68[0x800];
    /* 2368 */ u8 mUnk_2368[0x1000];
    /* 3368 */ u8 mUnk_3368[0x800];
    /* 3b68 */ void *mUnk_3b68;
    /* 3b6c */ void *mUnk_3b6c;
    /* 3b70 */ void *mUnk_3b70;
    /* 3b74 */ void *mUnk_3b74;
    /* 3b78 */ Bg mUnk_3b78;
    /* 3ba0 */ Bg mUnk_3ba0;
    /* 3bc8 */ Bg mUnk_3bc8;
    /* 3bf0 */ Bg mUnk_3bf0;
    /* 3c18 */ void *mUnk_3c18;
    /* 3c1c */ void *mUnk_3c1c;
    /* 3c20 */ void *mUnk_3c20;
    /* 3c24 */ Unk0202ba08B *mUnk_3c24;
    /* 3c28 */ void *mUnk_3c28;
    /* 3c2c */ u8 **mUnk_3c2c;
    /* 3c30 */ u8 **mUnk_3c30;
    /* 3c34 */ CaptureNameWinObj mUnk_3c34;
    /* 3c5c */ CaptureTimeWinObj mUnk_3c5c;
    /* 3c94 */ CaptureExpWinObj mUnk_3c94;
    /* 3cc4 */ u16 mUnk_3cc4;
    /* 3cc6 */ u8 mUnk_3cc6;
    /* 3cc7 */ u8 mUnk_3cc7;
    /* 3cc8 */ u8 mUnk_3cc8;
    /* 3cc9 */ u8 mUnk_3cc9;
    /* 3cca */ u16 mUnk_3cca;
    /* 3ccc */ u16 mUnk_3ccc;
    /* 3cce */ u16 mUnk_3cce;
    /* 3cd0 */ u16 mUnk_3cd0;
    /* 3cd2 */ u16 mUnk_3cd2;
    /* 3cd4 */ u16 mUnk_3cd4;
    /* 3cd6 */ u16 mUnk_3cd6;
    /* 3cd8 */ UnkStruct_0208eebc mUnk_3cd8;
    /* 3d48 */ UnkStruct_0208eebc mUnk_3d48;
    /* 3db8 */ s32 mUnk_3db8;
    /* 3dbc */ s32 mUnk_3dbc;
    /* 3dc0 */ s32 mUnk_3dc0;
    /* 3dc4 */ u8 mUnk_3dc4;
    /* 3dc5 */ u8 mUnk_3dc5;
};

extern void *data_020e9608[];
extern void *data_020eb7b8[];
extern char *data_020e8580;

class MenuCapture : public MenuBase {
public:
    MenuCapture(s32 *a);
    virtual ~MenuCapture();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9(s32 a, s32 b);
    virtual void func_v10(s32 a);
    virtual void func_v11(s32 a);
    virtual void func_v12(s32 a);
    virtual void func_v13(s32 a);
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16(s32 a);
    virtual void func_v17(s32 a, s32 b);
    virtual s32 func_v18();
    virtual s32 func_v19();
    virtual void func_v20();
    virtual void func_v21(s32 a, s32 b);
    virtual void func_v22();
    virtual void func_v23(s32 *a);
    virtual void func_v24();
    virtual void func_v25();

    /* 0042 */ u8 pad_0042[0x1302];
    /* 1344 */ Unk02096248 mUnk_1344;
    /* 1368 */ u8 pad_1368[0x800];
    /* 1b68 */ u8 mUnk_1b68[0x800];
    /* 2368 */ u8 mUnk_2368[0x1000];
    /* 3368 */ u8 mUnk_3368[0x800];
    /* 3b68 */ void *mUnk_3b68;
    /* 3b6c */ void *mUnk_3b6c;
    /* 3b70 */ void *mUnk_3b70;
    /* 3b74 */ void *mUnk_3b74;
    /* 3b78 */ Bg mUnk_3b78;
    /* 3ba0 */ Bg mUnk_3ba0;
    /* 3bc8 */ Bg mUnk_3bc8;
    /* 3bf0 */ Bg mUnk_3bf0;
    /* 3c18 */ void *mUnk_3c18;
    /* 3c1c */ void *mUnk_3c1c;
    /* 3c20 */ void *mUnk_3c20;
    /* 3c24 */ Unk0202ba08B *mUnk_3c24;
    /* 3c28 */ void *mUnk_3c28;
    /* 3c2c */ u8 **mUnk_3c2c;
    /* 3c30 */ u8 **mUnk_3c30;
    /* 3c34 */ CaptureNameWinObj mUnk_3c34;
    /* 3c5c */ CaptureTimeWinObj mUnk_3c5c;
    /* 3c94 */ CaptureExpWinObj mUnk_3c94;
    /* 3cc4 */ u16 mUnk_3cc4;
    /* 3cc6 */ u8 mUnk_3cc6;
    /* 3cc7 */ u8 mUnk_3cc7;
    /* 3cc8 */ u8 mUnk_3cc8;
    /* 3cc9 */ u8 mUnk_3cc9;
    /* 3cca */ u16 mUnk_3cca;
    /* 3ccc */ u16 mUnk_3ccc;
    /* 3cce */ u16 mUnk_3cce;
    /* 3cd0 */ u16 mUnk_3cd0;
    /* 3cd2 */ u16 mUnk_3cd2;
    /* 3cd4 */ u16 mUnk_3cd4;
    /* 3cd6 */ u16 mUnk_3cd6;
    /* 3cd8 */ UnkStruct_0208eebc mUnk_3cd8;
    /* 3d48 */ UnkStruct_0208eebc mUnk_3d48;
    /* 3db8 */ s32 mUnk_3db8;
    /* 3dbc */ s32 mUnk_3dbc;
    /* 3dc0 */ s32 mUnk_3dc0;
    /* 3dc4 */ u8 mUnk_3dc4;
    /* 3dc5 */ u8 mUnk_3dc5;
    /* 3dc6 */ u8 pad_3dc6[2];
};

#include "main/code_0202b680.h"

struct Obj;
class Unk020f4724B;
class MessageWindow;

extern void *data_020e9db4[];
extern void *data_020e98a8[];

class MenuMiniMapFirst : public MenuBase {
public:
    MenuMiniMapFirst(s32 *a);
    virtual ~MenuMiniMapFirst();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9(s32 a, s32 b);
    virtual void func_v10(s32 a);
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual void func_v18();
    virtual s32 func_v19();
    virtual void func_v20();
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25();

    /* 0042 */ u8 pad_0042[0x802];
    /* 0844 */ void *mUnk_0844;
    /* 0848 */ Bg mUnk_0848;
    /* 0870 */ UnkStruct_0208eebc mUnk_0870;
    /* 08e0 */ s32 mUnk_08e0;
    /* 08e4 */ u8 mUnk_08e4;
};

s32 func_0208c744(MenuMiniMapFirst *a, s32 b, s32 c);

class MenuMiniMapBase : public MenuBase {
public:
    MenuMiniMapBase(s32 *a);
    virtual ~MenuMiniMapBase();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9(s32 a, s32 b);
    virtual void func_v10(s32 a);
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual s32 func_v18();
    virtual s32 func_v19(s32 a, s32 b, s32 c);
    virtual void func_v20();
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25();
    virtual void func_v26() = 0;
    virtual void func_v27() = 0;
    virtual void func_v28() = 0;
    virtual s32 func_v29(s32 a) = 0;

    /* 0042 */ u8 pad_0042[0x2f42];
    /* 2f84 */ Unk02096248 mUnk_2f84;
    /* 2fa8 */ u8 pad_2fa8[0x156e];
    /* 4516 */ u8 pad_4516[0x1292];
    /* 57a8 */ void *mUnk_57a8;
    /* 57ac */ void *mUnk_57ac;
    /* 57b0 */ void *mUnk_57b0;
    /* 57b4 */ void *mUnk_57b4;
    /* 57b8 */ Bg mUnk_57b8;
    /* 57e0 */ Bg mUnk_57e0;
    /* 5808 */ Bg mUnk_5808;
    /* 5830 */ Bg mUnk_5830;
    /* 5858 */ void *mUnk_5858;
    /* 585c */ void *mUnk_585c;
    /* 5860 */ Obj *mUnk_5860[0x15];
    /* 58b4 */ Obj *mUnk_58b4[0x1e];
    /* 592c */ UnkStruct_0208eebc mUnk_592c;
    /* 599c */ s32 mUnk_599c;
    /* 59a0 */ s32 mUnk_59a0;
    /* 59a4 */ MessageWindow *mUnk_59a4;
    /* 59a8 */ s32 mUnk_59a8;
    /* 59ac */ s32 mUnk_59ac;
    /* 59b0 */ u8 mUnk_59b0;
    /* 59b1 */ u8 mUnk_59b1;
};

struct Obj;
extern char data_020eb218[];

s32 func_0208b610(MenuMiniMapBase *a, s32 b, s32 c);
void func_0208b708(MenuMiniMapBase *a);
void func_0208b800(MenuMiniMapBase *a);
void func_0208b920(MenuMiniMapBase *a);

class MenuMiniMapNormal : public MenuMiniMapBase {
public:
    MenuMiniMapNormal(s32 *a);
    virtual ~MenuMiniMapNormal();
    virtual void func_v26();
    virtual void func_v27();
    virtual void func_v28();
    virtual s32 func_v29(s32 a);
    void func_0208ab90();
    void func_0208abc8(s32 a);

    /* 59b2 */ u8 pad_59b2[0x2];
    /* 59b4 */ void *mUnk_59b4;
    /* 59b8 */ Obj *mUnk_59b8;
    /* 59bc */ u8 mUnk_59bc;
};

s32 func_0208e910(UnkStruct_0208eebc *a);

struct Unk0208eb20B {
    /* 00 */ u8 *mUnk_00;
    /* 04 */ u8 *mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
};

extern u8 data_020e85c0[];

void func_0208eb20(UnkStruct_0208eebc *a, s32 b);
void func_0208ec74(UnkStruct_0208eebc *a, s32 b, s16 c, s16 d, s32 e, s32 f);
void func_0208edf8(UnkStruct_0208eebc *a, s32 b, s32 c, u8 d, u8 e);
void func_0208ee40(UnkStruct_0208eebc *a, s32 b, s32 c);
void func_0208ee58(UnkStruct_0208eebc *a, s32 b, s16 c, s16 d, s32 e, u8 f);

void func_0208f5ec(UnkStruct_0208802cD *p, s16 q, s16 r);
void func_0208f600(UnkStruct_0208802cD *p, u16 q, u16 r);
BOOL func_0208f614(UnkStruct_0208802cD *p);

#include "main/code_02029ab4.h"

struct Unk0208f674C {
    /* 0x00 */ void *mUnk_00;
};

struct Unk0208f674B {
    /* 0x00 */ u8 pad_00[0xc];
    /* 0x0c */ Unk0208f674C *mUnk_0c;
};

struct Unk0208f674 {
    /* 0x000 */ Unk0208f674B *mUnk_00;
    /* 0x004 */ u8 pad_004[0xc00];
    /* 0xc04 */ u8 mUnk_0c04[0x20];
    /* 0xc24 */ Unk02029ab4 mUnk_0c24;
    /* 0xc50 */ u8 pad_0c50[0x3d];
    /* 0xc8d */ u8 mUnk_0c8d;
    /* 0xc8e */ u8 pad_0c8e[0x33];
    /* 0xcc1 */ u8 mUnk_0cc1;
    /* 0xcc2 */ u8 pad_0cc2[2];
    /* 0xcc4 */ u32 mUnk_0cc4;
};

void func_0208f674(Unk0208f674 *a, u8 b);

#include "main/code_0208fc40.h"

class TouchShadowObj;

class Unk0208f6ecB : public TouchObj {
public:
    /* 6c */ s32 mUnk_6c;
    /* 70 */ Obj *mUnk_70;
    /* 74 */ u8 pad_74[0x4];
    /* 78 */ u8 mUnk_78;
    /* 79 */ u8 pad_79[2];
    /* 7b */ u8 mUnk_7b;
    /* 7c */ u8 mUnk_7c;
    /* 7d */ u8 pad_7d[3];
    /* 80 */ TouchShadowObj *mUnk_80;
};

struct Unk0208f6ec {
    /* 000 */ u8 pad_000[0xc24];
    /* c24 */ Unk0208f6ecB mUnk_0c24;
};

void func_0208f6ec(Unk0208f6ec *a, s32 b, s32 c, s32 d, signed char e);

void func_0208f724(UnkStruct_0208802cD *p, s32 q);

struct Unk0208f75c {
    /* 000 */ u8 pad_000[0xc24];
    /* c24 */ Unk0208f6ecB mUnk_0c24;
    /* ca8 */ u8 pad_ca8[4];
    /* cac */ s32 mUnk_0cac;
    /* cb0 */ s32 mUnk_0cb0;
    /* cb4 */ s32 mUnk_0cb4;
    /* cb8 */ u8 pad_cb8[9];
    /* cc1 */ u8 mUnk_0cc1;
};

void func_0208f75c(Unk0208f75c *a, s32 b, s32 c, s32 d);

void func_0208f7d4(UnkStruct_0208802cD *p, u16 q, u16 r);

struct Unk0208f7e8 {
    /* 000 */ u8 pad_000[0xc24];
    /* c24 */ Unk0208f6ecB mUnk_0c24;
};

extern s32 data_020ea994[][6];
extern s32 data_020ea998[][6];
extern s32 data_020ea99c[][6];
extern s32 data_020ea9a0[][6];

void func_0208f7e8(Unk0208f7e8 *a, u8 b);

struct Unk0208f830 {
    /* 0x000 */ u8 pad_000[0xc90];
    /* 0xc90 */ Obj *mUnk_c90;
    /* 0xc94 */ Obj *mUnk_c94;
    /* 0xc98 */ u8 pad_c98[0x28];
    /* 0xcc0 */ u8 mUnk_cc0;
};

void func_0208f830(Unk0208f830 *a, s32 b);
void func_0208f848(Unk0208f830 *a, s32 b);

struct Unk0208f878 {
    /* 0x000 */ u8 pad_000[0xc24];
    /* 0xc24 */ Obj mUnk_c24;
    /* ??? */ u8 pad_c24b[0xc90 - 0xc24 - sizeof(Obj)];
    /* 0xc90 */ Obj *mUnk_c90;
    /* 0xc94 */ Obj *mUnk_c94;
    /* 0xc98 */ u8 pad_c98[0x28];
    /* 0xcc0 */ u8 mUnk_cc0;
};

void func_0208f878(Unk0208f878 *a, s32 b);

void func_0208fbcc(UnkStruct_0208802cD *p, s32 q, s32 r);

#include "main/code_020b20e8.h"

typedef TouchObj UnkStruct_0208fffc;

struct Unk0208fbf8D {
    /* 0x00 */ void *mUnk_00;
};

struct Unk0208fbf8C {
    /* 0x00 */ void *mUnk_00;
    /* 0x04 */ u16 mUnk_04;
};

struct Unk0208fbf8B {
    /* 0x00 */ u8 pad_00[8];
    /* 0x08 */ Unk0208fbf8C *mUnk_08;
    /* 0x0c */ Unk0208fbf8D *mUnk_0c;
};

class UnkStruct_0208fbf8 {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    UnkStruct_0208fbf8() : mUnk_0c24(0) {
        mUnk_0c90 = 0;
        mUnk_0c94 = 0;
        mUnk_0c98 = 0;
        mUnk_0c9c = 0;
        mUnk_0ca0 = 0;
        mUnk_0ca4 = 0;
        mUnk_0ca8 = 0;
        mUnk_0caa = 0;
        mUnk_0cac = 0;
        mUnk_0cb0 = 0;
        mUnk_0cb4 = 0;
        mUnk_0cb8 = 0;
        mUnk_0cba = 0;
        mUnk_0cbc = 0;
        mUnk_0cbe = 0;
        mUnk_0cc0 = 0;
        mUnk_0cc1 = 0;
        mUnk_0cc4 = 0;
    }
    UnkStruct_0208fbf8(u16 a) : mUnk_0c24(a) {
        mUnk_0c90 = 0;
        mUnk_0c94 = 0;
        mUnk_0c98 = 0;
        mUnk_0c9c = 0;
        mUnk_0ca0 = 0;
        mUnk_0ca4 = 0;
        mUnk_0ca8 = 0;
        mUnk_0caa = 0;
        mUnk_0cac = 0;
        mUnk_0cb0 = 0;
        mUnk_0cb4 = 0;
        mUnk_0cb8 = 0;
        mUnk_0cba = 0;
        mUnk_0cbc = 0;
        mUnk_0cbe = 0;
        mUnk_0cc0 = 0;
        mUnk_0cc1 = 0;
        mUnk_0cc4 = a;
    }
    ~UnkStruct_0208fbf8();
    void func_0208fb60();
    void func_0208f8c8(s32 a, s32 b, s32 c, u8 d, u8 e);

    /* 000 */ Unk0208fbf8B *mUnk_0000;
    /* 004 */ u8 mUnk_0004[0xc00];
    /* c04 */ u16 mUnk_0c04[16];
    /* c24 */ TouchObj mUnk_0c24;
    /* c90 */ Obj *mUnk_0c90;
    /* c94 */ Obj *mUnk_0c94;
    /* c98 */ s32 mUnk_0c98;
    /* c9c */ u8 mUnk_0c9c;
    /* ca0 */ s32 mUnk_0ca0;
    /* ca4 */ s32 mUnk_0ca4;
    /* ca8 */ u16 mUnk_0ca8;
    /* caa */ u16 mUnk_0caa;
    /* cac */ s32 mUnk_0cac;
    /* cb0 */ s32 mUnk_0cb0;
    /* cb4 */ s32 mUnk_0cb4;
    /* cb8 */ s16 mUnk_0cb8;
    /* cba */ s16 mUnk_0cba;
    /* cbc */ s16 mUnk_0cbc;
    /* cbe */ s16 mUnk_0cbe;
    /* cc0 */ u8 mUnk_0cc0;
    /* cc1 */ u8 mUnk_0cc1;
    /* cc4 */ s32 mUnk_0cc4;
};

class SubTextureObj;

class MenuMissionQuestBase : public MenuBase {
public:
    MenuMissionQuestBase(const Unk020737c8D &a);
    virtual ~MenuMissionQuestBase();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9(s32 a, s32 b);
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
    virtual s32 func_v26() = 0;
    virtual void func_v27(s32 a) = 0;
    virtual s32 func_v28() = 0;
    virtual void func_v29();
    s32 func_02086aec(u16 a, u16 b);
    void func_02086b78(s32 a);
    void func_02086ba4();
    void func_02086bd4();
    void func_02086cec();
    void func_020872ec(u16 *a, const u16 *b);

    /* 0042 */ u8 pad_0042[0x2082];
    /* 20c4 */ Unk02096248 mUnk_20c4;
    /* 20e8 */ u8 pad_20e8[0x1800];
    /* 38e8 */ void *mUnk_38e8;
    /* 38ec */ void *mUnk_38ec;
    /* 38f0 */ Bg mUnk_38f0;
    /* 3918 */ Bg mUnk_3918;
    /* 3940 */ UnkStruct_0208e818 mUnk_3940;
    /* 4798 */ UnkStruct_0208eebc mUnk_4798;
    /* 4808 */ UnkStruct_0208fbf8 mUnk_4808;
    /* 54d0 */ s32 mUnk_54d0;
    /* 54d4 */ s32 mUnk_54d4;
    /* 54d8 */ s32 mUnk_54d8;
    /* 54dc */ u8 mUnk_54dc;
    /* 54dd */ u8 mUnk_54dd;
    /* 54de */ u8 pad_54de[0x2];
    /* 54e0 */ void *mUnk_54e0;
    /* 54e4 */ Obj *mUnk_54e4[2];
    /* 54ec */ SubTextureObj *mUnk_54ec;
    /* 54f0 */ u16 mUnk_54f0;
    /* 54f2 */ u16 mUnk_54f2;
    /* 54f4 */ u8 mUnk_54f4;
};

struct Unk020f4754;
struct Unk020f4fbc;
class MessageWindow;

extern void *data_020e9e34[];
extern void *data_020e9eb4[];
extern void *data_020e9f34[];
extern s32 data_020eac10[];

typedef struct Unk020eab90 {
    /* 00 */ u8 pad_00[0x58];
    /* 58 */ void *mUnk_58;
    /* 5c */ u8 pad_5c[0x14];
    /* 70 */ s32 mUnk_70;
} Unk020eab90;

extern Unk020eab90 data_020eab90;
extern Unk020f4754 *data_020f4754;
extern Unk020f4fbc *data_020f4fbc;

class MenuMission : public MenuMissionQuestBase {
public:
    MenuMission(s32 *a);
    virtual ~MenuMission();
    virtual s32 func_v6();
    virtual s32 func_v26();
    virtual void func_v27(s32 a);
    virtual s32 func_v28();

    /* 54f5 */ u8 pad_54f5[0x3];
    /* 54f8 */ MessageWindow *mUnk_54f8;
    /* 54fc */ u8 mUnk_54fc;
};

struct Unk020b6714;

class UnkStruct_0208802cB {
public:
    virtual ~UnkStruct_0208802cB();
};

struct UnkStruct_0208802cC {
    /* 00 */ u8 mUnk_00[4];
    /* 04 */ u16 mUnk_04;
    /* 06 */ u8 mUnk_06[0x16];
    /* 1c */ u8 mUnk_1c;
    /* 1d */ u8 mUnk_1d[0x3f];
};

struct UnkStruct_020e89dc {
    /* 00 */ s32 mUnk_00;
    /* 04 */ const char *mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u8 mUnk_0e[2];
};

struct UnkStruct_020ea990 {
    /* 00 */ u8 mUnk_00[0x18];
    /* 18 */ s32 mUnk_18;
    /* 1c */ u8 pad_1c[0x2c];
    /* 48 */ s32 mUnk_48;
    /* 4c */ u8 pad_4c[0x14];
    /* 60 */ s32 mUnk_60;
};

class UnkStruct_0202c2e0 : public Unk0202ba08 {
public:
    UnkStruct_0202c2e0();
    ~UnkStruct_0202c2e0();
};

class MenuNoteBase : public MenuBase {
public:
    MenuNoteBase(s32 *a);
    virtual ~MenuNoteBase();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    void func_0208802c();

    /* 44 */ u32 mUnk_44[0xf0];
    /* 404 */ Unk02096248 mUnk_0404;
    /* 428 */ u8 mUnk_0428[0x1800];
    /* 1c28 */ void *mUnk_1c28;
    /* 1c2c */ void *mUnk_1c2c;
    /* 1c30 */ Bg mUnk_1c30;
    /* 1c58 */ Bg mUnk_1c58;
    /* 1c80 */ Unk0202ba08B *mUnk_1c80;
    /* 1c84 */ void *mUnk_1c84;
    /* 1c88 */ UnkStruct_0208802cB *mUnk_1c88[22];
    /* 1ce0 */ u8 mUnk_1ce0[0x804];
};

class MenuNoteTap : public MenuNoteBase {
public:
    MenuNoteTap(s32 *a);
    virtual ~MenuNoteTap();
    s32 func_020878ac();
    void func_020878cc();
    s32 func_020878e0();

    /* 24e4 */ void *mUnk_24e4;
    /* 24e8 */ UnkStruct_0202c2e0 mUnk_24e8;
    /* 2510 */ UnkStruct_0208e818 mUnk_2510;
};

class MenuNote : public MenuNoteBase {
public:
    MenuNote(s32 *a);
    virtual ~MenuNote();
    s32 func_02087a38();
    void func_02087a68();
    s32 func_02087a7c();

    /* 24e4 */ void *mUnk_24e4;
    /* 24e8 */ UnkStruct_0202c2e0 mUnk_24e8;
    /* 2510 */ UnkStruct_0208eebc mUnk_2510;
    /* 2580 */ UnkStruct_0208e818 mUnk_2580;
    /* 33d8 */ UnkStruct_0208fbf8 mUnk_33d8;
    /* 40a0 */ u8 mUnk_40a0;
    /* 40a1 */ u8 mUnk_40a1;
    /* 40a2 */ u8 mUnk_40a2;
};

// callees without a header yet
void *operator new(unsigned long a);

u32 func_0201cf50();
extern "C" void DC_FlushRange(const void *a, u32 b);

extern UnkStruct_020e89dc data_020e89dc[];
extern UnkStruct_020ea990 data_020ea990;
extern char data_020eb550[];
extern char data_020eb568[];
extern Unk020b6714 *data_020f5008;

#include "main/code_020b6508.h"

struct Unk020b6714;

class MenuPlayerSub : public MenuBase {
public:
    MenuPlayerSub(s32 *a);
    virtual ~MenuPlayerSub();

    /* 0044 */ u32 mUnk_0044[0x680];
    /* 1a44 */ u8 pad_1a44[0x3c0];
    /* 1e04 */ Unk02096248 mUnk_1e04;
    /* 1e28 */ u8 mUnk_1e28[0x1800];
    /* 3628 */ void *mUnk_3628;
    /* 362c */ void *mUnk_362c;
    /* 3630 */ Bg mUnk_3630;
    /* 3658 */ Bg mUnk_3658;
    /* 3680 */ void *mUnk_3680;
    /* 3684 */ void *mUnk_3684;
    /* 3688 */ void *mUnk_3688;
    /* 368c */ Obj *mUnk_368c[10];
    /* 36b4 */ Obj *mUnk_36b4;
    /* 36b8 */ Obj *mUnk_36b8;
    /* 36bc */ UnkStruct_0208e818 mUnk_36bc;
    /* 4514 */ u8 mUnk_4514;
    /* 4515 */ u8 mUnk_4515;
};

void func_02089a2c(MenuPlayerSub *a, s32 b, s32 c, u16 d);
void func_02089abc(MenuPlayerSub *a);
void func_02089e3c(MenuPlayerSub *a);
void func_0208a028(MenuPlayerSub *a);
void func_0208a04c(MenuPlayerSub *a);

// callees without a header yet
extern char data_020eb2d8[];
extern char data_020eb2f0[];
extern u16 data_020e8548[];

class MenuMiniMapCapture : public MenuMiniMapBase {
public:
    MenuMiniMapCapture(s32 *a);
    virtual ~MenuMiniMapCapture();
    virtual void func_v26();
    virtual void func_v27();
    virtual void func_v28();
    virtual s32 func_v29(s32 a);
};

class CursorObjBase;
class Unk020f4724B;

struct UnkStruct_020e9c34 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u8 mUnk_06;
    /* 07 */ u8 mUnk_07;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 pad_09[0x3];
};

struct Unk02084e0cC {
    /* 00 */ u8 *mUnk_00;
};

struct Unk02084e0cB {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ Unk02084e0cC *mUnk_04;
    /* 08 */ Unk02084e0cC *mUnk_08;
};

struct Unk02084ec4B {
    /* 00 */ u8 pad_00[0x64];
    /* 64 */ s8 mUnk_64;
};

struct Unk02085324C {
    /* 0000 */ u8 pad_0000[0x20c4];
    /* 20c4 */ Unk02096248 mUnk_20c4;
    /* 20e8 */ u8 mUnk_20e8[0x1000];
    /* 30e8 */ u8 mUnk_30e8[0x800];
    /* 38e8 */ void *mUnk_38e8;
    /* 38ec */ void *mUnk_38ec;
    /* 38f0 */ Bg mUnk_38f0;
    /* 3918 */ Bg mUnk_3918;
    /* 3940 */ UnkStruct_0208e818 mUnk_3940;
    /* 4798 */ UnkStruct_0208eebc mUnk_4798;
    /* 4808 */ s32 mUnk_4808;
    /* 480c */ s32 mUnk_480c;
    /* 4810 */ u8 mUnk_4810;
    /* 4811 */ u8 mUnk_4811;
};

extern UnkStruct_020e9c34 data_020e9c34[];
extern void *data_020e9a6c[];
extern void *data_020e9bc8[];
extern void *data_020e9ae0[];
extern void *data_020e9b54[];
extern char data_020eb404[];
extern char data_020eb424[];
extern char data_020eb43c[];
extern char data_020eb474[];
extern char data_020eb490[];
extern char data_020eb4a4[];
extern char data_020eb4c4[];

class MenuSetUpBase : public MenuPlayerSub {
public:
    MenuSetUpBase(s32 *a);
    virtual ~MenuSetUpBase();
    void func_02084888();
    void func_02084af8();
    void func_02084df8(u8 a);
    void func_02084e0c();
    s32 func_02084ec4();
    void func_020845f4();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9(s32 a, s32 b);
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
    virtual s32 func_v26() = 0;

    /* 4516 */ u8 pad_4516[0x2];
    /* 4518 */ u8 mUnk_4518[0x140];
    /* 4658 */ u8 pad_4658[0x2980];
    /* 6fd8 */ void *mUnk_6fd8;
    /* 6fdc */ void *mUnk_6fdc;
    /* 6fe0 */ Bg mUnk_6fe0;
    /* 7008 */ Bg mUnk_7008;
    /* 7030 */ void *mUnk_7030;
    /* 7034 */ s32 mUnk_7034;
    /* 7038 */ void *mUnk_7038;
    /* 703c */ void *mUnk_703c[2];
    /* 7044 */ CursorObjBase *mUnk_7044[5];
    /* 7058 */ u8 mUnk_7058;
    /* 7059 */ u8 mUnk_7059;
    /* 705a */ u8 mUnk_705a;
    /* 705b */ u8 mUnk_705b;
    /* 705c */ u8 mUnk_705c;
    /* 705d */ u8 pad_705d[0x3];
    /* 7060 */ s32 mUnk_7060;
};

class MenuRankingBase : public MenuBase {
public:
    MenuRankingBase(s32 *a)
        : MenuBase(*(Unk020737c8D *) a), mUnk_38e8(0), mUnk_38ec(0), mUnk_38f0(0), mUnk_3918(0), mUnk_4798(0, 2),
          mUnk_4808(0), mUnk_480c(-1), mUnk_4810(0), mUnk_4811(1) {}
    virtual ~MenuRankingBase();
    s32 func_020858b8(u16 a, u16 b);
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9(s32 a, s32 b);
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
    virtual void func_v26() = 0;

    /* 0042 */ u8 pad_0042[0x2082];
    /* 20c4 */ Unk02096248 mUnk_20c4;
    /* 20e8 */ u8 mUnk_20e8[0x1000];
    /* 30e8 */ u8 mUnk_30e8[0x800];
    /* 38e8 */ void *mUnk_38e8;
    /* 38ec */ void *mUnk_38ec;
    /* 38f0 */ Bg mUnk_38f0;
    /* 3918 */ Bg mUnk_3918;
    /* 3940 */ UnkStruct_0208e818 mUnk_3940;
    /* 4798 */ UnkStruct_0208eebc mUnk_4798;
    /* 4808 */ s32 mUnk_4808;
    /* 480c */ s32 mUnk_480c;
    /* 4810 */ u8 mUnk_4810;
    /* 4811 */ u8 mUnk_4811;
    /* 4812 */ u8 pad_4812[2];
};

#include "main/code_0206a318.h"
#include "main/code_020655e0.h"
#include "main/code_0206b4ac.h"

struct Unk0207018c;

struct Unk020700dcB {
    /* 00 */ u8 pad_00[0x14];
    /* 14 */ s32 mUnk_14;
    /* 18 */ s16 mUnk_18;
    /* 1a */ s16 mUnk_1a;
    /* 1c */ s16 mUnk_1c;
    /* 1e */ s16 mUnk_1e;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ u8 mUnk_30;
    /* 31 */ signed char mUnk_31;
    /* 32 */ u8 mUnk_32;
    /* 33 */ u8 mUnk_33;
    /* 34 */ u8 mUnk_34;
    /* 35 */ u8 mUnk_35;
    /* 36 */ u8 mUnk_36;
};

struct Unk020700dc {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s16 mUnk_04;
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ u8 mUnk_1c;
    /* 1d */ signed char mUnk_1d;
    /* 1e */ u8 mUnk_1e;
    /* 1f */ u8 mUnk_1f;
    /* 20 */ u8 mUnk_20;
    /* 21 */ u8 mUnk_21;
    /* 22 */ u8 mUnk_22;
    /* 23 */ u8 pad_23;
};

void func_020700dc(Unk020700dcB *a, Unk020700dc *b);
BOOL func_0206fe98(void *a);
BOOL func_0206fec0(void *a);
s32 func_0206fed0(void *a);
s32 func_0206feec(void *a);
s32 func_0206fef0(void *a);
void func_0206fef4(void *a);
s32 func_02070024(void *a);
s32 func_02070028(void *a);
s32 func_02070034(void *a);
void func_02070070(void *a);
void func_02070074(void *a);
void func_02070078(void *a);
BOOL func_02070084(void *a);
s32 func_02070094(void *a);
BOOL func_020700ac(void *a);
s32 func_020700bc(void *a);
void func_020700c8(void *a);
s32 func_020700cc(void *a);
s32 func_020700d8(void *a);
s32 func_02070148(void *a);
void func_02070150(void *a);
void func_02070154(void *a);
s32 func_02070158(void *a);
void func_0207015c(void *a);
void func_02070160(void *a);
void func_02070164(void *a);
void func_02070168(void *a);
void func_0207016c(void *a);
void func_02070170(void *a);
s32 func_02070174(Unk0207018c *a);

class TouchShadowObj;

class CursorObjBase : public TouchObj {
public:
    virtual ~CursorObjBase();
    virtual void vfunc_08();

    /* 6c */ void *mUnk_6c;
    /* 70 */ s16 mUnk_70;
    /* 72 */ s16 mUnk_72;
    /* 74 */ s16 mUnk_74;
    /* 76 */ s16 mUnk_76;
    /* 78 */ s16 mUnk_78;
    /* 7a */ u8 mUnk_7a;
    /* 7b */ u8 mUnk_7b;
    /* 7c */ u8 mUnk_7c;
    /* 7d */ u8 pad_7d[0x3];
    /* 80 */ TouchShadowObj *mUnk_80;
};

class SubTextureObj : public Obj {
public:
    SubTextureObj();
    virtual ~SubTextureObj();
    virtual void vfunc_0c();
    virtual void vfunc_10();

    /* 4c */ void *mUnk_4c;
    /* 50 */ s32 mUnk_50;
    /* 54 */ u8 mUnk_54;
    /* 58 */ s32 mUnk_58;
};

class UnkStruct_0206fe3c : public TouchObj {
public:
    UnkStruct_0206fe3c(u16 a) : TouchObj(a) {
        mUnk_6c = 0;
    }
    UnkStruct_0206fe3c(UnkStruct_0206fe3c &a) : TouchObj(a) {
        mUnk_6c = a.mUnk_6c;
    }
    virtual ~UnkStruct_0206fe3c();
    virtual void vfunc_08();

    /* 6c */ s32 mUnk_6c;
};

class MenuRangerTest : public MenuMissionQuestBase {
public:
    MenuRangerTest(s32 *a);
    virtual ~MenuRangerTest();
    virtual s32 func_v6();
    virtual s32 func_v26();
    virtual void func_v27(s32 a);
    virtual s32 func_v28();
    virtual void func_v29();
};

class MenuCaptureCompe : public MenuMissionQuestBase {
public:
    MenuCaptureCompe(s32 *a);
    virtual ~MenuCaptureCompe();
    virtual s32 func_v6();
    virtual s32 func_v26();
    virtual void func_v27(s32 a);
    virtual s32 func_v28();
};

class MenuRangerTestRanking : public MenuRankingBase {
public:
    MenuRangerTestRanking(s32 *a);
    virtual ~MenuRangerTestRanking();
    virtual s32 func_v6();
    virtual void func_v26();
};

class MenuCaptureCompeRanking : public MenuRankingBase {
public:
    MenuCaptureCompeRanking(s32 *a);
    virtual ~MenuCaptureCompeRanking();
    virtual s32 func_v6();
    virtual void func_v26();
};

class MenuSetUpSub : public MenuSetUpBase {
public:
    MenuSetUpSub(s32 *a);
    virtual ~MenuSetUpSub();
    void func_02083e1c();
    virtual s32 func_v26();
};

struct Unk0207e554B;
struct Unk0207e554C;

struct Unk02083c0c {
    Unk02083c0c() : mUnk_00(0), mUnk_04(0), mUnk_08(0), mUnk_0c(0), mUnk_10(0), mUnk_14(1) {}
    ~Unk02083c0c();

    /* 00 */ void *mUnk_00;
    /* 04 */ Unk0207e554C *mUnk_04;
    /* 08 */ Unk0207e554B *mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ u8 mUnk_14;
};

s32 func_02083bac(Unk02083c0c *a, s32 b);
s32 func_02083be0(Unk02083c0c *a, s32 b);
BOOL func_02083c0c(Unk02083c0c *a, s32 b);
void func_020845ac(MenuSetUpBase *a, s32 b, s32 c);
extern char data_020eb398[];
extern char data_020eb3b0[];
extern char data_020eb3c4[];
extern char data_020eb3dc[];

class MenuPokemonBase : public MenuBase {
public:
    MenuPokemonBase(const Unk020737c8D &a);
    virtual ~MenuPokemonBase();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6(s32 a, s32 b, s32 c);
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9(s32 a, s32 b);
    virtual void func_v10(s32 a);
    virtual void func_v11(s32 a, s32 b, s32 c);
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual s32 func_v18();
    virtual s32 func_v19();
    virtual void func_v20(s32 a, s32 b);
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25();
    virtual s32 func_v26() = 0;
    virtual void func_v27() = 0;
    virtual void func_v28() = 0;
    virtual void func_v29() = 0;
    virtual void func_v30() = 0;
    virtual void func_v31() = 0;
    virtual void func_v32() = 0;

    /* 0042 */ u8 pad_0042[0x2];
    /* 0044 */ u32 mUnk_0044;
    /* 0048 */ u8 pad_0048[0x1188];
    /* 11d0 */ u32 mUnk_11d0;
    /* 11d4 */ u8 pad_11d4[0x1630];
    /* 2804 */ Unk02096248 mUnk_2804;
    /* 2828 */ u8 pad_2828[0x1cee];
    /* 4516 */ u8 pad_4516[0xb12];
    /* 5028 */ void *mUnk_5028;
    /* 502c */ void *mUnk_502c;
    /* 5030 */ void *mUnk_5030;
    /* 5034 */ void *mUnk_5034;
    /* 5038 */ Bg mUnk_5038;
    /* 5060 */ Bg mUnk_5060;
    /* 5088 */ Bg mUnk_5088;
    /* 50b0 */ Bg mUnk_50b0;
    /* 50d8 */ UnkStruct_0208eebc mUnk_50d8;
    /* 5148 */ s32 mUnk_5148;
    /* 514c */ Unk02083c0c mUnk_514c;
    /* 5164 */ UnkStruct_0208e818 mUnk_5164;
    /* 5fbc */ u8 mUnk_5fbc;
    /* 5fbd */ u8 mUnk_5fbd;
};

class MenuSetUp : public MenuSetUpBase, public BgHandle {
public:
    MenuSetUp(s32 *a);
    virtual ~MenuSetUp();
    void func_0208405c();
    virtual s32 func_v26();
    virtual void vfunc_2();
    virtual void vfunc_3();

    /* 7070 */ UnkStruct_0208fbf8 mUnk_7070;
};

#include "main/code_0201d69c.h"

struct Unk0207e554D;
class CursorObjBase;
class UnkStruct_0208fbf8;

extern char data_020eb158[];
extern char data_020eb170[];

struct Unk0207e554F {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ u16 mUnk_14;
    /* 16 */ u16 mUnk_16;
    /* 18 */ u16 mUnk_18;
    /* 1a */ u16 mUnk_1a;
};

class Unk0207e554G {
public:
    virtual void func_v0();
    virtual void func_v1();
    virtual void func_v2(s32 a);
};

class MenuFile : public MenuBase, public BgHandle {
public:
    void func_02078df0(u16 a);
    void func_0207932c(s32 a);
    void func_020789b4();
    void func_02078ac0();
    void func_02078b74();
    void func_02078c98(u8 a);
    void func_02078cdc();
    void func_02079d88();
    void func_02079dd8();
    s32 func_02079f04(s32 a);
    s32 func_02079f60(s32 a);
    s32 func_02079fbc(s32 a);
    s32 func_0207a018(s32 a);
    void func_0207a074();
    void func_0207a0e8(Unk0207e554F *a);
    void func_0207a148(Unk0207e554F *a);
    void func_0207a1a8();
    void func_0207a2e4(Unk0207e554F *a);
    void func_0207a350();
    void func_0207a3ac(Unk0207e554F *a);
    void func_0207a418();
    void func_0207a524();
    void func_0207a630();
    void func_0207a6c8(Unk0207e554F *a);
    void func_0207a728(Unk0207e554F *a);
    void func_0207a788(Unk0207e554F *a);
    void func_0207a7f4(Unk0207e554F *a);
    u16 func_0207a8c0(Unk0207e554F *a, u16 b);
    void func_0207a9a0();
    void func_0207ab7c(s32 a);
    void func_0207abcc(s32 a, s32 b, s32 c, s32 d, s32 e);
    void func_0207ac7c(s32 a);
    void func_0207acdc();
    void func_0207b038();
    void func_0207b554();
    void func_0207b724(s32 a);
    void func_0207b7c0(s32 a, s32 b);
    void func_0207ba68(s32 a);
    void func_0207babc();
    void func_0207bb48();
    void func_0207bc10();
    void func_0207bd4c();
    void func_0207be3c();
    void func_0207bf94();
    void func_0207bfe8();
    void func_0207c088();
    void func_0207c108();
    void func_0207c338();
    void func_0207c418();
    void func_0207c450();
    void func_0207c718();
    void func_0207c73c();
    void func_0207c77c();
    void func_0207c8a4();
    void func_0207c9e8();
    void func_0207ca44();
    void func_0207ca94();
    void func_0207cb08();
    void func_0207cb7c();
    void func_0207cc14();
    void func_0207cd5c();
    void func_0207ce64();
    void func_0207cf8c();
    void func_0207cfe8();
    void func_0207d128();
    void func_0207d198();
    void func_0207d270();
    void func_0207d670();
    void func_0207d7e8();
    void func_0207d860();
    void func_0207da4c();
    s32 func_0207e0a4();
    s32 func_0207e15c();
    void func_0207e20c();
    void func_0207dae0();
    MenuFile(const Unk020737c8D &a);
    virtual ~MenuFile();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9(s32 a, s32 b);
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
    virtual void vfunc_2();
    virtual void vfunc_3();

    /* 0050 */ u32 mUnk_0050;
    /* 0054 */ u8 pad_0054[0x117c];
    /* 11d0 */ u32 mUnk_11d0;
    /* 11d4 */ u8 pad_11d4[0x2dbc];
    /* 3f90 */ Unk02096248 mUnk_3f90;
    /* 3fb4 */ u32 mUnk_3fb4;
    /* 3fb8 */ u8 pad_3fb8[0x55e];
    /* 4516 */ u8 pad_4516[0x1a9e];
    /* 5fb4 */ u8 mUnk_5fb4[0x1000];
    /* 6fb4 */ void *mUnk_6fb4;
    /* 6fb8 */ void *mUnk_6fb8;
    /* 6fbc */ void *mUnk_6fbc;
    /* 6fc0 */ void *mUnk_6fc0;
    /* 6fc4 */ Bg mUnk_6fc4;
    /* 6fec */ Bg mUnk_6fec;
    /* 7014 */ Bg mUnk_7014;
    /* 703c */ Bg mUnk_703c;
    /* 7064 */ void *mUnk_7064;
    /* 7068 */ void *mUnk_7068;
    /* 706c */ void *mUnk_706c;
    /* 7070 */ void *mUnk_7070;
    /* 7074 */ void *mUnk_7074;
    /* 7078 */ void *mUnk_7078;
    /* 707c */ CursorObjBase *mUnk_707c[3];
    /* 7088 */ Unk0207e554D *mUnk_7088[16];
    /* 70c8 */ Obj *mUnk_70c8[14];
    /* 7100 */ Obj *mUnk_7100[10];
    /* 7128 */ Obj *mUnk_7128[7];
    /* 7144 */ Obj *mUnk_7144[3];
    /* 7150 */ Unk02083c0c mUnk_7150;
    /* 7168 */ UnkStruct_0208e818 mUnk_7168;
    /* 7fc0 */ UnkStruct_0208fbf8 *mUnk_7fc0;
    /* 7fc4 */ u16 mUnk_7fc4;
    /* 7fc6 */ u16 mUnk_7fc6;
    /* 7fc8 */ u8 mUnk_7fc8;
    /* 7fc9 */ u8 pad_7fc9[0x1];
    /* 7fca */ u16 mUnk_7fca[214];
    /* 8176 */ u8 pad_8176[0x2];
    /* 8178 */ s32 mUnk_8178;
    /* 817c */ s32 mUnk_817c;
    /* 8180 */ s32 mUnk_8180;
    /* 8184 */ s32 mUnk_8184;
    /* 8188 */ s32 mUnk_8188;
    /* 818c */ s32 mUnk_818c;
    /* 8190 */ s32 mUnk_8190;
    /* 8194 */ s32 mUnk_8194;
    /* 8198 */ s32 mUnk_8198;
    /* 819c */ s32 mUnk_819c;
    /* 81a0 */ s16 mUnk_81a0;
    /* 81a2 */ s16 mUnk_81a2;
    /* 81a4 */ u8 mUnk_81a4;
    /* 81a5 */ u8 mUnk_81a5;
    /* 81a6 */ u8 mUnk_81a6;
    /* 81a7 */ u8 mUnk_81a7;
    /* 81a8 */ u8 mUnk_81a8;
    /* 81a9 */ u8 mUnk_81a9;
    /* 81aa */ u8 mUnk_81aa;
    /* 81ab */ u8 mUnk_81ab;
    /* 81ac */ u8 mUnk_81ac;
    /* 81ad */ u8 mUnk_81ad;
    /* 81ae */ u8 mUnk_81ae;
    /* 81af */ u8 mUnk_81af;
    /* 81b0 */ u8 mUnk_81b0;
};

s32 func_0207efd0(MenuPokemonBase *a, u16 b, u16 c);
extern u8 data_020ea2dc[];
extern u8 data_020de488[];

struct Unk0207e270A {
    /* 00 */ s16 mUnk_00[4];
};

struct Unk0207e270B {
    /* 00 */ u8 mUnk_00[4];
};

struct Unk0207e270C {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ u16 mUnk_04;
    /* 06 */ u8 pad_06[0x56];
};

class MenuPokemonTap;

struct Unk0207fe9cA {
    /* 00 */ s16 mUnk_00[7];
};

s32 func_020807f4(MenuPokemonTap *a, s32 b, s32 c);

// Declared here until the code that defines them is added.

extern char data_020eb158[];
extern char data_020eb170[];
extern char data_020eb2a0[];
extern char data_020eb2b8[];
extern char data_020eb2d8[];
extern char data_020eb2f0[];
extern char data_020eb300[];

// Menu screen for one yakumono: its name, text, picture and the icons of the Pokemon moves it lists.
class MenuYakumono : public MenuPokemonBase {
public:
    MenuYakumono(const Unk020737c8D &a);
    virtual ~MenuYakumono();
    virtual s32 func_v6(s32 a, s32 b, s32 c);
    virtual s32 func_v26();
    virtual void func_v27();
    virtual void func_v28();
    virtual void func_v29();
    virtual void func_v30();
    virtual void func_v31();
    virtual void func_v32();

    /* 5fbe */ u8 pad_5fbe[0x2];
    /* 5fc0 */ void *mUnk_5fc0;
    /* 5fc4 */ Obj *mUnk_5fc4[12];
};

class MenuPokemonNewEntry : public MenuPokemonBase {
public:
    MenuPokemonNewEntry(const Unk020737c8D &a);
    virtual ~MenuPokemonNewEntry();
    virtual s32 func_v6(s32 a, s32 b, s32 c);
    virtual s32 func_v26();
    virtual void func_v27();
    virtual void func_v28();
    virtual void func_v29();
    virtual void func_v30();
    virtual void func_v31();
    virtual void func_v32();

    /* 5fbe */ u8 pad_5fbe[0x2];
    /* 5fc0 */ void *mUnk_5fc0;
    /* 5fc4 */ Obj *mUnk_5fc4[3];
};

class MenuPokemon;

s32 func_02081b3c(MenuPokemon *a, s32 b, s32 c);
void func_02081bc8(MenuPokemon *a, s32 b);
void func_02081c00(MenuPokemon *a);
void func_02081d50(MenuPokemon *a);
void func_02081e50(MenuPokemon *a);

class MenuPokemonTap : public MenuPokemonBase {
public:
    MenuPokemonTap(const Unk020737c8D &a, s32 b);
    virtual ~MenuPokemonTap();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6(s32 a, s32 b, s32 c);
    virtual void func_v10(s32 a);
    virtual void func_v11(s32 a, s32 b, s32 c);
    virtual s32 func_v26();
    virtual void func_v27();
    virtual void func_v28();
    virtual void func_v29();
    virtual void func_v30();
    virtual void func_v31();
    virtual void func_v32();
    virtual void func_v33();
    virtual void func_v34();

    /* 5fbe */ u8 pad_5fbe[0x2];
    /* 5fc0 */ void *mUnk_5fc0;
    /* 5fc4 */ void *mUnk_5fc4;
    /* 5fc8 */ Obj *mUnk_5fc8;
    /* 5fcc */ Obj *mUnk_5fcc[3];
    /* 5fd8 */ s32 mUnk_5fd8;
    /* 5fdc */ s32 mUnk_5fdc;
    /* 5fe0 */ s32 mUnk_5fe0;
    /* 5fe4 */ u8 mUnk_5fe4;
};

struct Unk02082178A {
    /* 00 */ s16 mUnk_00[7];
};

extern char data_020eb2a0[];
extern char data_020eb2b8[];
extern char data_020eb158[];
extern char data_020eb300[];
extern char data_020eb2d8[];
extern char data_020eb2f0[];

class MenuPokemon : public MenuPokemonBase {
public:
    MenuPokemon(const Unk020737c8D &a, s32 b, s32 c);
    virtual ~MenuPokemon();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6(s32 a, s32 b, s32 c);
    virtual s32 func_v9(s32 a, s32 b);
    virtual void func_v10(s32 a);
    virtual void func_v11(s32 a, s32 b, s32 c);
    virtual void func_v20(s32 a, s32 b);
    virtual s32 func_v26();
    virtual void func_v27();
    virtual void func_v28();
    virtual void func_v29();
    virtual void func_v30();
    virtual void func_v31();
    virtual void func_v32();

    /* 5fbe */ u8 pad_5fbe[0x2];
    /* 5fc0 */ void *mUnk_5fc0;
    /* 5fc4 */ void *mUnk_5fc4;
    /* 5fc8 */ Obj *mUnk_5fc8[5];
    /* 5fdc */ Obj *mUnk_5fdc[3];
    /* 5fe8 */ s32 mUnk_5fe8;
    /* 5fec */ s32 mUnk_5fec;
    /* 5ff0 */ UnkStruct_0208eebc mUnk_5ff0;
    /* 6060 */ UnkStruct_0208eebc mUnk_6060;
    /* 60d0 */ s32 mUnk_60d0;
    /* 60d4 */ s32 mUnk_60d4;
    /* 60d8 */ s32 mUnk_60d8;
    /* 60dc */ s32 mUnk_60dc;
    /* 60e0 */ s32 mUnk_60e0;
    /* 60e4 */ s32 mUnk_60e4;
    /* 60e8 */ s32 mUnk_60e8;
    /* 60ec */ u8 mUnk_60ec;
    /* 60ed */ u8 mUnk_60ed;
};

class MenuPlayer;

u8 func_02088990(MenuPlayer *a, s32 b, s32 c);
void func_02088a1c(MenuPlayer *a);

struct Unk020e95ac {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
};

extern Unk020e95ac data_020e95ac[];
extern u8 data_020e9074[];

class MenuPlayerNoMenu : public MenuPlayerSub {
public:
    MenuPlayerNoMenu(s32 *a);
    virtual ~MenuPlayerNoMenu();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4();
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

    /* 4516 */ u8 pad_4516[0x802];
    /* 4d18 */ void *mUnk_4d18;
    /* 4d1c */ Bg mUnk_4d1c;
    /* 4d44 */ u8 mUnk_4d44;
};

class UnkStruct_02097b48;
class MessageWindow;

class MenuPlayer : public MenuPlayerSub {
public:
    MenuPlayer(s32 *a);
    virtual ~MenuPlayer();
    virtual s32 func_02088c34();
    virtual void func_v3();
    virtual void func_v4();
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

    /* 4516 */ u8 pad_4516[0x802];
    /* 4d18 */ void *mUnk_4d18;
    /* 4d1c */ Bg mUnk_4d1c;
    /* 4d44 */ UnkStruct_02097b48 *mUnk_4d44;
    /* 4d48 */ MessageWindow *mUnk_4d48;
    /* 4d4c */ UnkStruct_0208eebc mUnk_4d4c;
    /* 4dbc */ u8 mUnk_4dbc;
    /* 4dbd */ u8 mUnk_4dbd;
};

void func_0208ddd4(SubTextureObj *a);
void func_0208de00(SubTextureObj *a, s32 b);

#include "main/code_0206facc.h"

void func_0208de18(SubTextureObj *a, const char *b, s32 c);
void func_0208dea0(SubTextureObj *a, const char *b, const char *c, s32 d);
void func_0208df2c(CursorObjBase *a);
void func_0208df34(CursorObjBase *a, s32 b);
void func_0208df3c(CursorObjBase *a, u8 b);
void func_0208df44(CursorObjBase *a, s32 b, s32 c, signed char d, signed char e, u8 f);
void func_0208df64(CursorObjBase *a, s32 b, s32 c, s32 d);
void func_0208e020(CursorObjBase *a, s32 b);
void func_0208e040(CursorObjBase *a, s32 b, s32 c, s32 d, s32 e, u8 f, u8 g);
void func_0208e074(CursorObjBase *a, s32 b, s32 c, s32 d, s32 e, u8 f, u8 g);
void func_0208e114(CursorObjBase *a, u32 b, s32 c);

void func_0208e140(CursorObjBase *p, s32 q, s32 r);

struct Unk0207e554D;
class UnkStruct_0208e818;

extern void *data_020eb848[];
extern void *data_020e8fec[];
extern void *data_020e9040[];

void func_0208e160(CursorObjBase *a, s32 b);
CursorObjBase *func_0208e19c(CursorObjBase *a);
void func_0208e1d4(Unk0207e554D *a, s32 b, s32 c, s32 d, signed char e);
void func_0208e238(Unk0207e554D *a);
void func_0208e2a8(Unk0207e554D *a, s32 b, s32 c);
void func_0208e2c4(Unk0207e554D *a, u8 b);
void func_0208e2fc(Unk0207e554D *a, s32 b, s32 c);
void func_0208e334(Unk0207e554D *a, s32 b);
void func_0208e350(Unk0207e554D *a, s32 b);
Unk0207e554D *func_0208e3bc(Unk0207e554D *a);
Unk0207e554D *func_0208e404(Unk0207e554D *a);
CursorObjBase *func_0208e5cc(CursorObjBase *a, CursorObjBase *b);
CursorObjBase *func_0208e640(CursorObjBase *a, u8 b, s32 c, s32 d, s32 e, s32 f, u32 g);
CursorObjBase *func_0208e698(CursorObjBase *a, s32 b);
void func_0208e448(CursorObjBase *a, Obj *b, s32 c, s32 d);
void func_0208e458(CursorObjBase *a);
void func_0208e468(CursorObjBase *a, s16 b, s16 c, u8 d, s16 e);
void func_0208e6e0(UnkStruct_0208e818 *a, s16 b, s16 c);

#include "main/code_020346f0.h"
#include "main/code_02029f5c.h"
#include "main/code_020b20b0.h"

class MenuClearChecker;

struct Unk020ea6d4 {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u8 pad_04[0xc];
};

extern Unk020ea6d4 data_020ea6d4[];
extern Unk020ea6d4 data_020ea6d8[];
extern Unk020ea6d4 data_020ea6dc[];
extern Unk020ea6d4 data_020ea6e0[];

void func_02073eb8(MenuClearChecker *a, int b, signed char c);
void func_02074308(MenuClearChecker *a);
void func_02074480(MenuClearChecker *a);
void func_020745ec(MenuClearChecker *a);
void func_020746f8(MenuClearChecker *a);

class MenuClearChecker;

class UnkStruct_02074ad4B {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2(int a);
    /* 04 */ u8 mUnk_04[0x14];
};

struct UnkStruct_02074ad4E {
    /* 00 */ u8 mUnk_00[0x2d];
    /* 2d */ u8 mUnk_2d;
};

struct Unk02001af4 {
    Unk02001af4();
    ~Unk02001af4();

    /* 0x0 */ u8 mUnk_00;
    /* 0x1 */ u8 mUnk_01;
    /* 0x2 */ u16 mUnk_02;
    /* 0x4 */ u16 mUnk_04;
    /* 0x6 */ u16 mUnk_06;
    /* 0x8 */ u16 mUnk_08;
    /* 0xa */ u16 mUnk_0a;
    /* 0xc */ u16 mUnk_0c;
    /* 0xe */ u8 pad_0e[0x2];
    /* 0x10 */ s32 mUnk_10;
    /* 0x14 */ Unk020346f0D mUnk_14;
};

struct Unk020aef18C;

struct UnkStruct_020f1878 {
    UnkStruct_020f1878();
    ~UnkStruct_020f1878();

    /* 00 */ Unk02001af4 mUnk_00;
    /* 1c */ Unk02001af4 mUnk_1c;
    /* 38 */ Unk02001af4 mUnk_38;
    /* 54 */ Unk02001af4 mUnk_54;
    /* 70 */ Unk02001af4 mUnk_70[1];
    /* 8c */ Unk02001af4 mUnk_8c[1];
    /* a8 */ s32 mUnk_a8;
    /* ac */ s32 mUnk_ac;
    /* b0 */ u8 mUnk_b0;
    /* b1 */ u8 mUnk_b1;
    /* b2 */ u16 mUnk_b2[3];
    /* b8 */ Unk020aef18C *mUnk_b8;
    /* bc */ Unk020aef18C *mUnk_bc;
};

class UnkStruct_020f18c8B {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2();
    virtual void vfunc_3();
    virtual void vfunc_4();
    virtual void vfunc_5();
    virtual void vfunc_6();
    virtual void vfunc_7();
    virtual void vfunc_8();
    virtual void vfunc_9();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual u32 vfunc_25(int a);
    virtual void vfunc_26();
    virtual u32 vfunc_27(int a);
    virtual u32 vfunc_28(int a);
    virtual void vfunc_29(int a, int b);
};

class UnkStruct_0208a3b0 {
public:
    UnkStruct_0208a3b0();
    virtual ~UnkStruct_0208a3b0();
    virtual void vfunc_1();
    virtual void vfunc_2();
    virtual void vfunc_3();
    virtual int vfunc_4();

    /* 0004 */ UnkStruct_02074ad4B mUnk_04;
    /* 001c */ u16 mUnk_1c;
    /* 001e */ s16 mUnk_1e;
    /* 0020 */ u8 mUnk_20[0x12];
    /* 0032 */ u8 mUnk_32;
    /* 0033 */ u8 mUnk_33;
    /* 0034 */ u8 pad_34[2];
    /* 0036 */ u8 mUnk_36;
    /* 0037 */ u8 mUnk_37[0xaf1];
    /* 0b28 */ u32 mUnk_b28;
    /* 0b2c */ u8 mUnk_b2c[0x7fc];
    /* 1328 */ void *mUnk_1328;
    /* 132c */ Unk0202ba08 mUnk_132c;
    /* 1354 */ u8 mUnk_1354[0xe4];
    /* 1438 */ u32 mUnk_1438;
    /* 143c */ u32 mUnk_143c;
    /* 1440 */ Obj *mUnk_1440;
    /* 1444 */ Obj *mUnk_1444[5];
    /* 1458 */ Obj *mUnk_1458[3];
    /* 1464 */ Obj *mUnk_1464[7];
    /* 1480 */ Obj *mUnk_1480[4];
    /* 1490 */ u32 mUnk_1490;
    /* 1494 */ u32 mUnk_1494;
    /* 1498 */ u32 mUnk_1498;
    /* 149c */ s32 mUnk_149c;
    /* 14a0 */ u8 mUnk_14a0[0x3078];
};

class MenuClearChecker : public UnkStruct_0208a3b0, public BgHandle {
public:
    MenuClearChecker(s32 *a);
    virtual ~MenuClearChecker();
    virtual void vfunc_2();
    virtual void vfunc_3();

    int func_02074ad4(int a, int b);
    int func_02074b44();
    void func_02074b64();
    int func_02074b84();
    void func_020753f0();
    void func_0207548c();
    void func_02075528();

    /* 4524 */ u32 mUnk_4524;
    /* 4528 */ u8 pad_4528[0x2fc];
    /* 4824 */ u32 mUnk_4824;
    /* 4828 */ u8 pad_4828[0xfc];
    /* 4924 */ u32 mUnk_4924;
    /* 4928 */ u8 pad_4928[0x25fc];
    /* 6f24 */ Unk02096248 mUnk_6f24;
    /* 6f48 */ u8 mUnk_6f48[0x1800];
    /* 8748 */ void *mUnk_8748;
    /* 874c */ void *mUnk_874c;
    /* 8750 */ Bg mUnk_8750;
    /* 8778 */ Bg mUnk_8778;
    /* 87a0 */ UnkStruct_0208e818 mUnk_87a0;
    /* 95f8 */ UnkStruct_0208fbf8 mUnk_95f8;
    /* a2c0 */ void *mUnk_a2c0;
    /* a2c4 */ void *mUnk_a2c4;
    /* a2c8 */ CursorObjBase *mUnk_a2c8;
    /* a2cc */ CursorObjBase *mUnk_a2cc[4];
    /* a2dc */ ScrollBarCtrl mUnk_a2dc;
    /* a310 */ u16 mUnk_a310;
    /* a312 */ u8 mUnk_a312;
    /* a313 */ u8 mUnk_a313;
    /* a314 */ u8 mUnk_a314;
    /* a315 */ u8 mUnk_a315;
};

extern UnkStruct_020f1878 *data_020f1878;
extern Unk020b6714 *data_020f5008;
extern u8 data_020ea48c[];
extern s32 data_020eaa10[];

int func_02020278(void *a);
int func_0202025c(void *a);
void func_0208cc78(MenuClearChecker *a, int b);
void operator delete(void *a);
void func_0201d5a8(BgHandle &a);
void func_0202a148(void *a, int b);

#include "main/code_0202ad04.h"
#include "main/code_02063384.h"
#include "main/code_02020470.h"

struct Obj;
class Unk020f4724B;
class SubTextureObj;

struct Unk0207018c {
    /* 0x00 */ u8 pad_00[0xa8];
    /* 0xa8 */ Obj *mUnk_a8;
};

class Unk020f4724E {
public:
    Unk020f4724E() {
        func_02020474(this);
    }
    ~Unk020f4724E() {
        func_02020470(this);
    }
};

typedef struct MenuMgr : public Unk020f4724E {
    MenuMgr();
    virtual ~MenuMgr();

    /* 004 */ HSN::HeapExpBuf mUnk_004;
    /* 03c */ BgMgr mUnk_03c;
    /* 08c */ UnkStruct_020b7ac8 mUnk_08c;
    /* 09c */ Unk020f4724B *mUnk_09c;
    /* 0a0 */ s32 mUnk_0a0;
    /* 0a4 */ s32 mUnk_0a4;
    /* 0a8 */ SubTextureObj *mUnk_0a8;
    /* 0ac */ s32 mUnk_0ac;
    /* 0b0 */ s32 mUnk_0b0;
    /* 0b4 */ Unk02063384 mUnk_0b4;
    /* 204 */ s32 mUnk_204;
    /* 208 */ MenuCompeTimer mUnk_208;
    /* 270 */ u32 mUnk_270[7];
    /* 28c */ u32 mUnk_28c[7];
    /* 2a8 */ u16 mUnk_2a8;
    /* 2aa */ u8 mUnk_2aa;
    /* 2ab */ u8 pad_2ab;
    /* 2ac */ s32 mUnk_2ac;
    /* 2b0 */ u16 mUnk_2b0;
    /* 2b2 */ u16 mUnk_2b2;
    /* 2b4 */ u16 mUnk_2b4;
    /* 2b6 */ s16 mUnk_2b6;
    /* 2b8 */ s32 mUnk_2b8;
    /* 2bc */ s32 mUnk_2bc;
    /* 2c0 */ s32 mUnk_2c0;
    /* 2c4 */ s32 mUnk_2c4;
    /* 2c8 */ u8 mUnk_2c8;
    /* 2c9 */ u8 mUnk_2c9;
    /* 2ca */ u8 mUnk_2ca;
    /* 2cb */ u8 mUnk_2cb;
    /* 2cc */ u8 mUnk_2cc;
    /* 2cd */ u8 mUnk_2cd;
    /* 2ce */ u8 mUnk_2ce;
    /* 2cf */ u8 pad_2cf;
    /* 2d0 */ u8 mUnk_2d0;
    /* 2d1 */ u8 pad_2d1[0x3];
    /* 2d4 */ s32 mUnk_2d4;
    /* 2d8 */ s32 mUnk_2d8;
    /* 2dc */ u8 mUnk_2dc;
    /* 2dd */ signed char mUnk_2dd;
} MenuMgr;

void func_0207018c(MenuMgr *a, s32 b);

s32 func_020701a0(Unk0207018c *a);
s32 func_020701b8(Unk0207018c *a);

struct Unk020707e8 {
    /* 0x00 */ u8 pad_00[0xb4];
    /* 0xb4 */ Unk02063384 mUnk_b4;
};

void func_020707e8(Unk020707e8 *a);

void func_0208e938(UnkStruct_0208eebc *a, s32 b, s32 c, s32 d, signed char e, signed char f, signed char g);

s32 func_0208ea0c(UnkStruct_0208eebc *a);

u8 func_0208ea70(UnkStruct_0208eebc *a, s32 b, s32 c);

extern u8 data_020ea804[][12];

int func_0208f0e8(UnkStruct_0208fbf8 *a);

#include "main/code_020b2690.h"
#include "main/code_02000b88.h"

class TouchShadowObj : public Obj {
public:
    TouchShadowObj(UnkStruct_0208fffc &a) : Obj(a) {
        mUnk_4c = 0;
        mUnk_50 = 2;
        mUnk_52 = 2;
        mUnk_4c = &a;
    }
    virtual ~TouchShadowObj();
    virtual void vfunc_08();

    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }

    /* 4c */ UnkStruct_0208fffc *mUnk_4c;
    /* 50 */ s16 mUnk_50;
    /* 52 */ s16 mUnk_52;
};

class Unk0208f8c8E {
public:
    Unk0208f8c8E() {
        mUnk_00 = data_020f1864->mUnk_00;
        mUnk_04 = 1;
    }
    ~Unk0208f8c8E() {
        mUnk_00->mUnk_21 = mUnk_04;
    }

    /* 0x00 */ UnkStruct_020b2690 *mUnk_00;
    /* 0x04 */ u8 mUnk_04;
};

extern u8 data_020ea9a4[];
extern u8 data_020ea9a5[];
extern char data_020ead1c[];
