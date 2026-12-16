#include "main/code_0201d38c.h"

#pragma thumb off

void func_0201d458(Unk0201d38c *a, UnkStruct_0201d69c *b) {
    s32 c;
    s32 i;

    c = -1;
    for (i = 0; i < 32; i++) {
        if (a[i].mUnk_00 != 0 && b->mUnk_451e == a[i].mUnk_00->mUnk_451e) {
            if (a[i].mUnk_04 > c) {
                c = a[i].mUnk_04;
            }
        }
    }
    for (i = 0; i < 32; i++) {
        if (a[i].mUnk_00 == 0) {
            a[i].mUnk_00 = b;
            a[i].mUnk_04 = c + 1;
            b->mUnk_451c = 1;
            return;
        }
    }
}

void func_0201d38c(Unk0201d38c *a, UnkStruct_0201d69c *b) {
    s32 c;
    s32 i;

    if ((b->mUnk_451c != 0 ? b->mUnk_451d : 0) != 0) {
        func_0201d5a8(*b);
    }
    c = -1;
    for (i = 0; i < 32; i++) {
        if (a[i].mUnk_00 == b) {
            c = a[i].mUnk_04;
            a[i].mUnk_00 = 0;
            a[i].mUnk_04 = 0;
            b->mUnk_451c = 0;
            break;
        }
    }
    if (c == -1) {
        return;
    }
    for (i = 0; i < 32; i++) {
        if (a[i].mUnk_00 != 0 && b->mUnk_451e == a[i].mUnk_00->mUnk_451e) {
            if (a[i].mUnk_04 > c) {
                a[i].mUnk_04--;
            }
        }
    }
}
