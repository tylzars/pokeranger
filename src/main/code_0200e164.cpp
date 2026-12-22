#include "main/code_0200e164.h"
#include "main/code_0200f410.h"
#include "main/code_0200d250.h"
#include "main/code_02011000.h"
#include "main/code_02010000.h"

#pragma thumb off

static inline Vec3 func_0200e164_inline(UnkStruct_02007bc4 *a) {
    s32 c = a->vfunc_138();
    s32 d;
    if (c >= 0) {
        d = data_020df688[(((c << 16) / 0x6488 & 0xffff) >> 4) * 2];
    } else {
        d = -data_020df688[(((-c << 16) / 0x6488 & 0xffff) >> 4) * 2];
    }
    Vec3 e;
    e.x = -d;
    e.y = 0;
    if (c < 0) {
        c = -c;
    }
    e.z = -data_020df688[(((c << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
    return e;
}

s32 UnkStruct_02007bc4::func_0200e164(s32 b) {
    s32 r = 0;
    switch (b) {
        case 1:
            func_02010114();
            r = 1;
            break;
        case 2:
            func_020100d8();
            r = 1;
            break;
        case 41:
        case 42: {
            Vec3 c = *vfunc_130();
            func_02011fb8();
            if (b == 41) {
                func_0200fc48();
            } else if (b == 42) {
                func_0200fc10();
            }
            mUnk_384 = c.x;
            mUnk_388 = c.y;
            mUnk_38c = c.z;
            c.y = 0;
            mUnk_724 = c.x;
            mUnk_728 = c.y;
            mUnk_72c = c.z;
            r = 1;
            break;
        }
        case 43:
        case 44:
        case 45: {
            Vec3 c = *vfunc_130();
            func_0201194c();
            func_020140ac(this, 0x3244);
            if (b == 43) {
                func_0200fbd8();
            } else if (b == 44) {
                func_0200fba8();
            } else if (b == 45) {
                func_0200fb60();
            }
            mUnk_384 = c.x;
            mUnk_388 = c.y;
            mUnk_38c = c.z;
            c.y = 0;
            mUnk_724 = c.x;
            mUnk_728 = c.y;
            mUnk_72c = c.z;
            r = 1;
            break;
        }
        case 46: {
            Vec3 g1;
            g1 = func_0200e164_inline(this);
            func_020b13b4(&g1, -((mUnk_62c->mUnk_a8 << 12) / 100));
            g1.y = (mUnk_62c->mUnk_aa << 9) / 60;
            func_0200f9dc(&g1, (mUnk_62c->mUnk_ac << 9) / 3600);
            mUnk_610 = 0;
            r = 1;
            break;
        }
        case 49: {
            Vec3 g2;
            g2 = func_0200e164_inline(this);
            func_020b13b4(&g2, -((mUnk_62c->mUnk_9c << 12) / 100));
            g2.y = (mUnk_62c->mUnk_9e << 9) / 60;
            func_0200f6fc(&g2);
            mUnk_610 = 0;
            r = 1;
            break;
        }
        case 48: {
            Vec3 g3;
            g3 = func_0200e164_inline(this);
            func_020b13b4(&g3, -((mUnk_62c->mUnk_90 << 12) / 100));
            g3.y = (mUnk_62c->mUnk_92 << 9) / 60;
            func_0200f7e0(&g3);
            mUnk_610 = 0;
            r = 1;
            break;
        }
        case 50: {
            Vec3 g4;
            g4 = func_0200e164_inline(this);
            func_020b13b4(&g4, -409);
            g4.y = 0x300;
            func_0200f628(&g4);
            mUnk_610 = 0;
            r = 1;
            break;
        }
        case 52:
            func_0200f1cc();
            r = 1;
            break;
        case 53:
            func_0200f184();
            r = 1;
            break;
        case 54:
            func_0200f13c();
            r = 1;
            break;
        case 55:
            func_0200f0a4();
            r = 1;
            break;
        case 56:
            func_0200f064();
            r = 1;
            break;
        case 57:
            func_0200f004();
            r = 1;
            break;
        case 58:
            func_0200efbc();
            r = 1;
            break;
        case 61:
            func_0200ee64(this, 0, 0);
            r = 1;
            break;
        case 60:
            func_0200eed4(this, vfunc_130(), 0, 0, 0);
            r = 1;
            break;
        case 59:
            func_0200ef74();
            r = 1;
            break;
        case 62:
            if (mUnk_5f0 != 13) {
                func_0200f0fc();
            }
            r = 1;
            break;
        case 9:
            func_0200f254();
            r = 1;
            break;
        case 10:
            func_0200f20c();
            r = 1;
            break;
        case 27:
            func_0200ea90();
            r = 1;
            break;
        case 28:
            func_0200ea34();
            r = 1;
            break;
        case 29:
            func_0200e9dc();
            r = 1;
            break;
    }
    return r;
}
