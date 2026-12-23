#include "main/code_02018fcc.h"
#include "main/code_0201c21c.h"
#include "main/code_0201a5c8.h"
#include "main/code_0201a564.h"
#include "main/code_02019218.h"
#include "main/code_02003260.h"
#include "main/code_0201a654.h"
#include "main/code_02003e88.h"

#pragma thumb on

u32 func_02019164(Unk020194b0 *a) {
    u32 r = 0;
    s32 i;
    if (a->mUnk_024[0x7a] != 1) {
        return 0;
    }
    if (a->mUnk_024[0x65] == 1) {
        if (func_0201a62c(data_020f18b0, 0x1100001a) == 0) {
            for (i = 1; i < 0xd6; i++) {
                s32 f = i == 0x5b ? 1 : i == 0xd5 ? 1 : i == 0x87 ? 1 : 0;
                if (f == 0) {
                    if (func_0201a5c8(data_020f18b0, 0x31000000, i) != 1) {
                        return 0;
                    }
                }
            }
            func_0201a564(data_020f18b0, 0x1100001a, 1);
        }
        if (func_0201a62c(data_020f18b0, 0x1100001a) == 1) {
            r = 1;
        } else {
            r = 0;
        }
    }
    return r;
}

void func_02019144(Unk020194b0 *a, s32 b) {
    if (b >= 0 && b < 80) {
        if (a->mUnk_73c[b] < 1) {
            a->mUnk_73c[b] = 1;
        }
    }
}

void func_02019124(Unk020194b0 *a, s32 b) {
    if (b >= 0 && b < 80) {
        if (a->mUnk_73c[b] < 2) {
            a->mUnk_73c[b] = 2;
        }
    }
}

s32 func_02019100(Unk020194b0 *a, s32 b) {
    if (b >= 0 && b < 80) {
        if (a->mUnk_73c[b] == 1) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

s32 func_020190dc(Unk020194b0 *a, s32 b) {
    if (b >= 0 && b < 80) {
        if (a->mUnk_73c[b] == 2) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

s32 func_020190bc(Unk020194b0 *a) {
    s32 i;
    for (i = 1; i < 37; i++) {
        if (a->mUnk_610[i] == 0) {
            return i;
        }
    }
    return 0;
}

s32 func_020190ac(Unk020194b0 *a) {
    return func_020190bc(a) - 1;
}

s32 func_02018fcc(Unk020194b0 *a) {
    s32 i;
    if (data_020f18b8 != 0 && func_0201c21c(data_020f18b8, 0x1000d1) == 0x1000) {
        return 0x1000;
    }
    for (i = 0; i < 0x41; i++) {
        s32 j = i + 0x1000;
        if ((j > 0x1000 ? (a->mUnk_7cc[j - 0x1000].mUnk_00 == 2 ? 1 : 0) : 0) != 0 ||
            (j > 0x1000 ? (a->mUnk_7cc[j - 0x1000].mUnk_00 == 4 ? 1 : 0) : 0) != 0) {
            s32 g;
            if (j == 0) {
                g = 0;
            } else if (j <= 20) {
                g = 1;
            } else if (j < 0x1000) {
                g = 0;
            } else {
                s32 k = j - 0x1000;
                if (k < 0) {
                    k = 0;
                }
                Unk0201a654A *t = data_020f18b4->mUnk_144 + k;
                u8 *u = &t->mUnk_20;
                g = *u != 0 ? 1 : 0;
            }
            if (g != 0) {
                return j;
            }
        }
    }
    return 0x1000;
}
