#pragma once

#include "types.h"
#include "main/code_02022808.h"
#include "main/code_02028004.h"
#include "main/code_02026570.h"
#include "main/code_020346f0.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b2bb8.h"
#include "main/code_02064494.h"
#include "main/code_020070c8.h"
#include "main/code_02026558.h"
#include "main/unk_types.h"
#include "code_020d3510.h"
#include "fixed_vector_math.h"
#include "main/code_02007048.h"
#include "main/code_0200568c.h"
#include "main/code_020b6480.h"
#include "main/code_020daa10.h"
#include "main/code_020b20b0.h"
#include "main/code_02027f94.h"

extern u8 data_020e6338[];
extern u8 data_020e62d4[];

struct Unk02027124B {
    /* 0x00 */ u8 pad_00[0x52];
    /* 0x52 */ u16 mUnk_52;
};

extern char *data_020e3ec4[];
extern char data_020e6414[];
extern char data_020e6404[];
extern u8 data_020dc684[];

void func_02066aa8(Unk02007048 *a, char *b);
Unk02007048B *func_02066a98(Unk02007048 *a, char *b);

void func_02027124(Unk02022808 *a, Vec3 *b);
void func_02027274(Unk02022808 *a, Vec3 *b);
void func_020273bc(Unk02022808 *a, s32 b, s32 c, s32 d);
Vec3 func_02027570(Unk02022808 *b);
s32 func_020275ec(Unk02022808 *a, s32 *b);
s32 func_02027668(Unk02022808 *a, s32 *b);
Unk02007048 *func_02027774(Unk02007048 *a);
Unk02027124C *func_020276ec(Unk02027124C *a);
Unk02022808 *func_020277a4(Unk02022808 *a);
