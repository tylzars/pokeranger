#pragma once

#include "types.h"
#include "main/code_02003260.h"
#include "main/code_02040018.h"
#include "main/code_0201c184.h"
#include "main/code_0205b6a0.h"
#include "main/code_0205a898.h"
#include "main/code_020147d4.h"
#include "main/code_02001afc.h"

struct Unk02059db8H {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s16 mUnk_10;
    /* 12 */ u8 pad_12[0x2];
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ Unk0201c184 mUnk_20;
    /* 2c */ Unk0201c184 mUnk_2c;
    /* 38 */ Unk0201c184 mUnk_38;
    /* 44 */ Unk0201c184 mUnk_44;
};

struct Unk02059db8K {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 mUnk_02;
    /* 03 */ u8 mUnk_03;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u8 pad_06[0x2];
    /* 08 */ u32 mUnk_08;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
};

struct Unk02059db8I {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u8 mUnk_06;
    /* 07 */ u8 mUnk_07;
    /* 08 */ Unk02059db8K mUnk_08[36];
};

struct Unk02059db8B {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ s16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ u8 pad_1c[0x8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ Unk0201c184 mUnk_2c;
    /* 38 */ Unk0201c184 mUnk_38;
    /* 44 */ Unk0201c184 mUnk_44;
    /* 50 */ Unk0201c184 mUnk_50;
};

struct Unk02059db8 {
    /* 00 */ Unk02059db8H *mUnk_00;
    /* 04 */ Unk02059db8B *mUnk_04;
    /* 08 */ u8 pad_08[0x4];
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ s16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ u16 mUnk_14;
    /* 16 */ u16 mUnk_16;
    /* 18 */ u16 mUnk_18;
    /* 1a */ u8 pad_1a[0x2];
    /* 1c */ Unk02003260G mUnk_1c;
};

struct Unk02059db8F {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 pad_09[0x3];
};

struct Unk02059db8D {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
    /* 0a */ u8 mUnk_0a;
    /* 0b */ u8 mUnk_0b;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ Unk02059db8F *mUnk_10;
};

struct Unk02059db8G {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
};

struct Unk02059db8J {
    /* 00 */ Unk02059db8D *mUnk_00;
    /* 04 */ u32 mUnk_04;
};

struct Unk02059db8E {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u8 mUnk_06[0x2];
    /* 08 */ Unk02059db8I mUnk_08;
    /* 250 */ Unk02059db8D *mUnk_250;
    /* 254 */ Unk02059db8 *mUnk_254;
    /* 258 */ u32 mUnk_258;
    /* 25c */ u32 mUnk_25c;
    /* 260 */ u32 mUnk_260;
    /* 264 */ Unk02059db8 *mUnk_264;
    /* 268 */ u16 mUnk_268;
    /* 26a */ u8 mUnk_26a[0x2];
    /* 26c */ Unk02059db8H *mUnk_26c;
    /* 270 */ s32 mUnk_270;
    /* 274 */ Unk02059db8B *mUnk_274;
    /* 278 */ s32 mUnk_278;
};

void func_02059db8(Unk02059db8 *a, Unk02059db8E *b, Unk02040018E *c, s32 d, u8 e);

static inline void func_02059db8_inline4(Vec3 *w, const Vec3 *u) {
    Vec3 t;
    t.x = u->x;
    t.y = u->y;
    t.z = u->z;
    func_020b141c(w, &t);
}

static inline s32 func_02059db8_inline(const Vec3 *u) {
    s32 i;
    s32 n = data_020f18ac->mUnk_56e2;
    for (i = 0; i < n; i++) {
        Vec3 w;
        w = func_0205b12c(i);
        func_02059db8_inline4(&w, u);
        s32 q = w.x;
        if (q < 0) {
            q = -q;
        }
        if (q < 0x40000) {
            q = w.z;
            if (q < 0) {
                q = -q;
            }
            if (q < 0x40000) {
                return 1;
            }
        }
    }
    return 0;
}

static inline s32 func_02059db8_inline5(const Vec3 *u) {
    return func_02059db8_inline(u);
}

static inline s32 func_02059db8_inline7(const Vec3 *u) {
    return func_02059db8_inline5(u);
}

static inline Unk02059db8G func_02059db8_inline_c(Unk02040018E *c, s32 x, s32 y, s32 z) {
    Unk02059db8G t;
    s32 b = (z - c->mUnk_1a10.z - c->mUnk_19ec.z) >> 9;
    b -= (y - c->mUnk_1a10.y - c->mUnk_19ec.y) >> 9;
    t.mUnk_00 = ((x - c->mUnk_1a10.x - c->mUnk_19ec.x) >> 9) + 128;
    t.mUnk_04 = b + 96;
    return t;
}

static inline s32 func_02059db8_inline_d(const Unk02059db8G &u) {
    if (u.mUnk_00 < -64 || u.mUnk_00 > 320 || u.mUnk_04 < -64 || u.mUnk_04 > 256) {
        return 0;
    }
    return 1;
}

static inline s32 func_02059db8_inline_b(Unk02040018E *c, s32 x, s32 y, s32 z) {
    if (c != 0) {
        return func_02059db8_inline_d(func_02059db8_inline_c(c, x, y, z));
    }
    return 0;
}

static inline s32 func_02059db8_inline6(Unk02040018E *c, const Vec3 *u) {
    if (c != 0) {
        return func_02059db8_inline_d(func_02059db8_inline_c(c, u->x, u->y, u->z));
    }
    return 0;
}
