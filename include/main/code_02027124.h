#pragma once

#include "types.h"

struct Billboard;
struct CaptureLine;
struct Unk02027124C;

extern u8 data_020e6338[];

struct Unk02027124B {
    /* 0x00 */ u8 pad_00[0x52];
    /* 0x52 */ u16 mUnk_52;
};

extern char *data_020e3ec4[];
extern u8 data_020dc684[];

void func_02027124(CaptureLine *a, Vec3 *b);
void func_02027274(CaptureLine *a, Vec3 *b);
void func_020273bc(CaptureLine *a, s32 b, s32 c, s32 d);
Vec3 func_02027570(CaptureLine *b);
s32 func_020275ec(CaptureLine *a, s32 *b);
s32 func_02027668(CaptureLine *a, s32 *b);
Billboard *func_02027774(Billboard *a);

class MapFgmHandle;

extern char data_020e6404[];
extern char data_020e6414[];

void func_02013910(MapFgmHandle *a);
