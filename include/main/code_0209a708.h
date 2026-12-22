#pragma once

#include "types.h"
#include "main/code_020295fc.h"
#include "main/code_02097f4c.h"
#include "main/code_02098950.h"
#include "main/code_02099bd8.h"
#include "main/code_02097ef0.h"
#include "main/code_020b7ac8.h"
#include "main/code_02096248.h"

struct Unk0209a3a8;
struct Unk020b5214B;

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
    virtual void func_v0();
    virtual s32 func_v1();
    ~MessageWindow();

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

extern s32 data_020f4750;
