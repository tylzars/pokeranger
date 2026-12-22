#include "main/code_0202e1d0.h"
#include "main/code_0202c42c.h"
#include "main/code_0202d20c.h"
#include "main/code_02040018.h"
#include "main/code_02040d7c.h"
#include "main/code_02040fe0.h"
#include "main/code_02041028.h"
#include "main/code_02041078.h"
#include "main/code_02041324.h"
#include "main/code_02041584.h"
#include "main/code_020414fc.h"
#include "main/code_020415d8.h"
#include "main/code_02041724.h"
#include "main/code_020426a4.h"
#include "main/code_02042acc.h"
#include "main/code_02042b4c.h"
#include "main/code_02042d84.h"
#include "main/code_0203041c.h"
#include "main/code_0203fcf4.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203ff9c.h"
#include "main/code_0203ffe0.h"
#include "main/code_0203a618.h"
#include "main/code_020375f0.h"
#include "main/code_020378d0.h"
#include "main/code_020441fc.h"
#include "main/code_020446f0.h"
#include "main/code_02044844.h"
#include "main/code_0204487c.h"
#include "main/code_02044aa0.h"
#include "main/code_02044ab4.h"
#include "main/code_0205683c.h"
#include "main/code_020567c4.h"
#include "main/code_0205f738.h"
#include "main/code_0206be10.h"
#include "main/code_020a5c54.h"
#include "main/code_020020d4.h"
#include "main/code_02004058.h"
#include "main/code_020378d0.h"
#include "main/code_02042e7c.h"
#include "main/code_02096248.h"
#include "main/code_0202cb30.h"
#include "main/code_02042b8c.h"

#pragma thumb on

void UnkStruct_020346f0::func_0202f58c(Vec3 *b) {
    s32 k;
    Vec3 w;
    Vec3 v;
    Vec3 u;
    UnkStruct_020346f0 *p;
    s32 i;
    s32 t;
    switch (mUnk_61a) {
        case 0:
            func_02041724(5);
            func_02042e7c();
            func_020a5d28(data_020f4fb8, 0x2055);
            mUnk_61a = 1;
            break;
        case 1:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                mUnk_65d = 1;
                func_02042e3c(0);
                mUnk_61c = 30;
                mUnk_61a = 2;
            }
            break;
        case 2:
            if (mUnk_61c == 0) {
                func_02040720(&v, this);
                vfunc_74(&v);
                for (i = 0; i < 2; i++) {
                    t = vfunc_4();
                    if (t == 142) {
                        t = 143;
                    }
                    func_02040720(&u, this);
                    *(Unk02040480A *) &w = *(Unk02040480A *) &u;
                    p = func_02040140(this, t, &w, mUnk_6bc);
                    p->func_0203f858(this);
                }
                mUnk_61a = 10;
            }
            break;
        case 10:
            mUnk_61c = func_02044ab4(45);
            mUnk_61a = 11;
            break;
        case 11:
            if (mUnk_61c == 0) {
                func_02041724(11);
                mUnk_65d = 0;
                func_020a5d28(data_020f4fb8, 0x2054);
                mUnk_61a = 12;
            }
            break;
        case 12:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                func_02041724(0);
                func_02042e3c(1);
                k = mUnk_682;
                if (k < 480) {
                    mUnk_682 = 480;
                }
                func_0203fd6c(2);
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202f314(Vec3 *b) {
    s32 k;
    Vec3 w;
    Vec3 v;
    Vec3 t;
    s32 m;
    s32 e;
    s32 c;
    s32 *p;
    u16 *q;
    Vec3 *d;
    switch (mUnk_61a) {
        case 0:
            func_02041724(8);
            func_020426a4();
            func_02042e7c();
            func_02040720(&v, this);
            mUnk_688 = v.x;
            mUnk_68c = v.y;
            mUnk_690 = v.z;
            p = &mUnk_6c0;
            *p = func_020414fc();
            mUnk_710 = *p;
            mUnk_61a = 1;
            break;

        case 1:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                func_02041724(3);
                mUnk_6a0 = mUnk_4b8->mUnk_28->mUnk_07;
                mUnk_2be = 2;
                t = func_02041078(func_020415d8());
                d = &t;
                e = d->y;
                func_020b1468(&w, 0, e, 0);
                func_020375f0(&mUnk_564, func_020415d8(), &w, 0);
                mUnk_61c = 180;
                mUnk_61a = 2;
            }
            break;

        case 2:
            m = func_02041324();
            p = &mUnk_710;
            *p = func_0204487c(*p - 428);
            b->x = b->x + (-(m * ((*p >= 0) ? (data_020df688[(((*p << 16) / 0x6488 & 0xffff) >> 4) * 2])
                                            : (-data_020df688[(((-(*p) << 16) / 0x6488 & 0xffff) >> 4) * 2]))) >>
                           12);
            c = mUnk_710;
            if (c < 0) {
                c = -c;
            }
            b->z = b->z + (-(m * data_020df688[(((c << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1]) >> 12);
            c = mUnk_6c0;
            if (c >= 0) {
                e = data_020df688[(((c << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                e = -data_020df688[(((-c << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            m = m / 2;
            b->x = b->x + (-(m * e) >> 12);
            c = mUnk_6c0;
            if (c < 0) {
                c = -c;
            }
            b->z = b->z + (-(m * data_020df688[(((c << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1]) >> 12);
            if (mUnk_61c == 0) {
                func_02041724(9);
                mUnk_2be = 0;
                mUnk_61a = 3;
            }
            break;

        case 3:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                func_02042acc();
                k = mUnk_682;
                if (k < 240) {
                    mUnk_682 = 240;
                }
                func_02041724(0);
                func_0203fd6c(2);
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202f1f4(Vec3 *b) {
    s32 k;
    Vec3 v;
    u16 *p;
    switch (mUnk_61a) {
        case 0:
            func_020a5d28(data_020f4fb8, 0x2057);
            func_02041724(5);
            func_02042e3c(0);
            func_02040fe0(0);
            mUnk_61a = 1;
            break;
        case 1:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                func_02040720(&v, this);
                mUnk_688 = v.x;
                mUnk_68c = v.y;
                mUnk_690 = v.z;
                func_0203a5d0();
                mUnk_65d = 1;
                mUnk_61a = 2;
            }
            break;
        case 2:
            if (func_0203a618(b, func_02041324()) != 0) {
                func_020a5d28(data_020f4fb8, 0x2058);
                func_02041724(11);
                mUnk_65d = 0;
                mUnk_61a = 3;
            }
            break;
        case 3:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                func_02042e3c(1);
                k = mUnk_682;
                if (k < 240) {
                    mUnk_682 = 240;
                }
                func_0203fd6c((u16) func_0203fcf4());
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202f15c(Vec3 *b) {
    s32 k;
    u16 *p;
    switch (mUnk_61a) {
        case 0:
            func_02041724(3);
            mUnk_61a = 1;
            return;
        case 1:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                if (func_02007818(&mUnk_608) != 0) {
                    func_0202cd68(this, (func_02007818(&mUnk_608) != 0 ? mUnk_608 : 0)->vfunc_4());
                    func_02041724(0);
                    mUnk_633 = 1;
                    k = mUnk_682;
                    if (k < 240) {
                        mUnk_682 = 240;
                    }
                }
                func_0203fd6c(2);
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202effc(Vec3 *b) {
    Vec3 v;
    Vec3 w;
    Vec3 t;
    switch (mUnk_61a) {
        case 0:
            func_02041724(5);
            mUnk_2b6 = 2;
            mUnk_710 = vfunc_76()->x;
            mUnk_714 = vfunc_76()->z;
            mUnk_61c = 180;
            mUnk_61a = 1;
            break;
        case 1:
            t = func_020447c0(func_02044aa0(12868));
            func_020b1468(&v, mUnk_710 + t.x * 6, 0, mUnk_714 + t.z * 6);
            mUnk_688 = v.x;
            mUnk_68c = v.y;
            mUnk_690 = v.z;
            mUnk_6bc = func_020414fc();
            mUnk_653 = 1;
            func_0203a5d0();
            mUnk_61a = 2;
            break;
        case 2:
            if (func_0203a618(b, 4000) != 0) {
                func_020b1468(&w, mUnk_710, 0, mUnk_714);
                mUnk_688 = w.x;
                mUnk_68c = w.y;
                mUnk_690 = w.z;
                mUnk_6bc = func_020414fc();
                mUnk_653 = 1;
                func_0203a5d0();
                mUnk_61a = 3;
            }
            break;
        case 3:
            if (func_0203a618(b, 4000) != 0) {
                if (mUnk_61c != 0) {
                    mUnk_61a = 1;
                } else {
                    func_0203fd6c(2);
                }
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202eeec(Vec3 *b) {
    s32 k;
    u16 *p;
    switch (mUnk_61a) {
        case 0:
            func_020426a4();
            mUnk_6a0 = mUnk_4b8->mUnk_28->mUnk_07;
            if (mUnk_4e4 != 0) {
                func_02041724(10);
                mUnk_61a = 1;
                return;
            }
            func_02041724(5);
            mUnk_61a = 2;
            return;
        case 1:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                func_02041724(5);
                mUnk_61a = 2;
                return;
            }
            break;
        case 2:
            mUnk_65f = 1;
            func_020448fc(1);
            func_020a5d28(data_020f4fb8, 0x202b);
            mUnk_61c = 0;
            mUnk_61a = 3;
            return;
        case 3:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                func_02041724(0);
                k = mUnk_682;
                if (k < 30) {
                    mUnk_682 = 30;
                }
                func_0203fd6c(2);
                return;
            }
            mUnk_65e = 1;
            k = mUnk_61c;
            if (k == 0) {
                mUnk_61c = 30;
                func_02041e98();
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202ecc8(Vec3 *b) {
    s32 k;
    s32 *p;
    u16 *q;
    switch (mUnk_61a) {
        case 0:
            mUnk_6a0 = mUnk_4b8->mUnk_28->mUnk_07;
            if (vfunc_76()->y > 0) {
                func_02041724(13);
                mUnk_2b6 = 2;
                mUnk_6c8 = func_02042b4c();
                mUnk_61a = 1;
            } else {
                func_02041724(10);
                mUnk_61a = 10;
            }
            break;
        case 1:
            p = &mUnk_6c8;
            *p = *p + mUnk_604;
            b->y = *p;
            if (b->y < 0) {
                func_02042e7c();
                func_02041724(14);
                mUnk_61c = 0;
                mUnk_2b6 = 1;
                mUnk_65f = 1;
                mUnk_61a = 2;
            }
            break;
        case 2:
            p = &mUnk_6c8;
            *p = *p + mUnk_604;
            b->y = *p;
            if (b->y + vfunc_76()->y < 0) {
                b->y = -vfunc_76()->y;
                func_020448fc(1);
                func_020a5d28(data_020f4fb8, 0x202b);
                func_02041724(5);
                mUnk_61a = 100;
            }
            break;
        case 10:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                func_02042e7c();
                func_02041724(5);
                func_020448fc(1);
                func_020a5d28(data_020f4fb8, 0x202b);
                mUnk_61a = 100;
            }
            break;
        case 100:
            mUnk_65e = 1;
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                func_02041724(0);
                k = mUnk_682;
                if (k < 30) {
                    mUnk_682 = 30;
                }
                mUnk_6f3 = 0;
                if (mUnk_623 != 0) {
                    mUnk_6f0 = func_02044ab4(60) + 600;
                } else {
                    mUnk_6f0 = func_02044ab4(300) + 1800;
                }
                func_0203fd6c(2);
            } else {
                if ((mUnk_620 & 31) == 0) {
                    func_020448fc(1);
                }
                k = mUnk_61c;
                if (k == 0) {
                    mUnk_61c = 30;
                    func_02041e98();
                }
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202ec10(Vec3 *b) {
    s32 k;
    Unk0206a318C r;
    Vec3 w;
    Unk0205f738 *q;
    u16 *p;
    switch (mUnk_61a) {
        case 0:
            func_02041724(5);
            func_02042e7c();
            mUnk_61a = 1;
            break;
        case 1:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                q = &mUnk_2f8->mUnk_374;
                if (q->mUnk_45 == 0) {
                    func_0205f738(q, 1, 60);
                }
                w = *vfunc_76();
                func_0203ff9c(&r, this, 52, &w, 0, 0, 0xffff);
                k = mUnk_682;
                if (k < 720) {
                    mUnk_682 = 720;
                }
                func_0203fd6c(3);
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202eac8(Vec3 *b) {
    Vec3 v;
    Unk0206a318C c;
    u32 t;
    u16 *p;
    s32 k;
    switch (mUnk_61a) {
        case 0:
            func_02041584();
            v = func_0205683c(&mUnk_2f8);
            mUnk_688 = v.x + 0x10000;
            mUnk_68c = v.y;
            mUnk_690 = v.z + 0xe000;
            mUnk_653 = 1;
            mUnk_61a = 1;
            break;
        case 1:
            if (func_0203a618(b, func_02041378()) != 0) {
                func_0205f738(&mUnk_2f8->mUnk_374, 0, 60);
                func_02041724(3);
                mUnk_61c = 0;
                mUnk_61e = 2;
                mUnk_61a = 2;
            }
            break;
        case 2:
            if (mUnk_61c == 0) {
                func_02042e7c();
                t = func_020415d8();
                c.mUnk_00 = 0;
                c.mUnk_04 = 0;
                func_020375f0(&c, t, 0, 0);
                t++;
                if (t >= 4) {
                    t = 0;
                }
                func_02041624(t);
                mUnk_6bc = func_02044844(t);
                mUnk_61c = 20;
            }
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                mUnk_61e--;
                if (mUnk_61e <= 0) {
                    k = mUnk_682;
                    if (k < 120) {
                        mUnk_682 = 120;
                    }
                    func_02041724(0);
                    func_0203fd6c(2);
                }
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202e9c4(Vec3 *b) {
    Unk0206a318C r;
    Vec3 v;
    u32 t;
    switch (mUnk_61a) {
        case 0:
            func_02041724(5);
            mUnk_61c = 0;
            mUnk_61e = 1;
            mUnk_61a = 1;
            return;
        case 1:
            if (mUnk_61c == 0) {
                func_02042e7c();
                t = func_020415d8();
                v = func_020447c0(mUnk_6bc);
                Vec3 w = func_02041028(t);
                func_0203fffc(&r, this, 371, &w, &v, 0xffff);
                t++;
                if (t >= 4) {
                    t = 0;
                }
                func_02041624(t);
                mUnk_6bc = func_02044844(t);
                mUnk_61c = 20;
            }
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                mUnk_61e--;
                if (mUnk_61e <= 0) {
                    s32 k = func_02042b8c();
                    if (mUnk_682 < k) {
                        mUnk_682 = k;
                    }
                    func_02041724(0);
                    func_0203fd6c(2);
                }
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202e838(Vec3 *b) {
    Vec3 w;
    Vec3 v;
    Unk0206a318C r;
    s32 t;
    switch (mUnk_61a) {
        case 0:
            func_020441fc();
            mUnk_61a = 1;
            break;
        case 1:
            w = *vfunc_80();
            func_020b1468(&v, 0, 0, 1);
            func_0203ff9c(&r, this, 301, &w, 0, &v, 0xffff);
            mUnk_61c = 60;
            mUnk_61a = 2;
            break;
        case 2:
            if (mUnk_61c == 0) {
                func_02041584();
                t = vfunc_4();
                if (mUnk_710 == 0) {
                    switch (t) {
                        case 229:
                            switch (func_02044ab4(3)) {
                                case 1:
                                    t = 230;
                                    break;
                                case 2:
                                    t = 232;
                                    break;
                                default:
                                    t = 234;
                                    break;
                            }
                            break;
                        case 230:
                            if (func_02044ab4(2) == 1) {
                                t = 232;
                            } else {
                                t = 234;
                            }
                            break;
                        case 232:
                            if (func_02044ab4(2) == 1) {
                                t = 230;
                            } else {
                                t = 234;
                            }
                            break;
                        case 234:
                            if (func_02044ab4(2) == 1) {
                                t = 230;
                            } else {
                                t = 232;
                            }
                            break;
                    }
                } else {
                    t = 229;
                }
                func_0202cd68(this, t);
                func_020415bc();
                mUnk_61c = 120;
                mUnk_61a = 3;
            }
            break;
        case 3:
            if (mUnk_61c == 0) {
                mUnk_6f3 = 0;
                if (vfunc_4() == 229) {
                    mUnk_6f0 = func_02044ab4(60) + 600;
                } else {
                    mUnk_6f0 = func_02044ab4(120) + 1320;
                }
                func_0203fd6c(2);
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202e630(Vec3 *b) {
    Unk0206a318C c;
    Unk0206a318C r;
    Vec3 w;
    u32 t;
    switch (mUnk_61a) {
        case 0:
            func_020441fc();
            func_020415bc();
            if (vfunc_76()->y > 0) {
                mUnk_61a = 1;
            } else {
                mUnk_61a = 2;
            }
            break;
        case 1:
            if (vfunc_76()->y > 0) {
                func_0203a99c(b);
            } else {
                func_020a5d28(data_020f4fb8, 0x203f);
                func_020448fc(1);
                mUnk_61a = 2;
            }
            break;
        case 2:
            func_02042e7c();
            func_020426a4();
            func_02041724(3);
            mUnk_61c = mUnk_4b8->mUnk_28->mUnk_02;
            mUnk_61a = 3;
            break;
        case 3:
            if (mUnk_61c == 0) {
                c.mUnk_00 = 0;
                c.mUnk_04 = 0;
                func_020375f0(&c, func_020415d8(), 0, 0);
                mUnk_61a = 10;
            }
            break;
        case 10:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                mUnk_6f3 = 0;
                t = func_02044ab4(3);
                if (t == mUnk_6f2) {
                    t++;
                    if ((s32) t >= 3) {
                        t = 0;
                    }
                }
                mUnk_6f2 = t;
                if (vfunc_4() == 7) {
                    mUnk_6f0 = func_02044ab4(60) + 600;
                    switch (t) {
                        case 0:
                            t = 422;
                            break;
                        case 1:
                            t = 423;
                            break;
                        default:
                            t = 424;
                            break;
                    }
                } else {
                    if (vfunc_4() == 8) {
                        mUnk_6f0 = func_02044ab4(60) + 3600;
                    } else {
                        mUnk_6f0 = func_02044ab4(120) + 840;
                    }
                    switch (t) {
                        case 0:
                            t = 419;
                            break;
                        case 1:
                            t = 420;
                            break;
                        default:
                            t = 421;
                            break;
                    }
                }
                w = *vfunc_76();
                func_0203fffc(&r, this, t, &w, 0, 0xffff);
                func_02041724(0);
                func_0203fd6c(2);
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202e5cc(Vec3 *b) {
    switch (mUnk_61a) {
        case 0:
            func_02041724(5);
            func_02042e7c();
            mUnk_61a = 1;
            break;
        case 1:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                mUnk_704 = 75;
                mUnk_706 = 1;
                func_02041724(0);
                func_0203fd6c(2);
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202e480(Vec3 *b) {
    Vec3 v;
    Vec3 w;
    Vec3 u;
    UnkStruct_020346f0 *p;
    func_02040d7c(&u, this);
    s32 x = u.x;
    x = (s64) x;
    s32 z = u.z;
    s32 c = mUnk_4b8->mUnk_08;
    c = (c + c / 2 + 128) << 9;
    switch (mUnk_61a) {
        case 0:
            func_02042e7c();
            func_02041724(5);
            mUnk_61a = 1;
            break;
        case 1:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                func_020b1468(&v, x - c, 0, z);
                p = func_02040140(this, 82, &v, func_0204487c(func_020414c8(&v) + 12868));
                if (p != 0) {
                    p->func_02042e7c();
                    if ((mUnk_418 & 0x20000) != 0) {
                        p->mUnk_418 |= 0x20000;
                    } else {
                        p->mUnk_418 &= ~0x20000;
                    }
                }
                func_02041724(0);
                mUnk_61c = 30;
                mUnk_61a = 2;
            }
            break;
        case 2:
            if (mUnk_61c == 0) {
                func_020b1468(&w, x + c, 0, z);
                p = func_02040140(this, 82, &w, func_0204487c(func_020414c8(&w) + 12868));
                if (p != 0) {
                    p->func_02042e7c();
                    if ((mUnk_418 & 0x20000) != 0) {
                        p->mUnk_418 |= 0x20000;
                    } else {
                        p->mUnk_418 &= ~0x20000;
                    }
                }
                func_0203fd6c(2);
            }
            break;
    }
}

void UnkStruct_020346f0::func_0202e338(Vec3 *b) {
    Vec3 v;
    Unk0206a318C r;
    u32 t;
    switch (mUnk_61a) {
        case 0:
            func_02041724(5);
            func_02042e7c();
            func_020426a4();
            v = func_020447c0(mUnk_6bc);
            Vec3 w = func_02041028(func_020415d8());
            if (vfunc_4() == 141) {
                switch (func_02044ab4(3)) {
                    case 0:
                        t = 403;
                        break;
                    case 1:
                        t = 404;
                        break;
                    default:
                        t = 405;
                        break;
                }
                func_0206be10(&mUnk_2f8->mUnk_19b0, (s32) this);
            } else {
                switch (func_02044ab4(3)) {
                    case 0:
                        t = 406;
                        break;
                    case 1:
                        t = 407;
                        break;
                    default:
                        t = 408;
                        break;
                }
            }
            func_0203fffc(&r, this, t, &w, &v, 0xffff);
            mUnk_564.mUnk_00 = r.mUnk_00;
            mUnk_564.mUnk_04 = r.mUnk_04;
            mUnk_61a = 1;
            break;
        case 1:
            if (func_020020d4(&mUnk_2a8, mUnk_38) != 0) {
                if (vfunc_4() == 141) {
                    mUnk_6f0 = 420;
                } else {
                    mUnk_6f0 = 480;
                }
                func_0203fd6c(2);
            }
            break;
    }
}

s32 Pokemon::func_v70(s32 a, s32 b) {
    if (mUnk_4a0 == 2) {
        return 0;
    }
    if (Character::func_v70(a, b) != 0) {
        return 1;
    }
    switch (mUnk_618) {
        case 21:
        case 79:
        case 80:
        case 81:
        case 82:
            return 0;
    }
    return 1;
}

void Pokemon::vfunc_14() {
    s32 x;
    Vec3 v;
    Vec3 w;
    s32 y;
    s32 z;
    s32 t;
    if (UnkStruct_020e421c::mUnk_00 == 0) {
        return;
    }
    if (mUnk_626 != 0 && mUnk_65d != 0) {
        x = 0;
        y = 0;
        z = 0;
        if (((UnkStruct_020346f0 *) this)->func_02042e0c() != 0) {
            t = 24;
        } else if (((UnkStruct_020346f0 *) this)->func_02042e24() != 0) {
            t = 10;
        } else {
            t = 16;
        }
        TPTarget::mUnk_10 = 0;
        *(s32 *) &this->TPTarget::mUnk_24 = t;
    } else {
        s32 p = mUnk_4b8->mUnk_09;
        s32 q = mUnk_4b8->mUnk_0a;
        s32 k = mUnk_4b8->mUnk_0b;
        z = k;
        if ((u32) ((UnkStruct_020346f0 *) this)->func_020415d8() >= 2) {
            p = -p;
        }
        x = p + (Billboard::mUnk_2a0.mUnk_0a >> 8) << 9;
        y = q - (Billboard::mUnk_2a0.mUnk_0c >> 8) << 9;
        z <<= 9;
        t = mUnk_4b8->mUnk_08;
        TPTarget::mUnk_10 = 0;
        *(s32 *) &this->TPTarget::mUnk_24 = t;
    }
    func_020b1468(&v, x, y, z);
    w = *vfunc_08();
    func_020b1434(&v, &w);
    Unk02040018F r = func_020567c4(&this->UnkStruct_020e421c::mUnk_00, &v);
    TPTarget::mUnk_18 = r.mUnk_00;
    TPTarget::mUnk_1c = r.mUnk_04;
    TPTarget::mUnk_20 = v.z;
}

#pragma thumb off
