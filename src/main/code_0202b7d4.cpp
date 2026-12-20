#include "main/code_0202b7d4.h"
#include "main/code_0201cf54.h"
#include "main/code_0201cff4.h"

#pragma thumb off

void func_0202b7d4(Unk0202b7d4 *a) {
    u16 b = a->mUnk_14;
    if ((b & 0x800) == 0) {
        u16 c = a->mUnk_1c;
        u16 d;
        if (c != 0) {
            d = c;
        } else {
            d = a->mUnk_04->mUnk_08->mUnk_04;
        }
        if ((b & 0x80) == 0 && a->mUnk_0c != 0 && c != d) {
            func_0201cf54((Unk0201cf54 *) data_020f18c0, a->mUnk_0c);
            a->mUnk_0c = 0;
        }
        if (a->mUnk_0c == 0) {
            if ((a->mUnk_14 & 2) != 0 || a->mUnk_16 >= 4) {
                a->mUnk_0c = func_0201cf80((Unk0201cf54 *) data_020f18c0, d, 0);
            } else {
                a->mUnk_0c = func_0201cf80((Unk0201cf54 *) data_020f18c0, d, 1);
            }
        }
        a->mUnk_1c = d;
    }
}
