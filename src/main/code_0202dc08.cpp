#include "main/code_0202dc08.h"
#include "main/code_0202d20c.h"
#include "main/code_0202cb30.h"

#pragma thumb off

void func_0202ddb8(Unk0202d20cC *a, Unk0202d20cC *b) {
    if (data_020f3994 == 0) {
        return;
    }
    if (data_020f3994 == a) {
        data_020f3994 = b;
    } else {
        a->mUnk_04->mUnk_08 = b;
        b->mUnk_04 = a->mUnk_04;
    }
    b->mUnk_08 = a;
    a->mUnk_04 = b;
    data_020f3990++;
}

void func_0202dd28(Unk0202d20cC *a) {
    Unk0202d20cC *p;
    if (a->mUnk_04 == 0) {
        p = a->mUnk_08;
        data_020f3994 = p;
        if (p != 0) {
            p->mUnk_04 = 0;
        }
    } else {
        a->mUnk_04->mUnk_08 = a->mUnk_08;
    }
    if (a->mUnk_08 == 0) {
        p = a->mUnk_04;
        data_020f3998 = p;
        if (p != 0) {
            p->mUnk_08 = 0;
        }
    } else {
        a->mUnk_08->mUnk_04 = a->mUnk_04;
    }
    a->mUnk_04 = a->mUnk_08 = 0;
    data_020f3990--;
}

void func_0202dcd4(Unk0202d20cC *a) {
    if (data_020f3994 == 0) {
        data_020f3994 = a;
        data_020f3998 = a;
    } else {
        a->mUnk_04 = data_020f3998;
        data_020f3998->mUnk_08 = a;
        data_020f3998 = a;
    }
    data_020f3990++;
}

void func_0202dc8c(Unk0202d20cC *a) {
    if (data_020f3994 != 0) {
        a->mUnk_08 = data_020f3994;
        data_020f3994->mUnk_04 = a;
        data_020f3994 = a;
    } else {
        data_020f3994 = a;
        data_020f3998 = a;
    }
    data_020f3990++;
}

void *func_0202dc7c(Unk0202d20cC *a) {
    u8 *p = (u8 *) a->mUnk_08;
    if (p != 0) {
        p -= 0x480;
    }
    return p;
}

void *func_0202dc6c(Unk0202d20cC *a) {
    u8 *p = (u8 *) a->mUnk_04;
    if (p != 0) {
        p -= 0x480;
    }
    return p;
}

s32 func_0202dc30(Unk0202d20cC *a) {
    if (a->mUnk_04 != 0 || a->mUnk_08 != 0 || data_020f3994 == a) {
        return 1;
    }
    return 0;
}

Unk0202d20cC *func_0202dc08(Unk0202d20cC *a) {
    *(const void **) a = data_020e6930;
    a->vfunc_8();
    return a;
}
