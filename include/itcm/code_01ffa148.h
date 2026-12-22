#pragma once

#include "types.h"

struct CaptureLine;
struct Obj;
class UnkStruct_020346f0;

extern const s32 data_020dd7cc[16];
extern u8 data_020e6460[3][4];
extern u8 data_020e646c[3][4];

extern "C" {
void func_01ffb280(UnkStruct_020346f0 *a);
void func_01ffb1d4(UnkStruct_020346f0 *a);
void func_01ffaf24(Obj *a, s32 b);
void func_01ffabfc(Obj *a);
void func_01ffa804(Obj *a);
s32 func_01ffa668(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
s32 func_01ffa4f4(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 *i, s32 *j);
void func_01ffa148(CaptureLine *a, UnkStruct_020346f0 *b);
}
