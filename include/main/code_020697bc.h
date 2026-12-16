#pragma once

#include "main/code_02068fa4.h"
#include "file_archive_access_7.h"
#include "main/code_02003260.h"
#include "main/code_020878ac.h"

typedef struct Unk020697bc_Y {
    /* 00 */ u8 mUnk_00[1];
} Unk020697bc_Y;

typedef struct Unk020697bc_X {
    /* 00 */ u8 mUnk_00[8];
    /* 08 */ Unk020697bc_Y mUnk_08;
} Unk020697bc_X;

extern u8 data_020e8440[];
extern u8 data_020e8454[];

void func_020cbe2c(FSFile *a);
void func_020b20b0(void *a);

Unk020697bc_Y *func_020697bc(Unk020697bc_X *p, void *q);
Unk020f46b4A *func_020697e4(Unk020f46b4 *p, s32 q);
Unk020f46b4B *func_020697ec(Unk020f46b4 *p, s32 q);
Unk020697bc_Y *func_020697f8(Unk020697bc_X *p, u8 *q);
Unk020f46b4 *func_02069804(Unk020f46b4 *p);
Unk020f46b4 *func_02069824(Unk020f46b4 *p);
