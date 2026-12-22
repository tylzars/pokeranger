#include "main/code_020657c4.h"
#include "main/code_020621d8.h"
#include "main/code_020b132c.h"
#include "main/code_020b12fc.h"
#include "main/code_020b2bd4.h"
#include "main/code_02003260.h"
#include "main/code_02048acc.h"
#include "fixed_vector_math_4.h"
#include "main/code_0206fd84.h"
#include "main/code_020147d4.h"

#pragma thumb on

static const Unk020657c4B data_020de250[19] = {
    {0, 0}, {0, -1}, {0, 2}, {0, 1},  {0, 0}, {0, 1}, {0, 0}, {0, 1}, {0, -1},           {0, -2},
    {0, 1}, {0, 0},  {0, 0}, {0, -1}, {0, 2}, {0, 1}, {0, 0}, {0, 0}, {-0x8000, -0x8000}};
static const Unk020657c4B data_020de29c[34] = {{0, 0},  {-1, -1},
                                               {0, 3},  {0, 2},
                                               {0, 0},  {3, 0},
                                               {0, 0},  {1, 1},
                                               {0, -3}, {0, -2},
                                               {0, 1},  {-3, 0},
                                               {0, 0},  {-1, -1},
                                               {0, 3},  {0, 2},
                                               {-1, 0}, {3, 0},
                                               {0, 0},  {1, 1},
                                               {0, -3}, {0, 2},
                                               {-1, 0}, {3, 0},
                                               {0, 0},  {1, 1},
                                               {0, -3}, {0, -2},
                                               {0, -1}, {-3, 0},
                                               {0, 0},  {0, 0},
                                               {0, 0},  {-0x8000, -0x8000}};
static const Unk020657c4B data_020de324[37] = {
    {0, -2}, {0, -2},  {-4, 2},  {-3, 0},  {1, 0},  {2, 6},   {-6, 3},           {0, 2}, {-2, 0},  {-3, 1},
    {-1, 1}, {-6, -4}, {-1, -1}, {-2, -1}, {-4, 2}, {-3, -1}, {-1, 0},           {0, 6}, {-5, -1}, {1, 2},
    {2, 0},  {-2, 1},  {-1, 1},  {0, -6},  {0, 4},  {3, 1},   {-2, -2},          {2, 0}, {-2, 0},  {-4, 2},
    {0, -4}, {0, -1},  {-2, -2}, {0, 0},   {0, 0},  {0, 0},   {-0x8000, -0x8000}};
static const Unk020657c4B data_020de3b8[40] = {
    {0, 0},  {0, -4},  {-5, 4}, {4, -4},  {0, 0},  {3, 7},   {-1, 1},  {0, 4}, {-3, 2}, {-6, 6},
    {-2, 1}, {-7, -5}, {0, 2},  {-4, -2}, {-5, 4}, {6, -2},  {-1, 1},  {0, 7}, {-2, 0}, {1, 3},
    {5, 0},  {-7, -2}, {-2, 1}, {0, -5},  {-4, 2}, {-3, -1}, {-3, -1}, {1, 6}, {-1, 1}, {6, -4},
    {4, 0},  {3, -2},  {-4, 0}, {-2, -2}, {0, 1},  {2, -1},  {0, 0},   {0, 0}, {0, 0},  {-0x8000, -0x8000}};
static const Unk020657c4B *data_020e822c[10] = {
    0, data_020de250, data_020de29c, data_020de324, data_020de3b8,
    0, data_020de250, data_020de29c, data_020de324, data_020de3b8,
};

Unk020519ccE::Unk020519ccE() {
    mUnk_0034.z = 0;
    mUnk_0034.y = mUnk_0034.z;
    mUnk_0034.x = mUnk_0034.y;
    mUnk_0040.z = 0;
    mUnk_0040.y = mUnk_0040.z;
    mUnk_0040.x = mUnk_0040.y;
    func_02065ac4(this);
}

void func_02065ac4(Unk020519ccE *a) {
    a->mUnk_00 = 0;
    a->mUnk_04 = 0;
    a->mUnk_08 = 0;
    a->mUnk_0c = 0;
    a->mUnk_10.z = 0;
    a->mUnk_10.y = a->mUnk_10.z;
    a->mUnk_10.x = a->mUnk_10.y;
    a->mUnk_1c.x = a->mUnk_10.x;
    a->mUnk_1c.y = a->mUnk_10.y;
    a->mUnk_1c.z = a->mUnk_10.z;
    a->mUnk_28 = 0;
    a->mUnk_2e = 0;
    a->mUnk_30 = 0;
    a->mUnk_2c = 0;
    a->mUnk_0034.z = 0;
    a->mUnk_0034.y = a->mUnk_0034.z;
    a->mUnk_0034.x = a->mUnk_0034.y;
    a->mUnk_0040.z = 0;
    a->mUnk_0040.y = a->mUnk_0040.z;
    a->mUnk_0040.x = a->mUnk_0040.y;
    a->mUnk_004c = 0;
    a->mUnk_0050 = 0;
    a->mUnk_0054 = 0;
}

void func_020657c4(Unk020519ccE *a) {
    Vec3 v;
    Vec3 w;
    Vec3 x;
    Unk020657c4C *q;
    a->mUnk_1c.x = a->mUnk_10.x;
    a->mUnk_1c.y = a->mUnk_10.y;
    a->mUnk_1c.z = a->mUnk_10.z;
    if (a->mUnk_00 != 0) {
        if (a->mUnk_04 != 0) {
            a->mUnk_04 = a->mUnk_04 - 1;
            if (a->mUnk_04 == 0) {
                a->mUnk_00 = 0;
            }
        }
        {
            s32 r;
            if (a->mUnk_10.x > 0) {
                s32 h = a->mUnk_08 / 2;
                s32 f = func_020b2bd4(&data_020f44bc->mUnk_04, 0x1000);
                r = MUL_FIXED12_ROUNDED(-f, h);
            } else {
                s32 h = a->mUnk_08 / 2;
                s32 f = func_020b2bd4(&data_020f44bc->mUnk_04, 0x1000);
                r = MUL_FIXED12_ROUNDED(f, h);
            }
            a->mUnk_10.x = r;
        }
        {
            s32 t = a->mUnk_08;
            s32 f = func_020b2bd4(&data_020f44bc->mUnk_04, 0x1000);
            a->mUnk_10.y = MUL_FIXED12_ROUNDED(f, t) - a->mUnk_08 / 2;
        }
        {
            s32 t = a->mUnk_08;
            s32 f = func_020b2bd4(&data_020f44bc->mUnk_04, 0x1000);
            a->mUnk_10.z = MUL_FIXED12_ROUNDED(f, t) - a->mUnk_08 / 2;
        }
        a->mUnk_08 = a->mUnk_08 + a->mUnk_0c;
        if (a->mUnk_08 < 0) {
            a->mUnk_08 = 0;
        }
    } else {
        a->mUnk_10.z = 0;
        a->mUnk_10.y = a->mUnk_10.z;
        a->mUnk_10.x = a->mUnk_10.y;
        a->mUnk_08 = 0;
    }
    Vec3 *p = &a->mUnk_10;
    q = (Unk020657c4C *) data_020f44bc->mUnk_6f18;
    if (q != 0) {
        q->mUnk_7c = p->x;
        q->mUnk_80 = p->y;
        q->mUnk_84 = p->z;
    }
    if (a->mUnk_28 != 0) {
        const Unk020657c4B *t = data_020e822c[a->mUnk_28];
        u16 e = t[a->mUnk_2c].mUnk_00;
        if (e == 0x8000 && a->mUnk_01 != 0) {
            e = 0x9999;
        }
        switch (e) {
            case 0x8000:
                a->mUnk_28 = 0;
                a->mUnk_2e = 0;
                a->mUnk_30 = 0;
                a->mUnk_2c = 0;
                break;
            case 0x9999:
                a->mUnk_2c = 0;
            default:
                a->mUnk_2e = t[a->mUnk_2c].mUnk_00;
                a->mUnk_30 = t[a->mUnk_2c].mUnk_02;
                a->mUnk_2c = a->mUnk_2c + 1;
                break;
        }
        func_020b1468(&v, a->mUnk_2e << 9, 0, a->mUnk_30 << 9);
        func_020b1434(&v, &a->mUnk_0034);
        q = (Unk020657c4C *) data_020f44bc->mUnk_6f18;
        if (q != 0) {
            q->mUnk_7c = v.x;
            q->mUnk_80 = v.y;
            q->mUnk_84 = v.z;
        }
        if (data_020f4724 != 0) {
            func_0206323c(OFFSET_PTR(Unk02063384, data_020f4724, 0xb4), &v);
        }
    } else {
        func_020b1468(&w, 0, 0, 0);
        func_020b1434(&w, &a->mUnk_0034);
        q = (Unk020657c4C *) data_020f44bc->mUnk_6f18;
        if (q != 0) {
            q->mUnk_7c = w.x;
            q->mUnk_80 = w.y;
            q->mUnk_84 = w.z;
        }
        if (data_020f4724 != 0) {
            func_02063218(OFFSET_PTR(Unk02063384, data_020f4724, 0xb4));
        }
    }
    if (a->mUnk_0054 != 0) {
        s32 r;
        s32 m;
        s32 n;
        if (a->mUnk_0050 < 0x1ff) {
            a->mUnk_0050 = a->mUnk_0050 + 1;
        }
        r = (0x200 - a->mUnk_0050) * 8;
        func_020b13b4(&a->mUnk_0034, r);
        func_020b13b4(&a->mUnk_0040, r);
        m = VEC_Mag(&a->mUnk_0034);
        n = VEC_Mag(&a->mUnk_0040);
        if (m <= 0x1000 && n <= 0x1000) {
            a->mUnk_0040.z = 0;
            a->mUnk_0040.x = a->mUnk_0040.z;
            a->mUnk_0034.z = 0;
            a->mUnk_0034.x = a->mUnk_0034.z;
        } else {
            func_020b1434(&a->mUnk_0034, &a->mUnk_0040);
            func_020b1468(&x, -a->mUnk_0034.x, 0, -a->mUnk_0034.z);
            func_020b12fc(&x, 0x1000);
            func_020b1434(&a->mUnk_0040, &x);
        }
    }
}
