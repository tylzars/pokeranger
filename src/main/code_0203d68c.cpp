#include "main/code_0203d68c.h"
#include "main/code_02003260.h"
#include "main/code_02007818.h"
#include "main/code_02007bc4.h"
#include "main/code_02040018.h"
#include "main/code_0203ce74.h"
#include "main/code_0203d61c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203ff9c.h"
#include "main/code_0203ffe0.h"
#include "main/code_0203f27c.h"
#include "main/code_02041000.h"
#include "main/code_02041f44.h"
#include "main/code_02042000.h"
#include "main/code_02042ab4.h"
#include "main/code_02043d44.h"
#include "main/code_02042d84.h"
#include "main/code_02044000.h"
#include "main/code_02044ab4.h"
#include "main/code_0204487c.h"
#include "main/code_02058000.h"
#include "main/code_02090a0c.h"
#include "main/code_0206b4ac.h"
#include "main/code_0206e8f0.h"
#include "main/code_0206ec18.h"
#include "main/code_02022808.h"
#include "main/code_0206efd8.h"

#pragma thumb on

void UnkStruct_020346f0::func_0203d68c() {
    if ((mUnk_620 & 3) == 0) {
        u32 b = mUnk_41f;
        switch (mUnk_680) {
            case 1:
                if (b > 1) {
                    mUnk_41f = b - 1;
                    b = b - 1;
                    func_02090bd4(&mUnk_520, b);
                }
                if (b <= 1) {
                    mUnk_680 = 2;
                }
                break;
            case 2:
                if (b < 31) {
                    mUnk_41f = b + 1;
                    b = b + 1;
                    func_02090bd4(&mUnk_520, b);
                }
                if (b >= 31) {
                    mUnk_41f = 30;
                    mUnk_680 = 0;
                }
                break;
        }
    }
}

void UnkStruct_020346f0::func_0203d708(Vec3 *b) {
    if (mUnk_680 != 0) {
        if (mUnk_4a4 == 18) {
            func_0203d68c();
            return;
        }
        switch (func_02042de0()) {
            case 8:
                if ((mUnk_620 & 3) == 0) {
                    func_0203d61c();
                }
                break;
            case 9:
                func_0203d5fc(this);
                break;
        }
    }
}

void UnkStruct_020346f0::func_0203d758() {
    s32 d;
    s32 e;
    s32 f;
    s32 h;
    s32 b;
    for (b = 0; b < mUnk_5f0; b++) {
        Vec3 *c = vfunc_80();
        d = c->x;
        e = c->y;
        f = c->z;
        if (func_0206efd8((Unk0206a318C *) &mUnk_574[b]) != 0) {
            Vec3 g;
            g.x = d;
            g.y = e;
            g.z = f;
            h = func_0204487c(mUnk_5ec + b * (0x6488 / mUnk_5f0));
            s32 i;
            if (h >= 0) {
                i = data_020df688[(((h << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                i = -data_020df688[(((-h << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            g.x += -(i * 0x3000) >> 12;
            if (h < 0) {
                h = -h;
            }
            g.z += -(data_020df688[(((h << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * 0x1800) >> 12;
            Unk0206a318C *j = (Unk0206a318C *) ((u8 *) mUnk_574 + b * 8);
            g.y = func_0206ebb0(j)->y;
            func_0206ec18(j, &g);
        }
    }
    mUnk_5ec = func_0204487c(mUnk_5ec + 0x8e);
}

void UnkStruct_020346f0::func_0203d86c() {
    if (mUnk_65d != 0) {
        mUnk_8c |= 1;
        mUnk_520.mUnk_33 = 1;
    } else {
        mUnk_8c &= ~1;
        if (mUnk_4a4 != 28) {
            mUnk_520.mUnk_33 = 0;
        }
    }
    if (mUnk_65d != 0) {
        if (vfunc_76()->y <= 0) {
            if ((mUnk_620 & 31) == 0) {
                func_02041f44(1);
            }
            func_02041ee4(mUnk_41f);
        }
    }
}

void UnkStruct_020346f0::func_0203d8fc(int b) {
    mUnk_665 = 0;
    u8 c = mUnk_65d;
    if (c != 0 || b != 0) {
        if (c != 0) {
            mUnk_8c |= 1;
        } else if (mUnk_4b8->mUnk_13 == 1) {
            s32 d = func_02058154(&mUnk_2fc, vfunc_76());
            s32 e = d - (vfunc_76()->y >> 9);
            if (e > 0) {
                mUnk_8a = e;
                mUnk_8c |= 2;
            } else {
                mUnk_8c &= ~2;
            }
            mUnk_8c &= ~1;
        } else {
            mUnk_8c |= 1;
            mUnk_665 = 1;
        }
        mUnk_520.mUnk_33 = 1;
    } else {
        mUnk_8c &= ~2;
        mUnk_8c &= ~1;
        u32 f = mUnk_618;
        if (f == 43 || f == 52 || f == 54) {
            mUnk_520.mUnk_33 = 1;
        } else {
            mUnk_520.mUnk_33 = 0;
        }
    }
    if (mUnk_8c & 2) {
        if (func_0206efd8((Unk0206a318C *) &mUnk_554) == 0) {
            func_02041e34((Unk0206a318C *) &mUnk_554);
        }
        if (func_0206efd8((Unk0206a318C *) &mUnk_554) != 0) {
            Vec3 g;
            func_020b1468(&g, 0, mUnk_8a << 9, 0);
            func_0206eb40(&mUnk_554, &g);
        }
    } else if (func_0206efd8((Unk0206a318C *) &mUnk_554) != 0) {
        func_0206b4ac((Unk0206b4ac *) &mUnk_2f8->mUnk_19b0, (Unk0206b4acB *) &mUnk_554);
        Unk0206a318B *g = 0;
        mUnk_554 = g;
        if (g != 0) {
            mUnk_558 = g->mUnk_4c;
        } else {
            mUnk_558 = (s32) g;
        }
    }
}

void UnkStruct_020346f0::func_0203daa0() {
    if (mUnk_520.mUnk_33 == 0) {
        s32 b = vfunc_76()->y;
        if (mUnk_4a4 == 20) {
            b = 0;
        } else if (mUnk_4a8 & 0x80) {
            b = 0;
        }
        s32 c = 32 - (b >> 31);
        if (c < 0) {
            c = 0;
        }
        if (c > 32) {
            c = 32;
        }
        if ((u32) c < mUnk_41f) {
            func_02090bd4(&mUnk_520, c);
        }
    }
}

void UnkStruct_020346f0::func_0203db0c(Vec3 *b, int c) {
    s32 d = 0;
    if (vfunc_76()->y == 0) {
        switch (vfunc_7()) {
            case 28:
            case 29:
                d = 1;
                break;
            default:
                if (mUnk_4a0 != 1 && mUnk_65d != 0) {
                    d = 1;
                }
                break;
        }
    }
    if (d != 0 && (c & 7) == 0) {
        if (b->x != 0 || b->z != 0) {
            s32 f = func_020c1b28(b->x, b->z);
            f = func_0204487c(f + (func_02044ab4(2) != 0 ? 0x1922 : -0x1922));
            s32 g = func_02044ab4(0x800);
            Vec3 *h = vfunc_76();
            Vec3 i;
            i.x = h->x;
            i.y = h->y;
            i.z = h->z;
            s32 j;
            if (f >= 0) {
                j = data_020df688[(((f << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                j = -data_020df688[(((-f << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            i.x += -(g * j) >> 12;
            if (f < 0) {
                f = -f;
            }
            i.z += -(g * data_020df688[(((f << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1]) >> 12;
            Unk0206a318C k;
            func_0203ff9c(&k, this, 0x65, &i, 0, 0, 0xffff);
        }
    }
}

void UnkStruct_020346f0::func_0203dc48(Vec3 *b) {
    s32 c = 0;
    switch (vfunc_7()) {
        case 55:
            c = 100;
            break;
        case 56:
            c = 0x176;
            break;
        case 117:
            c = 0x13f;
            break;
        case 118:
            c = 0x179;
            break;
    }
    if (c != 0) {
        if ((mUnk_620 & 31) == 0) {
            if (b->x != 0 || b->z != 0) {
                if (vfunc_76()->y == 0) {
                    s32 d = func_020c1b28(b->x, b->z);
                    d = func_0204487c(d + (func_02044ab4(2) != 0 ? 0x1922 : -0x1922));
                    s32 e = func_02044ab4(0x400);
                    Vec3 *f = vfunc_76();
                    Vec3 g;
                    g.x = f->x;
                    g.y = f->y;
                    g.z = f->z;
                    s32 h;
                    if (d >= 0) {
                        h = data_020df688[(((d << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    } else {
                        h = -data_020df688[(((-d << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    }
                    g.x += -(e * h) >> 12;
                    if (d < 0) {
                        d = -d;
                    }
                    g.z += -(e * data_020df688[(((d << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1]) >> 12;
                    Unk0206a318C i;
                    func_0203fffc(&i, this, c, &g, 0, 0xffff);
                }
            }
        }
    } else {
        switch (vfunc_7()) {
            case 72:
            case 73:
                if (vfunc_76()->y == 0) {
                    if ((mUnk_620 & 15) == 0) {
                        if (b->x != 0 || b->z != 0) {
                            func_02042818();
                        }
                    }
                }
                break;
        }
    }
}

void UnkStruct_020346f0::func_0203dde4(Vec3 *b) {
    s32 c = 0;
    s32 d = 0;
    s32 e = func_020583fc(&mUnk_2fc, vfunc_76());
    switch (e) {
        case 0x100:
            if (vfunc_76()->y == 0) {
                if ((mUnk_620 & 15) == 0) {
                    func_020428ec();
                }
                c = 1;
                d = c;
            }
            break;
        case 8:
        case 16:
            if (vfunc_76()->y == 0) {
                if (mUnk_4a4 != 26) {
                    if ((mUnk_620 & 15) == 0) {
                        if (b->x != 0 || b->z != 0) {
                            func_02042818();
                        }
                    }
                    d = 1;
                }
            }
            break;
        default:
            if (vfunc_76()->y == 0) {
                if (mUnk_629 != 0) {
                    if ((mUnk_620 & 15) == 0) {
                        if (b->x != 0 || b->z != 0) {
                            func_020423e4();
                        }
                    }
                }
            }
            break;
    }
    if (d == 0) {
        switch (mUnk_4a4) {
            case 11:
                if (mUnk_4a0 != 1) {
                    func_0203dc48(b);
                }
                break;
            case 9:
                func_0203db0c(b, mUnk_620);
                break;
        }
    }
    if (mUnk_4a0 == 2 && mUnk_4a4 == 39 && (mUnk_620 & 31) == 0) {
        Vec3 f;
        func_020b1468(&f, 0, func_02042ab4(), 4);
        Vec3 *g = vfunc_76();
        Vec3 h;
        h.x = g->x;
        h.y = g->y;
        h.z = g->z;
        Unk0206a318C i;
        func_0203ff9c(&i, this, 0x148, &h, 0, &f, 0xffff);
    }
    if (mUnk_4a0 == 2 && vfunc_4() == 137) {
        if (mUnk_706 != 0) {
            mUnk_706--;
            if (mUnk_706 == 0) {
                mUnk_706 = mUnk_704;
                mUnk_704 += mUnk_704 * 100 / 110;
                if (mUnk_704 > 0x320) {
                    mUnk_704 = 0x320;
                }
                Vec3 *f = vfunc_76();
                Vec3 g;
                g.x = f->x;
                g.y = f->y;
                g.z = f->z;
                Unk0206a318C h;
                func_0203fffc(&h, this, 0x11e, &g, 0, 0xffff);
                Unk0206a318C i;
                func_0203fffc(&i, this, 0x187, &g, 0, 0xffff);
            }
        }
    }
    func_0203d8fc(c);
    if (vfunc_7() == 82) {
        if (mUnk_3f8 == 12) {
            s32 f = -vfunc_76()->y << 7 >> 16;
            mUnk_8a = f;
            mUnk_8c |= 2;
            if (f >= -96 && (mUnk_620 & 15) == 0) {
                s32 g = vfunc_76()->x;
                s32 h = vfunc_76()->z + 0x1000;
                Vec3 i;
                func_020b1468(&i, g, 0, h);
                func_02042134(&i);
                Vec3 j;
                func_020b1468(&j, g - 0x2000, 0, h);
                func_02042134(&j);
                Vec3 k;
                func_020b1468(&k, g + 0x2000, 0, h);
                func_02042134(&k);
            }
        } else {
            mUnk_8c &= ~2;
        }
    }
}

void UnkStruct_020346f0::func_0203e0cc(Vec3 *b) {
    if (mUnk_418 & 0x10) {
        func_0203d758();
        if (mUnk_658 != 0 && (mUnk_620 & 31) == 0) {
            func_02042518();
        }
        if (mUnk_626 != 0) {
            func_0203d86c();
        } else {
            func_0203dde4(b);
            func_0203daa0();
        }
    }
}

void UnkStruct_020346f0::func_0203e130() {
    for (s32 b = 0; b < mUnk_5f0; b++) {
        Vec3 *c = vfunc_80();
        Vec3 d;
        d.x = c->x;
        d.y = c->y;
        d.z = c->z;
        if (func_0206efd8((Unk0206a318C *) &mUnk_574[b]) == 0) {
            Unk0206a318C e;
            func_0203fffc(&e, this, 0x127, &d, 0, 0xffff);
            mUnk_574[b].mUnk_00 = (s32) e.mUnk_00;
            mUnk_574[b].mUnk_04 = e.mUnk_04;
        }
    }
}
