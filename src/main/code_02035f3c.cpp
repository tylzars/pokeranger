#include "main/code_02035f3c.h"
#include "main/code_0202d20c.h"
#include "main/code_0203a618.h"
#include "main/code_0203e94c.h"
#include "main/code_0203fd6c.h"
#include "main/code_02040000.h"
#include "main/code_02041584.h"
#include "main/code_02041724.h"
#include "main/code_02042000.h"
#include "main/code_02042acc.h"
#include "main/code_02042b4c.h"
#include "main/code_02040fe0.h"
#include "main/code_02041210.h"
#include "main/code_02043d44.h"
#include "main/code_02041000.h"
#include "main/code_02041324.h"
#include "main/code_02041624.h"
#include "main/code_02044844.h"
#include "main/code_02003260.h"
#include "main/code_02040018.h"
#include "main/code_020b132c.h"
#include "main/code_02041078.h"
#include "main/code_020446f0.h"
#include "main/code_0204487c.h"
#include "main/code_020414fc.h"
#include "main/code_0203e81c.h"
#include "main/code_02042e7c.h"
#include "main/code_020147d4.h"
#include "main/code_02001afc.h"
#include "main/code_02042d84.h"

#pragma thumb on

int func_02035f3c() {
    return 0;
}

void UnkStruct_020346f0::func_02035f40(Vec3 *b) {
    Vec3 v;
    s32 d = (data_020f18ac->mUnk_7478 * 1000) >> 12;
    s32 f;
    switch (mUnk_61a) {
        case 0:
            if (mUnk_623 == 0) {
                if (vfunc_76()->y > 0) {
                    func_0203a99c(b);
                    break;
                }
            }
            func_02041584();
            switch (mUnk_4a4) {
                case 9:
                    ((Unk0202d20cE *) &mUnk_4fc)->mUnk_00[0].func_v2(59);
                    func_020421ec();
                    func_02041724(6);
                    mUnk_61a = 20;
                    break;
                case 18:
                    ((Unk0202d20cE *) &mUnk_4fc)->mUnk_00[0].func_v2(59);
                    mUnk_680 = 1;
                    mUnk_61a = 30;
                    break;
                case 10:
                    ((Unk0202d20cE *) &mUnk_4fc)->mUnk_00[0].func_v2(59);
                    func_02041724(5);
                    mUnk_61a = 20;
                    break;
                default:
                    func_02040480(&v, this, 1);
                    mUnk_688 = v.x;
                    mUnk_68c = v.y;
                    mUnk_690 = v.z;
                    mUnk_653 = 1;
                    mUnk_6bc = func_020414fc();
                    func_020415bc();
                    if (func_02040dfc() != 0) {
                        ((Unk0202d20cE *) &mUnk_4fc)->mUnk_00[0].func_v2(59);
                        if (mUnk_65d == 0) {
                            func_02042184();
                        }
                        mUnk_626 = 1;
                        mUnk_65d = 1;
                        mUnk_61e = 64;
                    } else {
                        mUnk_2b6 = 2;
                    }
                    func_0203a5d0();
                    mUnk_61a = 10;
                    break;
            }
            break;
        case 10:
            f = func_0203a618(b, d);
            if (func_02040dfc() != 0) {
                mUnk_61e = mUnk_61e - 1;
                mUnk_41f = mUnk_61e >> 1;
                if (mUnk_61e <= 0) {
                    mUnk_61a = 100;
                }
            } else if (func_02040444(this) != 0) {
                mUnk_61a = 11;
            } else if (f != 0) {
                mUnk_61a = 0;
            }
            break;
        case 11:
            f = func_0203a618(b, d);
            if (func_02040444(this) != 0) {
                ((Unk0202d20cE *) &mUnk_4fc)->mUnk_00[0].func_v2(59);
                mUnk_62c = 4;
                mUnk_61a = 12;
            } else if (f != 0) {
                mUnk_61a = 0;
            }
            break;
        case 12:
            b->y = b->y + 0x800;
            func_0203a91c(b, d, mUnk_6bc);
            if (func_020403d0(this) != 0) {
                mUnk_61a = 100;
            }
            break;
        case 20:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                mUnk_61a = 100;
            }
            break;
        case 30:
            if (mUnk_41f <= 1) {
                mUnk_61a = 100;
            }
            break;
        case 100:
            mUnk_65d = 1;
            mUnk_8c = mUnk_8c | 1;
            mUnk_520.mUnk_33 = 1;
            mUnk_418 = mUnk_418 & ~0x10;
            mUnk_626 = 0;
            mUnk_4a8 = mUnk_4a8 & ~0x400;
            func_0203fd6c(115);
            break;
    }
}

void UnkStruct_020346f0::func_02036220(Vec3 *b) {
    func_0203a99c(b);
    switch (mUnk_61a) {
        case 0:
            if (mUnk_4a4 != 9) {
                if (mUnk_4a4 == 36) {
                    func_02041724(12);
                } else {
                    func_02041584();
                }
            }
            mUnk_640 = 2;
            func_0203e94c();
            {
                s32 c = vfunc_4();
                if (c != 140 && c != 141) {
                    func_02042acc();
                }
            }
            mUnk_2b7 = mUnk_2b7 & ~1;
            mUnk_61c = 30;
            mUnk_61a = 1;
            break;
        case 1: {
            u32 c = mUnk_3f4;
            if ((mUnk_61c & 3) == 0) {
                c = c + 1;
                if (c >= 4) {
                    c = 0;
                }
            }
            func_02041624(c);
            if (mUnk_61c == 0) {
                if (mUnk_62a == 0) {
                    mUnk_640 = 0;
                    func_0203fd6c(2);
                }
            }
            break;
        }
    }
}

void UnkStruct_020346f0::func_020362e8(Vec3 *b) {
    switch (mUnk_61a) {
        case 0:
            mUnk_66e = 1;
            func_02041584();
            func_02042e7c();
            func_02042744();
            if (func_02040ddc() != 0) {
                vfunc_28();
            } else {
                mUnk_6c8 = func_02042b4c();
                mUnk_6cc = mUnk_604;
                mUnk_61a = 1;
            }
            break;
        case 1:
            b->y = mUnk_6c8;
            mUnk_6c8 = mUnk_6c8 + mUnk_6cc;
            if (b->y + vfunc_76()->y < 0) {
                b->y = -vfunc_76()->y;
                vfunc_28();
            }
            break;
    }
}

void UnkStruct_020346f0::func_0203639c(Vec3 *b) {
    Vec3 v;
    s32 d = (data_020f18ac->mUnk_7478 * 1000) >> 12;
    switch (mUnk_61a) {
        case 0:
        case 1:
            mUnk_66e = 1;
            if (mUnk_623 == 0) {
                if (vfunc_76()->y > 0) {
                    func_0203a99c(b);
                    break;
                }
            }
            if (mUnk_61a != 0) {
                func_02042744();
            }
            switch (mUnk_4a4) {
                case 9:
                    func_02042e7c();
                    func_020421ec();
                    func_02041724(6);
                    mUnk_61a = 20;
                    break;
                case 10:
                    func_02042e7c();
                    func_02041724(5);
                    mUnk_61a = 20;
                    break;
                case 18:
                    func_02042e7c();
                    mUnk_680 = 1;
                    mUnk_61a = 30;
                    break;
                default:
                    func_02040480(&v, this, 1);
                    mUnk_688 = v.x;
                    mUnk_68c = v.y;
                    mUnk_690 = v.z;
                    if (vfunc_76()->x > mUnk_688) {
                        mUnk_688 = mUnk_688 - 0x20000;
                    } else {
                        mUnk_688 = mUnk_688 + 0x20000;
                    }
                    mUnk_653 = 1;
                    func_0203a5d0();
                    func_02041584();
                    mUnk_6bc = func_020414fc();
                    func_020415bc();
                    mUnk_2b6 = 2;
                    if (mUnk_61a == 0) {
                        mUnk_61a = 10;
                    } else {
                        mUnk_61c = 60;
                        mUnk_61a = 2;
                    }
                    break;
            }
            break;
        case 2:
            if (mUnk_61c == 0) {
                mUnk_61a = 10;
            }
            break;
        case 10:
            func_0203a618(b, d);
            if (func_02040444(this) != 0) {
                func_02042e7c();
                if (func_02040dfc() != 0) {
                    if (mUnk_65d == 0) {
                        func_02042184();
                    }
                    mUnk_61a = 40;
                } else {
                    mUnk_62c = 4;
                    mUnk_61a = 11;
                }
            }
            break;
        case 11:
            b->y = b->y + 0x800;
            func_0203a91c(b, d, mUnk_6bc);
            if (func_020403d0(this) != 0) {
                mUnk_61a = 100;
            }
            break;
        case 20:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                mUnk_61a = 100;
            }
            break;
        case 30:
            if (mUnk_41f <= 1) {
                mUnk_61a = 100;
            }
            break;
        case 40:
            mUnk_626 = 1;
            mUnk_65d = 1;
            mUnk_61e = 64;
            mUnk_61a = 41;
            break;
        case 41:
            mUnk_61e = mUnk_61e - 1;
            mUnk_41f = mUnk_61e >> 1;
            if (mUnk_61e <= 0) {
                mUnk_61a = 100;
            }
            break;
        case 100:
            mUnk_650 = 1;
            mUnk_418 = mUnk_418 & ~0x10;
            func_0203fd6c(115);
            if (mUnk_651 != 0) {
                func_0203e924();
            }
            break;
    }
}

void UnkStruct_020346f0::func_02036e08(Vec3 *b) {
    if (func_02007818(&mUnk_648) == 0 || mUnk_641 != 0) {
        func_0203fd6c(2);
        return;
    }
    switch (mUnk_61a) {
        case 0:
            if (vfunc_17() == 14) {
                mUnk_61a = 10;
            } else {
                func_02036a8c();
                mUnk_61a = 1;
            }
            break;
        case 1:
            func_02041584();
            func_02041624(func_02044854(func_020414fc()));
            mUnk_2b6 = 2;
            mUnk_61a = 2;
            break;
        case 2: {
            s32 c = func_020414fc();
            s32 d = func_02041324();
            if (func_020411d0() < d * 2) {
                mUnk_61a = 10;
            } else {
                func_0203a91c(b, d, c);
            }
            break;
        }
        case 10: {
            mUnk_642 = 1;
            Vec3 *c = func_020077c8(&mUnk_648);
            mUnk_688 = c->x;
            mUnk_68c = c->y;
            mUnk_690 = c->z;
            mUnk_6bc = func_020414fc();
            func_020415bc();
            mUnk_2b6 = 1;
            mUnk_61a = 11;
            break;
        }
        case 11:
            if (mUnk_643 != 0) {
                func_02040fe0(0);
                switch (vfunc_17()) {
                    case 7:
                        func_0203fd6c(111);
                        break;
                    case 14:
                        func_0203fd6c(14);
                        break;
                    default:
                        func_0203fd6c(8);
                        break;
                }
            }
            break;
    }
}

void UnkStruct_020346f0::func_02036f7c(Vec3 *b) {
    Vec3 v;
    s32 c = 0;
    if (mUnk_682 == 0 && func_02041210() < func_02043d84()) {
        c = 1;
    } else if (func_020043d8() != 0) {
        if (mUnk_2f8->mUnk_1a2a != 0) {
            c = 1;
        }
    }
    if (c != 0) {
        func_02040fe0(1);
        if (func_02040e78(vfunc_76()) == 0) {
            func_02042e3c(1);
        }
        mUnk_65d = 0;
        if (mUnk_6f4 == 0) {
            if ((mUnk_4a8 & 0x40) != 0) {
                mUnk_6c8 = 0;
                Vec3 *p = func_02044934();
                mUnk_688 = p->x;
                mUnk_68c = p->y;
                mUnk_690 = p->z;
                mUnk_6bc = func_020414fc();
                func_020415bc();
                ((Unk0202d20cE *) &mUnk_4fc)->mUnk_00[0].func_v2(46);
                func_0203fd6c(15);
            } else if ((mUnk_4a8 & 0x80) != 0) {
                mUnk_6c8 = 0;
                Vec3 *p = func_02044934();
                mUnk_688 = p->x;
                mUnk_68c = p->y;
                mUnk_690 = p->z;
                mUnk_6bc = func_020414fc();
                func_020415bc();
                func_020b1468(&v, 0, 0, 0);
                mUnk_6a4.x = v.x;
                mUnk_6a4.y = v.y;
                mUnk_6a4.z = v.z;
                mUnk_6a0 = 0;
                mUnk_2be = 2;
                ((Unk0202d20cE *) &mUnk_4fc)->mUnk_00[0].func_v2(46);
                func_0203fd6c(15);
            } else {
                s32 d = func_0204487c(func_02041540() + 0x3244);
                Vec3 w = *vfunc_76();
                w.x = w.x - (d >= 0 ? data_020df688[(((d << 16) / 0x6488 & 0xffff) >> 4) * 2]
                                    : -data_020df688[(((-d << 16) / 0x6488 & 0xffff) >> 4) * 2]);
                if (d < 0) {
                    d = -d;
                }
                w.z = w.z - data_020df688[(((d << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
                mUnk_688 = w.x;
                mUnk_68c = w.y;
                mUnk_690 = w.z;
                s32 e = mUnk_682;
                if (e < 240) {
                    mUnk_682 = 240;
                }
                func_0203fd6c(18);
            }
        } else {
            Vec3 x = *vfunc_76();
            mUnk_6bc = mUnk_5f4;
            s32 d = mUnk_6bc;
            x.x = x.x - (d >= 0 ? data_020df688[(((d << 16) / 0x6488 & 0xffff) >> 4) * 2]
                                : -data_020df688[(((-d << 16) / 0x6488 & 0xffff) >> 4) * 2]);
            if (d < 0) {
                d = -d;
            }
            x.z = x.z - data_020df688[(((d << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
            mUnk_688 = x.x;
            mUnk_68c = x.y;
            mUnk_690 = x.z;
            s32 e = mUnk_682;
            if (e < 240) {
                mUnk_682 = 240;
            }
            func_0203fd6c(18);
        }
        mUnk_4a8 = mUnk_4a8 & ~0x20;
        if (vfunc_76()->y == 0) {
            func_0204204c();
            func_020417f0();
        }
    }
}

enum Unk02036684A { Unk02036684A_0, Unk02036684A_1 };

int UnkStruct_020346f0::func_02036684(Vec3 *b, s32 c) {
    Vec3 v1[4];
    v1[0].z = 0;
    v1[0].y = 0;
    v1[0].x = 0;
    v1[1].z = 0;
    v1[1].y = 0;
    v1[1].x = 0;
    v1[2].z = 0;
    v1[2].y = 0;
    v1[2].x = 0;
    v1[3].z = 0;
    v1[3].y = 0;
    v1[3].x = 0;
    s32 e;
    s32 v2 = 0x7fffffff;
    s32 v3 = -1;
    s32 d1;
    s32 d2;
    s32 f = c & 1;
    Unk02036684A k;
    s32 v4;
    Unk02003260H *n1 = 0;
    s32 m;
    Unk02003260H *n2 = 0;
    s32 z0 = 0;
    Unk02003260H *n3 = 0;
    Unk02003260H *n4 = 0;
    Unk02003260H *n5 = 0;
    s32 m2;
    s32 z1 = 0;
    s32 j;
    s32 z2 = -1;
    s32 i;
    int v5[4];
    int v6[4];
    Vec3 s;
    Vec3 u;
    Vec3 t;
    Vec3 w;
    Vec3 t0;
    Vec3 t1;
    Vec3 t2;
    Vec3 t3;
    c = c & 2;
    for (i = 0; i < 4; i++) {
        if (f == 0) {
            t = (func_02007818(&mUnk_648) != 0 ? (Unk02003260H *) mUnk_648.mUnk_00 : n1)->vfunc_101(i & 3);
            k = (Unk02036684A) (i & 3);
            u = t;
            m = i * 12;
            func_020b144c(&v1[i], &u);
            w = func_02041078((i + 2) & 3);
            v4 = w.x + v1[i].x;
            switch (i) {
                case 0:
                case 1:
                    if (v4 > (s32) 0xfffff000) {
                        v1[i].x = v1[i].x - (v4 + 0x1000);
                    }
                    break;
                case 2:
                case 3:
                    if (v4 < 0x1000) {
                        v1[i].x = v1[i].x + (0x1000 - v4);
                    }
                    break;
            }
            func_020b1434(&v1[i], b);
            switch (k) {
                case 0:
                    v1[i].x = v1[i].x & 0xfffff000;
                    v1[i].z = (v1[i].z + 0x1000) & 0xfffff000;
                    break;
                case 1:
                    v1[i].x = v1[i].x & 0xfffff000;
                    v1[i].z = v1[i].z & 0xfffff000;
                    break;
                case 2:
                    v1[i].x = (v1[i].x + 0x1000) & 0xfffff000;
                    v1[i].z = v1[i].z & 0xfffff000;
                    break;
                case 3:
                    v1[i].x = (v1[i].x + 0x1000) & 0xfffff000;
                    v1[i].z = (v1[i].z + 0x1000) & 0xfffff000;
                    break;
            }
        } else {
            m = i * 12;
            func_020b144c(&v1[i], b);
            switch (i & 3) {
                case 0:
                    t0 = (func_02007818(&mUnk_648) != 0 ? (Unk02003260H *) mUnk_648.mUnk_00 : n2)->vfunc_101(z0);
                    v1[i].z = v1[i].z + t0.z;
                    v1[i].z = (v1[i].z + 0x1000) & 0xfffff000;
                    break;
                case 1:
                    t1 = (func_02007818(&mUnk_648) != 0 ? (Unk02003260H *) mUnk_648.mUnk_00 : n3)->vfunc_101(1);
                    v1[i].x = v1[i].x + t1.x;
                    v1[i].x = v1[i].x & 0xfffff000;
                    break;
                case 2:
                    t2 = (func_02007818(&mUnk_648) != 0 ? (Unk02003260H *) mUnk_648.mUnk_00 : n4)->vfunc_101(2);
                    v1[i].z = v1[i].z + t2.z;
                    v1[i].z = v1[i].z & 0xfffff000;
                    break;
                case 3:
                    t3 = (func_02007818(&mUnk_648) != 0 ? (Unk02003260H *) mUnk_648.mUnk_00 : n5)->vfunc_101(3);
                    v1[i].x = v1[i].x + t3.x;
                    v1[i].x = (v1[i].x + 0x1000) & 0xfffff000;
                    break;
            }
        }
        m2 = i * 12;
        v5[i] = func_020446f0(func_02044934()->x - v1[i].x, func_02044934()->z - v1[i].z);
        v6[i] = z1;
        if (c == 0) {
            d1 = v1[i].x - vfunc_76()->x;
            d2 = v1[i].z - vfunc_76()->z;
            e = func_0204487c(func_020c1b28(d1, d2));
            d1 = (-(e >= 0 ? data_020df688[(((e << 16) / 0x6488 & 0xffff) >> 4) * 2]
                           : -data_020df688[(((-e << 16) / 0x6488 & 0xffff) >> 4) * 2])) /
                 2;
            if (e < 0) {
                e = -e;
            }
            d2 = (-data_020df688[(((e << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1]) / 2;
            s.x = v1[i].x;
            s.y = v1[i].y;
            s.z = v1[i].z;
            for (j = 0; j < 4; j++) {
                if (func_02040e78(&s) != 0) {
                    v6[i] = z2;
                    break;
                }
                s.x = s.x + d1;
                s.z = s.z + d2;
            }
        }
        if (v6[i] == 0) {
            if (v5[i] < v2) {
                v2 = v5[i];
                v3 = i;
            }
        }
    }
    if (v3 >= 0) {
        func_020b144c(b, &v1[v3]);
        return 1;
    }
    return 0;
}

void UnkStruct_020346f0::func_02036a8c() {
    Vec3 v;
    Vec3 w;
    Vec3 t2;
    Vec3 t3;
    Vec3 t4;
    Vec3 t5;
    Vec3 t6;
    Vec3 t7;
    Vec3 t8;
    Vec3 t9;
    Vec3 t10;
    Vec3 u;
    v = *func_020077c8(&mUnk_648);
    Unk02003260H *p = func_02007818(&mUnk_648) != 0 ? (Unk02003260H *) mUnk_648.mUnk_00 : 0;
    switch (p->vfunc_32(vfunc_17())) {
        case 1:
            mUnk_688 = v.x;
            mUnk_68c = v.y;
            mUnk_690 = v.z;
            break;
        case 2: {
            t2 = (func_02007818(&mUnk_648) != 0 ? (Unk02003260H *) mUnk_648.mUnk_00 : 0)->vfunc_101(1);
            v.x = v.x + (t2.x - 0x3000);
            mUnk_688 = v.x;
            mUnk_68c = v.y;
            mUnk_690 = v.z;
            break;
        }
        case 3: {
            t3 = (func_02007818(&mUnk_648) != 0 ? (Unk02003260H *) mUnk_648.mUnk_00 : 0)->vfunc_101(2);
            v.x = v.x + (t3.x + 0x4000);
            mUnk_688 = v.x;
            mUnk_68c = v.y;
            mUnk_690 = v.z;
            break;
        }
        case 4: {
            t4 = (func_02007818(&mUnk_648) != 0 ? (Unk02003260H *) mUnk_648.mUnk_00 : 0)->vfunc_101(1);
            v.z = v.z + (t4.z - 0x3000);
            mUnk_688 = v.x;
            mUnk_68c = v.y;
            mUnk_690 = v.z;
            break;
        }
        case 5: {
            t5 = (func_02007818(&mUnk_648) != 0 ? (Unk02003260H *) mUnk_648.mUnk_00 : 0)->vfunc_101(0);
            v.z = v.z + (t5.z + 0x4000);
            mUnk_688 = v.x;
            mUnk_68c = v.y;
            mUnk_690 = v.z;
            break;
        }
        case 6: {
            t6 = (func_02007818(&mUnk_648) != 0 ? (Unk02003260H *) mUnk_648.mUnk_00 : 0)->vfunc_101(1);
            v.x = v.x + (t6.x - 0x3000);
            v.z = v.z + (t6.z - 0x3000);
            mUnk_688 = v.x;
            mUnk_68c = v.y;
            mUnk_690 = v.z;
            break;
        }
        case 7: {
            t7 = (func_02007818(&mUnk_648) != 0 ? (Unk02003260H *) mUnk_648.mUnk_00 : 0)->vfunc_101(2);
            v.x = v.x + (t7.x + 0x4000);
            v.z = v.z + (t7.z - 0x3000);
            mUnk_688 = v.x;
            mUnk_68c = v.y;
            mUnk_690 = v.z;
            break;
        }
        case 8: {
            t8 = (func_02007818(&mUnk_648) != 0 ? (Unk02003260H *) mUnk_648.mUnk_00 : 0)->vfunc_101(0);
            v.x = v.x + (t8.x - 0x3000);
            v.z = v.z + (t8.z + 0x4000);
            mUnk_688 = v.x;
            mUnk_68c = v.y;
            mUnk_690 = v.z;
            break;
        }
        case 9: {
            t9 = (func_02007818(&mUnk_648) != 0 ? (Unk02003260H *) mUnk_648.mUnk_00 : 0)->vfunc_101(3);
            v.x = v.x + (t9.x + 0x4000);
            v.z = v.z + (t9.z + 0x4000);
            mUnk_688 = v.x;
            mUnk_68c = v.y;
            mUnk_690 = v.z;
            break;
        }
        case 10: {
            w = v;
            t10 = (func_02007818(&mUnk_648) != 0 ? (Unk02003260H *) mUnk_648.mUnk_00 : 0)->vfunc_101(1);
            v.x = v.x + (t10.x - 0x3000);
            s32 c = func_0204119c(&v);
            u = (func_02007818(&mUnk_648) != 0 ? (Unk02003260H *) mUnk_648.mUnk_00 : 0)->vfunc_101(2);
            w.x = w.x + (u.x + 0x4000);
            if (c <= func_0204119c(&w)) {
                mUnk_688 = v.x;
                mUnk_68c = v.y;
                mUnk_690 = v.z;
            } else {
                mUnk_688 = w.x;
                mUnk_68c = w.y;
                mUnk_690 = w.z;
            }
            break;
        }
        default:
            func_02036684(&v, 2);
            mUnk_688 = v.x;
            mUnk_68c = v.y;
            mUnk_690 = v.z;
            break;
    }
}
