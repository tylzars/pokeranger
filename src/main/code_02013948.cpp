#include "main/code_02013948.h"
#include "main/code_020585a8.h"
#include "main/code_02013eb4.h"
#include "main/code_0206549c.h"

#pragma thumb off

void func_02013948(UnkStruct_02007bc4 *a) {
    s32 b = a->mUnk_750;
    s32 c;
    a->mUnk_308 = 6;
    if (b == 1) {
        a->mUnk_630 = (a->mUnk_62c->mUnk_14 * 0x6488 / 0x168) / 0x3c;
        a->mUnk_634 = (a->mUnk_62c->mUnk_16 << 9) / 0x3c;
        a->mUnk_638 = (a->mUnk_62c->mUnk_18 << 9) / 0xe10;
        a->mUnk_63c = (a->mUnk_62c->mUnk_1a << 9) / 0xe10;
        a->mUnk_640 = (a->mUnk_62c->mUnk_1c << 9) / 0x3c;
        a->mUnk_644 = (a->mUnk_62c->mUnk_1e << 9) / 0xe10;
        a->mUnk_648 = (a->mUnk_62c->mUnk_20 << 9) / 0xe10;
        a->mUnk_64c = (a->mUnk_62c->mUnk_22 << 9) / 0x3c;
        a->mUnk_30c = 4;
        c = a->mUnk_62c->mUnk_24 << 9;
        a->mUnk_300 = c;
        a->mUnk_304 = func_02058668((s32) &a->mUnk_2fc, c);
        a->mUnk_3e8 = a->mUnk_62c->mUnk_26 << 9;
    } else if (b == 2) {
        a->mUnk_630 = (a->mUnk_62c->mUnk_28 * 0x6488 / 0x168) / 0x3c;
        a->mUnk_634 = (a->mUnk_62c->mUnk_2a << 9) / 0x3c;
        a->mUnk_638 = (a->mUnk_62c->mUnk_2c << 9) / 0xe10;
        a->mUnk_63c = (a->mUnk_62c->mUnk_2e << 9) / 0xe10;
        a->mUnk_640 = (a->mUnk_62c->mUnk_30 << 9) / 0x3c;
        a->mUnk_644 = (a->mUnk_62c->mUnk_32 << 9) / 0xe10;
        a->mUnk_648 = (a->mUnk_62c->mUnk_34 << 9) / 0xe10;
        a->mUnk_64c = (a->mUnk_62c->mUnk_36 << 9) / 0x3c;
        a->mUnk_30c = 4;
        c = a->mUnk_62c->mUnk_38 << 9;
        a->mUnk_300 = c;
        a->mUnk_304 = func_02058668((s32) &a->mUnk_2fc, c);
        a->mUnk_3e8 = a->mUnk_62c->mUnk_3a << 9;
    } else if (b == 3) {
        a->mUnk_630 = (a->mUnk_62c->mUnk_3c * 0x6488 / 0x168) / 0x3c;
        a->mUnk_634 = (a->mUnk_62c->mUnk_3e << 9) / 0x3c;
        a->mUnk_638 = (a->mUnk_62c->mUnk_40 << 9) / 0xe10;
        a->mUnk_63c = (a->mUnk_62c->mUnk_42 << 9) / 0xe10;
        a->mUnk_640 = (a->mUnk_62c->mUnk_44 << 9) / 0x3c;
        a->mUnk_644 = (a->mUnk_62c->mUnk_46 << 9) / 0xe10;
        a->mUnk_648 = (a->mUnk_62c->mUnk_48 << 9) / 0xe10;
        a->mUnk_64c = (a->mUnk_62c->mUnk_4a << 9) / 0x3c;
        a->mUnk_30c = -21;
        c = a->mUnk_62c->mUnk_4c << 9;
        a->mUnk_300 = c;
        a->mUnk_304 = func_02058668((s32) &a->mUnk_2fc, c);
        a->mUnk_3e8 = a->mUnk_62c->mUnk_4e << 9;
    } else if (b == 4) {
        a->mUnk_630 = 0xd6;
        a->mUnk_634 = (a->mUnk_62c->mUnk_52 << 9) / 0x3c;
        a->mUnk_638 = (a->mUnk_62c->mUnk_54 << 9) / 0xe10;
        a->mUnk_63c = (a->mUnk_62c->mUnk_56 << 9) / 0xe10;
        a->mUnk_640 = (a->mUnk_62c->mUnk_58 << 9) / 0x3c;
        a->mUnk_644 = (a->mUnk_62c->mUnk_5a << 9) / 0xe10;
        a->mUnk_648 = (a->mUnk_62c->mUnk_5c << 9) / 0xe10;
        a->mUnk_64c = (a->mUnk_62c->mUnk_5e << 9) / 0x3c;
        a->mUnk_30c = 4;
        c = a->mUnk_62c->mUnk_60 << 9;
        a->mUnk_300 = c;
        a->mUnk_304 = func_02058668((s32) &a->mUnk_2fc, c);
        a->mUnk_3e8 = a->mUnk_62c->mUnk_62 << 9;
    } else {
        a->mUnk_630 = (a->mUnk_62c->mUnk_00 * 0x6488 / 0x168) / 0x3c;
        a->mUnk_634 = (a->mUnk_62c->mUnk_02 << 9) / 0x3c;
        a->mUnk_638 = (a->mUnk_62c->mUnk_04 << 9) / 0xe10;
        a->mUnk_63c = (a->mUnk_62c->mUnk_06 << 9) / 0xe10;
        a->mUnk_640 = (a->mUnk_62c->mUnk_08 << 9) / 0x3c;
        a->mUnk_644 = (a->mUnk_62c->mUnk_0a << 9) / 0xe10;
        a->mUnk_648 = (a->mUnk_62c->mUnk_0c << 9) / 0xe10;
        a->mUnk_64c = (a->mUnk_62c->mUnk_0e << 9) / 0x3c;
        a->mUnk_30c = 4;
        func_02013eb4(a);
        func_02013edc(a);
    }
    a->mUnk_3dc = a->mUnk_630;
    if (a->mUnk_48c == 2 && a->vfunc_18c() != 0xff && a->mUnk_554 != 0) {
        a->mUnk_640 = (a->mUnk_554->mUnk_10 << 9) / 0x3c;
        a->mUnk_64c = a->mUnk_640 << 1;
    }
}
