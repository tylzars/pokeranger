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

// non-matching: frame: the two Vec3 locals of each of the four ldm/stm blocks alternate at +28, +40, +52, ... where the
// other has the four field-wise copies at +28 to +64 and the four ldm/stm copies at +76 to +112; 40 words differ, sp
// offsets only
s32 func_0200e164(UnkStruct_02007bc4 *a, s32 b) {
    s32 r = 0;
    switch (b) {
        case 1:
            func_02010114(a);
            r = 1;
            break;
        case 2:
            func_020100d8(a);
            r = 1;
            break;
        case 41:
        case 42: {
            Vec3 c = *a->vfunc_130();
            func_02011fb8(a);
            if (b == 41) {
                func_0200fc48(a);
            } else if (b == 42) {
                func_0200fc10(a);
            }
            a->mUnk_384 = c.x;
            a->mUnk_388 = c.y;
            a->mUnk_38c = c.z;
            c.y = 0;
            a->mUnk_724 = c.x;
            a->mUnk_728 = c.y;
            a->mUnk_72c = c.z;
            r = 1;
            break;
        }
        case 43:
        case 44:
        case 45: {
            Vec3 c = *a->vfunc_130();
            func_0201194c(a);
            func_020140ac(a, 0x3244);
            if (b == 43) {
                func_0200fbd8(a);
            } else if (b == 44) {
                func_0200fba8(a);
            } else if (b == 45) {
                func_0200fb60(a);
            }
            a->mUnk_384 = c.x;
            a->mUnk_388 = c.y;
            a->mUnk_38c = c.z;
            c.y = 0;
            a->mUnk_724 = c.x;
            a->mUnk_728 = c.y;
            a->mUnk_72c = c.z;
            r = 1;
            break;
        }
        case 46: {
            Vec3 f1 = func_0200e164_inline(a);
            Vec3 g1;
            g1.x = f1.x;
            g1.y = f1.y;
            g1.z = f1.z;
            func_020b13b4(&g1, -((a->mUnk_62c->mUnk_a8 << 12) / 100));
            g1.y = (a->mUnk_62c->mUnk_aa << 9) / 60;
            func_0200f9dc(a, &g1, (a->mUnk_62c->mUnk_ac << 9) / 3600);
            a->mUnk_610 = 0;
            r = 1;
            break;
        }
        case 49: {
            Vec3 f2 = func_0200e164_inline(a);
            Vec3 g2;
            g2.x = f2.x;
            g2.y = f2.y;
            g2.z = f2.z;
            func_020b13b4(&g2, -((a->mUnk_62c->mUnk_9c << 12) / 100));
            g2.y = (a->mUnk_62c->mUnk_9e << 9) / 60;
            func_0200f6fc(a, &g2);
            a->mUnk_610 = 0;
            r = 1;
            break;
        }
        case 48: {
            Vec3 f3 = func_0200e164_inline(a);
            Vec3 g3;
            g3.x = f3.x;
            g3.y = f3.y;
            g3.z = f3.z;
            func_020b13b4(&g3, -((a->mUnk_62c->mUnk_90 << 12) / 100));
            g3.y = (a->mUnk_62c->mUnk_92 << 9) / 60;
            func_0200f7e0(a, &g3);
            a->mUnk_610 = 0;
            r = 1;
            break;
        }
        case 50: {
            Vec3 f4 = func_0200e164_inline(a);
            Vec3 g4;
            g4.x = f4.x;
            g4.y = f4.y;
            g4.z = f4.z;
            func_020b13b4(&g4, -409);
            g4.y = 0x300;
            func_0200f628(a, &g4);
            a->mUnk_610 = 0;
            r = 1;
            break;
        }
        case 52:
            func_0200f1cc(a);
            r = 1;
            break;
        case 53:
            func_0200f184(a);
            r = 1;
            break;
        case 54:
            func_0200f13c(a);
            r = 1;
            break;
        case 55:
            func_0200f0a4(a);
            r = 1;
            break;
        case 56:
            func_0200f064(a);
            r = 1;
            break;
        case 57:
            func_0200f004(a);
            r = 1;
            break;
        case 58:
            func_0200efbc(a);
            r = 1;
            break;
        case 61:
            func_0200ee64(a, 0, 0);
            r = 1;
            break;
        case 60:
            func_0200eed4(a, a->vfunc_130(), 0, 0, 0);
            r = 1;
            break;
        case 59:
            func_0200ef74(a);
            r = 1;
            break;
        case 62:
            if (a->mUnk_5f0 != 13) {
                func_0200f0fc(a);
            }
            r = 1;
            break;
        case 9:
            func_0200f254(a);
            r = 1;
            break;
        case 10:
            func_0200f20c(a);
            r = 1;
            break;
        case 27:
            func_0200ea90(a);
            r = 1;
            break;
        case 28:
            func_0200ea34(a);
            r = 1;
            break;
        case 29:
            func_0200e9dc(a);
            r = 1;
            break;
    }
    return r;
}
