#include "ov015/code_0210a1c0.h"
#include "ov015/code_0210a338.h"
#include "ov015/code_0210a350.h"
#include "ov015/code_0210a354.h"
#include "main/code_020b3b5c.h"
#include "callees_020ca000.h"
#include "ov015/code_02108400.h"

u32 func_ov015_0210a2f0(u32 a, u32 b, u32 *c) {
    u32 i = 0;
    u32 n = b >> 2;
    u32 *p = c;
    for (; i < n; i++) {
        u16 x;
        u16 y;
        a = a * 0x5d588b65 + 0x269ec3;
        x = a >> 16;
        a = a * 0x5d588b65 + 0x269ec3;
        y = a >> 16;
        *p ^= (x << 16) | y;
        p++;
    }
    return a;
}

void func_ov015_0210a210(Unk0210a210 *param_1, void *param_2, u32 param_3, u32 param_4, u32 param_5) {
    Unk0210a210B *a = func_ov015_0210a484();
    param_1->mUnk_00.mUnk_00_0 = a[0].mUnk_00_0;
    param_1->mUnk_00.mUnk_00_8 = a[0].mUnk_00_8;
    param_1->mUnk_00.mUnk_00_12 = a[0].mUnk_00_12;
    param_1->mUnk_00.mUnk_00_16 = func_ov015_0210a338();
    param_1->mUnk_04.mUnk_00_0 = a[1].mUnk_00_0;
    param_1->mUnk_04.mUnk_00_8 = a[1].mUnk_00_8;
    param_1->mUnk_04.mUnk_00_12 = a[1].mUnk_00_12;
    param_1->mUnk_04.mUnk_00_16 = 0;
    param_1->mUnk_08 = param_5;
    param_1->mUnk_09 = param_4;
    param_1->mUnk_0a = GetCRC16(0, param_2, param_3);
    param_1->mUnk_0c_0 = func_ov015_0210a350();
    param_1->mUnk_0c_8 = param_3;
    if (param_3 != 0) {
        MI_CpuCopy8(param_2, (u8 *) param_1 + param_1->mUnk_0c_0, param_3);
    }
    func_ov015_0210a648(param_1);
    if (a[0].mUnk_00_12 == 1) {
        func_ov015_0210a2f0(param_1->mUnk_00.mUnk_00_16, param_3 + param_1->mUnk_0c_0 - 4, (u32 *) &param_1->mUnk_04);
    }
}

struct Unk0210a1e0 {
    u32 mUnk_00_0 : 12;
    u32 mUnk_00_12 : 4;
    u32 mUnk_00_16 : 16;
    u32 mUnk_04[2];
    u32 mUnk_0c_0 : 8;
    u32 mUnk_0c_8 : 24;
    u32 mUnk_10[1];
};

void func_ov015_0210a1e0(Unk0210a1e0 *param_1) {
    func_ov015_0210a484();
    if (param_1->mUnk_00_12 == 1) {
        u32 a = func_ov015_0210a2f0(param_1->mUnk_00_16, 12, param_1->mUnk_04);
        func_ov015_0210a2f0(a, param_1->mUnk_0c_0 + param_1->mUnk_0c_8 - 16, param_1->mUnk_10);
    }
}

s32 func_ov015_0210a1c0(u8 *p) {
    if (*(u16 *) (p + 10) == GetCRC16(0, p + p[12], *(u32 *) (p + 12) >> 8)) {
        return 1;
    }
    return 0;
}
