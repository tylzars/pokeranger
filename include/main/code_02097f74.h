#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_02097f4c.h"
#include "main/code_020982c0.h"

class UnkStruct_02097f74 : public Unk02097f4c {
public:
    UnkStruct_02097f74();
    ~UnkStruct_02097f74();

    /* 2c */ u16 *mUnk_2c;
};

struct Unk020deac8 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 pad_04[0x8];
};

extern Unk020deac8 data_020deac8[];
extern Unk020deac8 data_020deacc[];
extern Unk020deac8 data_020dead0[];

u16 *func_02097f74(UnkStruct_02097f74 *a, s32 b, u32 c);
u16 *func_02097fc4(UnkStruct_02097f74 *a, u32 b, u8 c);
u16 *func_02098000(UnkStruct_02097f74 *a, u32 b, u8 c);
