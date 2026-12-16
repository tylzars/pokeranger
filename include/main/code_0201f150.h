#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_0201f034.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_02020470.h"
#include "main/code_020c2000.h"
#include "main/code_02062280.h"
#include "main/code_020b6714.h"
#include "registers.h"

extern "C" char SDK_OVERLAY_OV000_ID[];
extern "C" char SDK_OVERLAY_OV001_ID[];
extern "C" char SDK_OVERLAY_OV002_ID[];
extern "C" char SDK_OVERLAY_OV005_ID[];
extern "C" char SDK_OVERLAY_OV006_ID[];
extern "C" char SDK_OVERLAY_OV007_ID[];
extern "C" char SDK_OVERLAY_OV008_ID[];
extern "C" char SDK_OVERLAY_OV009_ID[];
extern "C" char SDK_OVERLAY_OV010_ID[];
extern "C" char SDK_OVERLAY_OV011_ID[];
extern "C" char SDK_OVERLAY_OV012_ID[];
extern "C" char SDK_OVERLAY_OV013_ID[];
extern "C" char SDK_OVERLAY_OV014_ID[];

struct Unk0201f158 {
    /* 00 */ u8 pad_00[0x6c];
    /* 6c */ void *mUnk_6c;
};

extern u8 data_020e606c[];
extern u8 data_020e6028[];
extern u8 data_020e5ff8[];
extern u8 data_020e5fb4[];
extern u8 data_020e5f84[];
extern u8 data_020e5f34[];
extern u8 data_020e5f00[];
extern u8 data_020e5eb0[];
extern u8 data_020e5e7c[];
extern u8 data_020e5e34[];
extern u8 data_020e5e04[];
extern u8 data_020e5dbc[];
extern u8 data_020e5d88[];
extern u8 data_020e5d3c[];
extern u8 data_020e5d08[];
extern u8 data_020e5cc0[];
extern u8 data_020e5c90[];
extern u8 data_020e5c44[];
extern u8 data_020e5c10[];
extern u8 data_020e5bbc[];
extern u8 data_020e5b84[];
extern u8 data_020e5b34[];
extern u8 data_020e5afc[];
extern u8 data_020e5ab8[];
extern u8 data_020e5a88[];
extern u8 data_020e5a38[];
extern u8 data_020e5a04[];
extern u8 data_020e562c[];
extern u8 data_020e5454[];

void func_0201f150(Unk0201f158 *a, void *b);
void func_0201f158(Unk0201f158 *a, void *b);
void func_0201f15c(Unk0201f158 *a);
UnkStruct_0201f360 *func_0201f3a4(UnkStruct_0201f360 *a);
UnkStruct_0201f3d0 *func_0201f4d4(UnkStruct_0201f3d0 *a);
s32 func_0201f4e8();
s32 func_0201f500();
s32 func_0201f648();
s32 func_0201f650();
s32 func_0201f658();
s32 func_0201f660();
s32 func_0201f668();
s32 func_0201f670();
s32 func_0201f678();
s32 func_0201f680();
s32 func_0201f688();
s32 func_0201f690();
s32 func_0201f698();
s32 func_0201f6a0();
s32 func_0201f6a8();
