#pragma once

#include "types.h"
#include "main/code_02096248.h"
#include "main/code_0207208c.h"
#include "main/code_02029284.h"
#include "main/code_02003260.h"

struct Unk0201c9c4B;
class UnkStruct_02096d18;

struct Unk020ebd00 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ const char *mUnk_04;
    /* 08 */ const char *mUnk_08;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u8 pad_0e[0x2];
};

extern Unk020ebd00 data_020ebd00[];
extern char data_020ebcac[];
extern char data_020ebd24[];
extern char data_020ebd3c[];
extern char data_020ebd54[];
extern char data_020ebd6c[];
extern char data_020ebd84[];
extern char data_020ebd9c[];
extern char data_020ebdb4[];
extern char data_020ebdcc[];
extern char data_020ebde4[];
extern char data_020ebdfc[];
extern char data_020ebe14[];
extern char data_020ebe2c[];
extern char data_020ebe44[];
extern char data_020ebe5c[];
extern char data_020ebe74[];
extern char data_020ebe8c[];
extern char data_020ebea4[];
extern char data_020ebebc[];
extern char data_020ebed4[];
extern char data_020ebeec[];
extern char data_020ebf04[];
extern char data_020ebf1c[];
extern char data_020ebf34[];
extern char data_020ebf4c[];
extern char data_020ebf64[];
extern char data_020ebf7c[];
extern char data_020ebf94[];
extern char data_020ebfac[];
extern char data_020ebfc4[];
extern char data_020ebfdc[];
extern char data_020ebff4[];
extern char data_020ec00c[];
extern char data_020ec024[];
extern u8 data_020ec0b4[];

Unk02096248B *func_02097440(Unk02096248B **a, s32 b);
void func_02097160(UnkStruct_02096d18 *a, s32 b);
void func_020972dc(UnkStruct_02096d18 *a);

class MsgWindow {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    MsgWindow();
    virtual ~MsgWindow();
    virtual void func_v2();

    /* 004 */ MsgWindow *mUnk_004;
    /* 008 */ MsgWindow *mUnk_008;
    /* 00c */ u8 mUnk_00c;
    /* 00d */ u8 pad_00d[0x3];
    /* 010 */ u8 mUnk_010;
    /* 011 */ u8 mUnk_011;
    /* 012 */ u8 mUnk_012;
    /* 013 */ u8 mUnk_013;
    /* 014 */ u8 mUnk_014;
    /* 015 */ u8 mUnk_015;
    /* 016 */ u8 mUnk_016;
    /* 017 */ u8 mUnk_017;
    /* 018 */ u8 mUnk_018;
    /* 019 */ u8 pad_019[0x7];
    /* 020 */ s32 mUnk_020;
    /* 024 */ u16 mUnk_024[0x300];
    /* 624 */ Unk0201c9c4B *mUnk_624;
    /* 628 */ Unk02096248 mUnk_628;
    /* 64c */ u8 mUnk_64c;
    /* 64d */ u8 mUnk_64d;
    /* 64e */ u16 mUnk_64e[0x201];
    /* a50 */ s32 mUnk_a50;
    /* a54 */ u16 mUnk_a54;
    /* a56 */ u16 mUnk_a56;
    /* a58 */ u16 mUnk_a58;
    /* a5a */ u8 mUnk_a5a;
    /* a5b */ u8 pad_a5b[0x1];
    /* a5c */ u16 mUnk_a5c;
    /* a5e */ u8 mUnk_a5e;
    /* a5f */ u8 pad_a5f[0x1];
    /* a60 */ s32 mUnk_a60;
    /* a64 */ void (*mUnk_a64)(void *, s32, s32);
    /* a68 */ void (*mUnk_a68)(void *, s32, s32);
};

u32 func_020975ec(MsgWindow *a);
u32 func_02097604(MsgWindow *a);
u32 func_02097614(MsgWindow *a);
u32 func_02097620(MsgWindow *a);
void func_02097598(MsgWindow *a);
void func_0209762c(MsgWindow *a);
u32 func_020976e0(MsgWindow *a);
u32 func_020976f4(MsgWindow *a);
void func_02097708(MsgWindow *a, u8 b, u8 c, u8 d);
void func_02097718(MsgWindow *a);
s32 func_02097724(MsgWindow *a);
s32 func_02097738(MsgWindow *a);
void func_0209774c(MsgWindow *a);
void func_02097768(MsgWindow *a);
void func_02097778(MsgWindow *a);
void func_02097794(MsgWindow *a, s32 b);
void func_020977b0(MsgWindow *a);
void func_020977d0(MsgWindow *a);
void func_02097808(MsgWindow *a);
void func_0209782c(MsgWindow *a, u8 b, u8 c);
void func_02097838(MsgWindow *a);
void func_020978d4(MsgWindow *a);

class KeyWaitObj : public ObjBase {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    KeyWaitObj();
    virtual ~KeyWaitObj();

    /* 50 */ s32 mUnk_50;
};

void func_02097aa8(KeyWaitObj *a, s32 b);

inline Unk020f4fd0::Unk020f4fd0() {
    data_020f4fd0 = this;
    mUnk_00 = 0;
    func_02097440(&mUnk_00, 0);
}

inline Unk020f4fd0::~Unk020f4fd0() {
    Unk02096248B *p = mUnk_00;
    if (p != 0) {
        if (p != 0) {
            if (p->mUnk_04 != 0) {
                func_020b20b0(p->mUnk_04);
            }
            if (p->mUnk_00 != 0) {
                func_020b20b0(p->mUnk_00);
            }
            ::operator delete(p);
        }
    }
    data_020f4fd0 = 0;
}
