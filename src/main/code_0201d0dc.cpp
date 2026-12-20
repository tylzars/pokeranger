#include "main/code_0201d0dc.h"

#pragma thumb off

void func_0201d248(Unk020f18c4 *a, UnkStruct_0201d69c *b) {
    s32 c;
    s32 i;
    s32 j;
    s32 k;
    s32 l;

    if ((b->mUnk_04 != 0 ? b->mUnk_05 : 0) != 0) {
        return;
    }
    c = -1;
    for (i = 0; i < 32; i++) {
        if (a[i].mUnk_00 == b) {
            c = a[i].mUnk_04;
            break;
        }
    }
    for (j = 0; j < 32; j++) {
        if (a[j].mUnk_00 != 0 && b->mUnk_06 == a[j].mUnk_00->mUnk_06 && a[j].mUnk_00->mUnk_05 != 0) {
            a[j].mUnk_00->vfunc_3();
            a[j].mUnk_00->mUnk_05 = 0;
            break;
        }
    }
    for (k = 0; k < 32; k++) {
        if (a[k].mUnk_00 != 0 && b->mUnk_06 == a[k].mUnk_00->mUnk_06) {
            if (a[k].mUnk_04 < c) {
                a[k].mUnk_04++;
            }
        }
    }
    for (l = 0; l < 32; l++) {
        if (a[l].mUnk_00 == b) {
            a[l].mUnk_00->vfunc_2();
            a[l].mUnk_00->mUnk_05 = 1;
            a[l].mUnk_04 = 0;
            break;
        }
    }
}

void func_0201d0e4(Unk020f18c4 *a, UnkStruct_0201d69c *b) {
    s32 c;
    s32 i;
    s32 j;
    s32 k;
    u32 d;

    if (b->mUnk_04 == 0) {
        return;
    }
    if ((b->mUnk_04 != 0 ? b->mUnk_05 : 0) == 0) {
        return;
    }
    for (i = 0; i < 32; i++) {
        if (a[i].mUnk_00 == b) {
            a[i].mUnk_00->vfunc_3();
            a[i].mUnk_00->mUnk_05 = 0;
            break;
        }
    }
    c = -1;
    for (j = 0; j < 32; j++) {
        UnkStruct_0201d69c *p = a[j].mUnk_00;
        if (p != b && p != 0 && b->mUnk_06 == p->mUnk_06) {
            if (c == -1 || p->mUnk_08 > a[c].mUnk_00->mUnk_08 ||
                (p->mUnk_08 == a[c].mUnk_00->mUnk_08 && a[j].mUnk_04 < a[c].mUnk_04)) {
                c = j;
            }
        }
    }
    if (c == -1) {
        return;
    }
    d = a[c].mUnk_04;
    a[c].mUnk_00->vfunc_2();
    a[c].mUnk_00->mUnk_05 = 1;
    a[c].mUnk_04 = 0;
    for (k = 0; k < 32; k++) {
        if (k != c && a[k].mUnk_00 != 0) {
            if (a[k].mUnk_04 < d) {
                a[k].mUnk_04++;
            }
        }
    }
}

void UnkStruct_0201d69c::vfunc_3() {}

void UnkStruct_0201d69c::vfunc_2() {}
