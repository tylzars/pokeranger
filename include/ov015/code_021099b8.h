#pragma once

#include "types.h"
#include "code_020d0d28.h"

struct Unk0210a574;

void func_ov015_021099b8(WirelessMessage *param_1);
void func_ov015_02109a04(WirelessMessage *param_1);
void func_ov015_02109a40();
void func_ov015_02109a98(WirelessMessage *param_1);
void func_ov015_02109b20(WirelessMessage *param_1);
void func_ov015_02109b78(WirelessMessage *param_1);
BOOL func_ov015_02109bf0(WirelessMessage *param_1);
void func_ov015_02109cdc();
BOOL func_ov015_02109cf4(WirelessMessage *param_1, Unk0210a574 *param_2);
void func_ov015_02109d98(WirelessMessage *param_1);
void func_ov015_02109eb0(WirelessMessage *param_1);
void func_ov015_02109edc(WirelessMessage *param_1);

struct Unk0210a51cC {
    u16 mUnk_00[12];
};

struct Unk0210a514B {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ u16 mUnk_04;
    /* 0x06 */ u16 mUnk_06;
    /* 0x08 */ u8 mUnk_08;
    /* 0x09 */ u8 mUnk_09;
    /* 0x0a */ u8 mUnk_0a;
    /* 0x0b */ u8 mUnk_0b;
};

struct Unk0210a51cD {
    u16 mUnk_00;
    u8 mUnk_02;
    u8 mUnk_03;
};

struct Unk0210a51cB {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ Unk0210a51cC mUnk_04;
    /* 0x1c */ Unk0210a51cC mUnk_1c;
    /* 0x34 */ Unk0210a51cD mUnk_34;
};

struct Unk0210a19c {
    u32 mUnk_00;
};

struct Unk0210a188 {
    s16 mUnk_00;
};

struct Unk0210a188B {
    u16 mUnk_00;
    u16 mUnk_02;
};
