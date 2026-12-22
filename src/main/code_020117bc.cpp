#include "main/code_020117bc.h"
#include "main/code_0200db4c.h"

#pragma thumb off

s32 UnkStruct_02007bc4::func_020117bc() {
    vfunc_134(0x3244);
    func_02005530(this, 1);
    mUnk_660 = 0;
    return 1;
}

s32 UnkStruct_02007bc4::func_020117f4() {
    vfunc_134(0x3244);
    func_02005530(this, 0);
    return 1;
}

s32 UnkStruct_02007bc4::func_02011824(Vec3 *b) {
    s32 i;
    s32 c = mUnk_308 | 0x10000010;
    Vec3 v0;
    func_020b1468(&v0, 0, 0, 0x400);
    Vec3 *p = vfunc_130();
    Vec3 v1;
    v1.x = p->x;
    v1.y = p->y;
    v1.z = p->z;
    Vec3 v2;
    v2.x = v1.x;
    v2.y = v1.y;
    v2.z = v1.z;
    v2.z = v1.z + 0x1000;
    for (i = 0; i < 72; i++) {
        if (func_02058510(&mUnk_2fc, &v2, c) == 0) {
            break;
        }
        func_020b144c(&v1, &v2);
        v2.z += 0x1000;
    }
    if (i == 72) {
        return 0;
    }
    while (v1.z < v2.z) {
        if (func_02058510(&mUnk_2fc, &v1, c) == 0) {
            break;
        }
        v1.z += 0x80;
    }
    b->x = v1.x;
    b->y = v1.y;
    b->z = v1.z;
    return 1;
}

s32 UnkStruct_02007bc4::func_0201194c() {
    Vec3 v0;
    Vec3 v1;
    Vec3 v2;
    Vec3 v3;
    Vec3 *p = vfunc_130();
    Vec3 *b;
    v0.x = p->x;
    v0.y = p->y;
    v0.z = p->z;
    v1.x = v0.x;
    v1.y = v0.y;
    v1.z = v0.z;
    s32 i;
    for (i = 1; i < 8; i++) {
        v1.x -= 0x600;
        if (func_02058510(&mUnk_2fc, &v1, 64) == 0) {
            v1.x += 0x600;
            break;
        }
    }

    v2.x = v0.x;
    v2.y = v0.y;
    v2.z = v0.z;
    for (i = 1; i < 8; i++) {
        v2.x += 0x600;
        if (func_02058510(&mUnk_2fc, &v2, 64) == 0) {
            v2.x -= 0x600;
            break;
        }
    }

    v0.x = v1.x + v2.x >> 1;
    v3.x = v0.x;
    v3.y = v0.y;
    v3.z = v0.z;
    s32 f = 1;
    for (i = 1; i < 3; i++) {
        v3.z += 0x1000;
        if (func_02058510(&mUnk_2fc, &v3, 64) == 0) {
            f = 0;
            break;
        }
    }

    s32 g = v0.z & -0x1000;
    v0.z = g;
    Vec3 v4 = v0;
    if (f != 0) {
        Vec3 v5;
        Vec3 v6;
        Vec3 v7;
        v5.x = v0.x;
        v5.y = v0.y;
        v5.z = g;
        for (i = 0; i < 24; i++) {
            v5.z += 0x1000;
            v6.x = v5.x;
            v6.y = v5.y;
            v6.z = v5.z;
            v6.x += 0x1000;
            v7.x = v5.x;
            v7.y = v5.y;
            v7.z = v5.z;
            v7.x -= 0x1000;
            if (func_02058510(&mUnk_2fc, &v5, 64) == 0 || func_02058510(&mUnk_2fc, &v6, 64) == 0 ||
                func_02058510(&mUnk_2fc, &v7, 64) == 0) {
                v5.z -= 0x1000;
            }
        }

        v5.z -= 0x1000;
        if (v5.z < v4.z) {
            v5.z = v4.z;
        }
        Vec3 *r = func_020b144c(&v0, &v5);
        mUnk_724 = r->x;
        mUnk_728 = r->y;
        mUnk_72c = r->z;
    } else {
        b = (Vec3 *) (&v4);
        mUnk_724 = b->x;
        mUnk_728 = v4.y;
        mUnk_72c = v4.z;
    }
    v0.y = mUnk_72c - v4.z;
    mUnk_384 = v0.x;
    mUnk_388 = v0.y;
    mUnk_38c = v0.z;
    mUnk_708 = 0;
    mUnk_70c = (mUnk_62c->mUnk_7c << 9) / 3600;
    mUnk_710 = 0;
    func_02005530(this, 0);
    return 1;
}

s32 UnkStruct_02007bc4::func_02011c64() {
    if (mUnk_60a < (mUnk_714 >> 12)) {
        s32 f;
        s32 m;
        Vec3 v0;
        Vec3 v1;
        Vec3 v2;
        Vec3 v9;
        Vec3 v10;
        Vec3 v11;
        Vec3 v14;
        Vec3 v13;
        Vec3 v12;
        v0.x = mUnk_724;
        v0.y = mUnk_728;
        v0.z = mUnk_72c;
        v9.x = mUnk_718;
        v9.y = mUnk_71c;
        v9.z = mUnk_720;
        func_020b141c(&v0, &v9);
        if (func_020b126c(&v0) > 0) {
            func_020140ac(this, func_020c1b28(-v0.x, -v0.z));
        }
        *(Unk02040480A *) &v1 = *(Unk02040480A *) vfunc_130();
        v1.y = 0;
        v2.x = v2.y = v2.z = 0;
        v10.x = mUnk_724;
        v10.y = mUnk_728;
        v10.z = mUnk_72c;
        func_020b144c(&v2, &v10);
        v11 = v1;
        func_020b141c(&v2, &v11);
        m = func_020c1734(VEC_Mag(&v2), mUnk_714 - (mUnk_60a << 12));
        f = vfunc_138();
        s32 s;
        if (f >= 0) {
            s = data_020df688[(((f << 16) / 0x6488) & 0xffff) >> 4 << 1];
        } else {
            s = -data_020df688[(((-f << 16) / 0x6488) & 0xffff) >> 4 << 1];
        }
        v12.x = -s;
        v12.y = 0;
        if (f < 0) {
            f = -f;
        }
        v12.z = -data_020df688[((((f << 16) / 0x6488) & 0xffff) >> 4 << 1) + 1];
        *(Unk02040480A *) &v13 = *(Unk02040480A *) &v12;
        v14 = v13;
        func_020b144c(&mUnk_650, &v14);
        func_020b13b4(&mUnk_650, m);
        mUnk_708 = mUnk_708 - mUnk_70c;
        mUnk_710 = mUnk_710 + mUnk_708;
        mUnk_65c = mUnk_710 - vfunc_130()->y;
        return 0;
    }
    mUnk_65c = 0;
    func_0200dc84();
    mUnk_384 = mUnk_724;
    mUnk_388 = mUnk_728;
    mUnk_38c = mUnk_72c;
    return 1;
}

s32 UnkStruct_02007bc4::func_02011f04(Vec3 *b) {
    Vec3 *p = vfunc_130();
    mUnk_718 = p->x;
    mUnk_71c = p->y;
    mUnk_720 = p->z;
    mUnk_724 = b->x;
    mUnk_728 = b->y;
    mUnk_72c = b->z;
    mUnk_708 = 0;
    mUnk_708 = (mUnk_62c->mUnk_74 << 9) / 60;
    mUnk_70c = (mUnk_62c->mUnk_76 << 9) / 3600;
    mUnk_714 = func_020c1734(mUnk_708, mUnk_70c) << 1;
    mUnk_710 = 0;
    func_02005530(this, 0);
    return 1;
}

s32 UnkStruct_02007bc4::func_02011fb8() {
    Vec3 v0;
    func_020b1468(&v0, 0, 0, 0x800);
    Vec3 v1 = *vfunc_130();
    Vec3 v2;
    Vec3 v3;
    v2 = v1;
    v2.z += 0x1000;
    v3.x = v3.y = v3.z = 0;
    s32 i;
    for (i = 0; i < 72; i++) {
        func_020b144c(&v3, &v2);
        if (func_020587c8(&mUnk_2fc, &v3) != 0) {
            break;
        }
        func_020b1434(&v2, &v0);
    }
    if (i == 72) {
        return 0;
    }
    mUnk_724 = v3.x;
    mUnk_728 = v3.y;
    mUnk_72c = v3.z;
    v3.y = mUnk_72c - v1.z;
    mUnk_384 = v3.x;
    mUnk_388 = v3.y;
    mUnk_38c = v3.z;
    mUnk_708 = 0;
    mUnk_70c = (mUnk_62c->mUnk_7c << 9) / 3600;
    mUnk_710 = 0;
    func_02005530(this, 0);
    return 1;
}

s32 UnkStruct_02007bc4::func_020120f8(s32 b, s32 c, s32 d) {
    mUnk_704 = d;
    s32 e = (b << 12) / 2;
    s32 f = (c << 12) / 2;
    Vec3 v0;
    func_020b1468(&v0, e, 0, f);
    Vec3 *p = vfunc_130();
    mUnk_718 = p->x;
    mUnk_71c = p->y;
    mUnk_720 = p->z;
    Vec3 v1;
    Vec3 v2;
    v1.x = mUnk_718;
    v1.y = mUnk_71c;
    v1.z = mUnk_720;
    v1.x += (b * ((Unk020117bcA *) ((u8 *) mUnk_62c + 0x68))[mUnk_704].mUnk_07) << 12;
    v1.z += (c * ((Unk020117bcA *) ((u8 *) mUnk_62c + 0x68))[mUnk_704].mUnk_07) << 12;
    v2.x = v2.y = v2.z = 0;
    s32 i;
    for (i = 0; i < 24; i++) {
        func_020b144c(&v2, &v1);
        if (func_020587c8(&mUnk_2fc, &v2) != 0) {
            break;
        }
        v2.z += ((Unk020117bcA *) ((u8 *) mUnk_62c + 0x68))[mUnk_704].mUnk_06 << 12;
        if (func_020587c8(&mUnk_2fc, &v2) != 0) {
            break;
        }
        v2.z += ((Unk020117bcA *) ((u8 *) mUnk_62c + 0x68))[mUnk_704].mUnk_06 << 13;
        if (func_020587c8(&mUnk_2fc, &v2) != 0) {
            break;
        }
        func_020b1434(&v1, &v0);
    }
    if (i == 24) {
        return 0;
    }
    mUnk_724 = v2.x;
    mUnk_728 = v2.y;
    mUnk_72c = v2.z;
    mUnk_708 = (((Unk020117bcA *) ((u8 *) mUnk_62c + 0x68))[mUnk_704].mUnk_00 << 9) / 60;
    mUnk_70c = (((Unk020117bcA *) ((u8 *) mUnk_62c + 0x68))[mUnk_704].mUnk_02 << 9) / 3600;
    mUnk_714 = func_020c1734(mUnk_708, mUnk_70c) << 1;
    mUnk_710 = 0;
    func_02005530(this, 0);
    return 1;
}

s32 UnkStruct_02007bc4::func_02012310() {
    s32 r = func_0201233c();
    func_02005530(this, 0);
    return r;
}
