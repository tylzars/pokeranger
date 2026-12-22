#pragma once

#include "types.h"
#include "main/code_020295fc.h"
#include "main/code_02097f4c.h"
#include "main/code_02098950.h"
#include "main/code_02097e70.h"
#include "main/code_020b7ac8.h"
#include "main/code_02096248.h"

struct Unk020f4754;
class MessageWindow;

s32 func_02098a3c(Unk020f4754 *a, MessageWindow *b);
void func_02098a58(Unk020f4754 *a, s32 b);

struct Unk02098a8cB {
    /* 0x00 */ u8 pad_00[0x4c];
    /* 0x4c */ u8 mUnk_4c;
    /* 0x4d */ u8 mUnk_4d;
};

struct Unk02098a8c {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ Unk02098a8cB *mUnk_34[8];
};

Unk02098a8cB *func_02098a8c(Unk02098a8c *a, u8 b);
void func_02098ab4(Unk02098a8c *a, Unk02098a8cB *b);

struct Unk0209a610B;
struct Unk020b5214B;

typedef void (*Unk020eda40)(void *a, u32 b, u32 c);

extern Unk020eda40 data_020eda40[];
extern Unk020eda40 data_020eda44[];
extern char data_020edb90[];
extern char data_020edbac[];
extern Unk0209a610B data_020df178;
extern Unk0209a610B data_020df160;
extern Unk0209a610B data_020df190;
extern Unk0209a610B data_020df19c;

u32 func_02098ad4(Unk020f4754 *a, u32 b, s32 c);
void func_02098b48(Unk020f4754 *a);
void func_02098d1c(Unk020f4754 *a, s32 b, u32 c);
Unk020b5214B **func_02098d78(Unk020f4754 *a, u32 b);
void *func_02098da8(Unk020f4754 *a, s32 b);
void func_02098e70(Unk020f4754 *a, MessageWindow *b, s32 c);
Unk020f4754 *func_02098f18(Unk020f4754 *a);
Unk020f4754 *func_02098fac(Unk020f4754 *a);
void func_02098ffc(MessageWindow *a, u16 *b);
void func_02099104(MessageWindow *a, u32 b);
void func_02099128(MessageWindow *a, u16 *b);
void func_020991c4(MessageWindow *a);
void func_02099220(MessageWindow *a);
void func_02099278(MessageWindow *a);
void func_02099388(MessageWindow *a);
void func_02099390(MessageWindow *a, u16 **b);

extern Unk0209a610B data_020df148;
extern Unk0209a610B data_020df154;
extern Unk0209a610B data_020df1a8;
extern Unk0209a610B data_020df1b4;
extern Unk0209a610B data_020df1c0;
extern Unk0209a610B data_020df1cc;

void func_02099b40(MessageWindow *a, u32 b);

class MessageWindowObject;

struct Unk0209a610B {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
};

void func_02099c90(MessageWindow *a, u8 b, u8 c);

void func_02099e20(MessageWindow *a, s32 b);
void func_02099e3c(MessageWindow *a, s32 b);

class UnkStruct_02099e88 {
public:
    virtual ~UnkStruct_02099e88();

    /* 0x04 */ u8 pad_04[0x48];
    /* 0x4c */ UnkStruct_02099e88 *mUnk_4c;
};

void func_0209a054(MessageWindow *a, s32 b);

extern const char *data_020eda80[];
extern const char *data_020eda84[];
extern const char *data_020eda88[];
extern s32 data_020eda8c[];

struct Unk0209a3a8 {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ s32 mUnk_0c;
    /* 0x10 */ s32 mUnk_10;
    /* 0x14 */ Unk0209a610B mUnk_14;
    /* 0x20 */ Unk0209a610B mUnk_20;
    /* 0x2c */ s32 mUnk_2c;
    /* 0x30 */ s32 mUnk_30;
};

struct Unk0209a3a8B {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ const char *mUnk_04;
    /* 0x08 */ const char *mUnk_08;
    /* 0x0c */ u8 mUnk_0c;
    /* 0x0d */ u8 mUnk_0d;
    /* 0x0e */ u8 pad_0e[0x2];
};

extern Unk0209a3a8B data_020ed664[];

extern Unk0209a610B data_020df184;
extern Unk0209a610B data_020df16c;
extern char data_020edbe0[];
extern char data_020edbf4[];

class MessageWindowObject : public Obj {
public:
    MessageWindowObject(Obj &a, s32 b, s32 c, s32 d);
    MessageWindowObject(s32 b, s32 c, s32 d, u8 *e);
    virtual ~MessageWindowObject();

    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }

    /* 4c */ MessageWindowObject *mUnk_4c;
    /* 50 */ s32 mUnk_50;
    /* 54 */ void *mUnk_54;
    /* 58 */ u8 mUnk_58;
    /* 59 */ u8 mUnk_59;
    /* 5a */ u8 pad_5a[0x2];
    /* 5c */ void *mUnk_5c;
};

MessageWindowObject *func_0209a818(MessageWindowObject *a, s32 b);
void func_0209a830(Obj *a, s32 b, s32 c);
void func_0209aaa0(s32 a, void *b, u32 c, s32 d);

class Unk0209a708A {
public:
    Unk0209a708A() {
        func_02098950((Unk02097f4c *) ((u8 *) this + 0x1c));
    }
};

class MessageWindow : public Unk0209a708A, public MessageBitmap {
public:
    MessageWindow(s32 b, s32 c, s32 d, s32 e, s32 f);
    MessageWindow(Unk0209a3a8 *b);

    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    ~MessageWindow();
    virtual void func_v0();
    virtual s32 func_v1();
    void func_02099e88(UnkStruct_02099e88 *b);
    void func_02099bd8(s32 b);
    void func_02099cc0();
    void func_02099d5c(s32 b, s32 c);
    void func_02099df4(s32 b);
    void func_02099e68(u16 *b);
    void func_02099ea4(s32 b, s32 c, s32 d, s32 e);
    MessageWindowObject *func_02099f18(s32 b, s32 c, s32 d);
    void func_02099f88(s32 b);
    void func_0209a0ac();
    void func_0209a2b0(s32 b);
    void func_0209a314(s32 b, s32 c);
    void func_0209a350();
    void func_0209a3a8(Unk0209a3a8 *b);
    void func_02099b80(s32 b, s32 c);
    void func_02099404();

    /* 1c */ Unk02097f4c mUnk_1c;
    /* 48 */ u16 *mUnk_48;
    /* 4c */ u8 mUnk_4c;
    /* 4d */ u8 mUnk_4d;
    /* 4e */ u8 mUnk_4e;
    /* 4f */ u8 mUnk_4f;
    /* 50 */ u8 mUnk_50;
    /* 51 */ u8 mUnk_51;
    /* 52 */ u8 mUnk_52;
    /* 53 */ u8 mUnk_53;
    /* 54 */ u8 mUnk_54;
    /* 55 */ u8 mUnk_55;
    /* 56 */ u8 mUnk_56;
    /* 57 */ u8 mUnk_57;
    /* 58 */ u8 mUnk_58;
    /* 59 */ u8 mUnk_59;
    /* 5a */ u8 mUnk_5a;
    /* 5b */ u8 mUnk_5b;
    /* 5c */ void *mUnk_5c;
    /* 60 */ u8 *mUnk_60;
    /* 64 */ Unk020b5214B **mUnk_64;
    /* 68 */ Unk020b5214B **mUnk_68;
    /* 6c */ void *mUnk_6c;
    /* 70 */ u32 mUnk_70;
    /* 74 */ void *mUnk_74;
    /* 78 */ void *mUnk_78;
    /* 7c */ void *mUnk_7c;
    /* 80 */ Unk020b5214B **mUnk_80;
    /* 84 */ Unk020b5214B **mUnk_84;
    /* 88 */ u16 *mUnk_88;
    /* 8c */ u16 mUnk_8c;
    /* 8e */ u16 mUnk_8e;
    /* 90 */ u16 mUnk_90;
    /* 92 */ u16 mUnk_92;
    /* 94 */ Unk0209a610B mUnk_94;
    /* a0 */ Unk0209a610B mUnk_a0;
    /* ac */ u16 mUnk_ac[0x16];
    /* d8 */ u16 mUnk_d8;
    /* da */ u8 mUnk_da;
    /* db */ u8 mUnk_db;
    /* dc */ u8 mUnk_dc;
    /* dd */ u8 mUnk_dd;
    /* de */ u8 pad_de[0x2];
    /* e0 */ s32 mUnk_e0;
    /* e4 */ s32 mUnk_e4;
    /* e8 */ MessageWindowObject *mUnk_e8;
    /* ec */ MessageWindowObject *mUnk_ec;
    /* f0 */ u8 mUnk_f0[0x4];
    /* f4 */ u16 mUnk_f4;
    /* f6 */ u16 mUnk_f6;
    /* f8 */ UnkStruct_020b7ac8 mUnk_f8;
};

extern MessageWindow *data_020f4750;
