#include "code_020d3544.h"
#include "main/code_020d3740.h"
#include "wide_char_search.h"
#include "sound_archive_load.h"
#include "code_020c615c.h"
#include "code_020c6258.h"
#include "code_020d2b04.h"
#include "code_020c6d70.h"
#include "code_020d2df0.h"
#include "code_020d2b04.h"
#include "code_020d339c.h"

#pragma thumb off

s32 func_020d370c(void *a, u8 *b, s32 c) {
    s32 r = (s32) a;
    if (c != (u32) func_020d30c0(b, 1, c, a)) {
        r = 0;
    }
    return r;
}

s32 func_020d36c0(void *a, u8 *b, s32 c) {
    Unk020d3544 *s = a;
    u32 p = s->mUnk_08;
    u32 n = c;
    if (p + n > s->mUnk_04) {
        n = s->mUnk_04 - p;
    }
    func_020d3440(s->mUnk_00 + p, b, n);
    s->mUnk_08 = s->mUnk_08 + n;
    return 1;
}

int func_020d35ac(u8 *a, ...) {
    int r;
    if (fwide(&data_020f123c, -1) >= 0) {
        return -1;
    }
    if (func_020c6d70(&data_020f9f98[3].mUnk_00) == 0) {
        data_020f9f50.mUnk_0c = data_020f699c.mUnk_04B->mId;
        data_020f9f74.mUnk_0c = 1;
    } else if (data_020f9f50.mUnk_0c == data_020f699c.mUnk_04B->mId) {
        data_020f9f74.mUnk_0c = data_020f9f74.mUnk_0c + 1;
    } else {
        func_020c6ea4(&data_020f9f98[3].mUnk_00);
        data_020f9f50.mUnk_0c = data_020f699c.mUnk_04B->mId;
        data_020f9f74.mUnk_0c = 1;
    }
    r = func_020d3740(func_020d370c, &data_020f123c, a, (u8 *) (((int) &a & ~3) + 4));
    data_020f9f74.mUnk_0c = data_020f9f74.mUnk_0c - 1;
    if (data_020f9f74.mUnk_0c == 0) {
        func_020c6e34(&data_020f9f98[3].mUnk_00);
    }
    return r;
}

int func_020d3544(char *a, u32 b, const char *c, u8 *d) {
    Unk020d3544 s;
    int r;
    s.mUnk_00 = a;
    s.mUnk_04 = b;
    s.mUnk_08 = 0;
    r = func_020d3740(func_020d36c0, &s, (u8 *) c, d);
    if (a != 0) {
        if ((u32) r < b) {
            a[r] = 0;
        } else if (b != 0) {
            (a + b)[-1] = 0;
        }
    }
    return r;
}
