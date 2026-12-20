#include "main/code_02097f74.h"
#include "main/code_02098950.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020147d4.h"
#include "main/code_020982c0.h"

#pragma thumb on

UnkStruct_02097f74::UnkStruct_02097f74() {
    func_02098950(this);
    if (data_020f474c == 0) {
        data_020f474c = this;
    }
    mUnk_2c = (u16 *) func_020b20e8(0x800);
}

UnkStruct_02097f74::~UnkStruct_02097f74() {
    if (data_020f474c == this) {
        data_020f474c = 0;
    }
    func_020b20b0(mUnk_2c);
}

u16 *func_02098000(UnkStruct_02097f74 *a, u32 b, u8 c) {
    u32 t[4] = {
        0x01f700d5,
        0x01f700d6,
        0x01f700d7,
        0x01f700d8,
    };
    if (b == 0xd5) {
        b = t[c];
    }
    func_0209836c(a, b | 0x01f70000, a->mUnk_2c);
    return a->mUnk_2c;
}

u16 *func_02097fc4(UnkStruct_02097f74 *a, u32 b, u8 c) {
    u32 t[4] = {
        0x01f800d5,
        0x01f800d6,
        0x01f800d7,
        0x01f800d8,
    };
    if (b == 0xd5) {
        b = t[c];
    }
    func_0209836c(a, b | 0x01f80000, a->mUnk_2c);
    return a->mUnk_2c;
}

u16 *func_02097f74(UnkStruct_02097f74 *a, s32 b, u32 c) {
    if (data_020deac8[b].mUnk_00 == 0) {
        func_0209836c(a, c | (data_020deacc[b].mUnk_00 << data_020dead0[b].mUnk_00), a->mUnk_2c);
    } else {
        func_020982c0(a, c | (data_020deacc[b].mUnk_00 << data_020dead0[b].mUnk_00), a->mUnk_2c);
    }
    return a->mUnk_2c;
}

#pragma thumb off
