#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_020b0a74.h"
#include "main/code_02096674.h"

class UnkStruct_02096d18 : public UnkStruct_020b0a74 {
public:
    UnkStruct_02096d18();
    ~UnkStruct_02096d18();

    /* 074 */ u8 pad_074[0x4b0];
    /* 524 */ Unk020f4fd0 mUnk_524;
    /* 528 */ u8 mUnk_528;
    /* 529 */ u8 pad_529[0x3];
    /* 52c */ UnkStruct_020979b0 mUnk_52c;
    /* f98 */ s32 mUnk_f98;
    /* f9c */ u8 mUnk_f9c[0x120];
    /* 10bc */ Unk020b5214B **mUnk_10bc;
    /* 10c0 */ u8 pad_10c0[0x4];
    /* 10c4 */ s32 mUnk_10c4;
    /* 10c8 */ u8 mUnk_10c8[0x20];
    /* 10e8 */ u8 mUnk_10e8[0x20];
    /* 1108 */ Unk020b5214B **mUnk_1108;
    /* 110c */ u8 pad_110c[0x4];
    /* 1110 */ UnkStruct_020979b0 *mUnk_1110;
    /* 1114 */ s32 mUnk_1114;
    /* 1118 */ UnkStruct_02096674 mUnk_1118;
    /* 35e0 */ UnkStruct_020972e8 *mUnk_35e0;
};

void func_02096ba8(UnkStruct_02096c74 *a);
u8 func_02096c58(UnkStruct_02096c74 *a);
void func_02096c60(UnkStruct_02096c74 *a);
void func_02096d18(UnkStruct_02096d18 *a);
void func_02096d34(UnkStruct_02096d18 *a, s32 b, s32 c);
void func_02096d84(UnkStruct_02096d18 *a, UnkStruct_020979b0 *b);
void func_02096dbc(UnkStruct_02096d18 *a, UnkStruct_020979b0 *b);
void func_02096df4(UnkStruct_02096d18 *a, UnkStruct_020979b0 *b);
void func_02096e24(UnkStruct_02096d18 *a);
void func_02096e40(UnkStruct_02096d18 *a);
void func_02096ec8(UnkStruct_02096d18 *a);

extern u8 data_020ec05c[];
extern u8 data_020ec074[];
