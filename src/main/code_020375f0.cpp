#include "main/code_020375f0.h"
#include "main/code_02041584.h"
#include "main/code_020415d8.h"
#include "main/code_02041028.h"
#include "main/code_020446f0.h"
#include "main/code_02044844.h"
#include "main/code_0204487c.h"
#include "main/code_02044ab4.h"
#include "main/code_0203ffe0.h"
#include "main/code_0205f51c.h"
#include "main/code_0203ea1c.h"
#include "main/code_020043d8.h"

static const Unk020375f0A data_020dd88c[8] = {
    {50, 15}, {52, 5}, {53, 5}, {74, 20}, {276, 20}, {75, 20}, {77, 15}, {0, 0},
};

void UnkStruct_020346f0::func_020375f0(Unk0206a318C *b, int c, Vec3 *d, Vec3 *e) {
    Unk0206a318C k;
    Unk0206a318C l;
    Unk0206a318C m;
    int n;
    int o;

    if (mUnk_4a0 == 1) {
        switch (vfunc_17()) {
            case 17:
            case 18:
            case 23:
            case 30:
            case 48:
                if (c == 1) {
                    c = 0;
                }
                if (c == 2) {
                    c = 3;
                }
                mHeading = func_02044844(c);
                FaceHeading();
                c = GetFacing();
                break;
        }
    }
    if (mMoveKind == 36) {
        if (c == 1) {
            c = 0;
        }
        if (c == 2) {
            c = 3;
        }
    }
    o = func_0204487c(func_02044844(c));
    if (c == 0 || c == 2) {
        mUnk_6ec = o - 0x429;
    } else {
        mUnk_6ec = o + 0x429;
    }
    Vec3 f = func_020447c0(mUnk_6ec);
    Vec3 g;
    Vec3 h;
    Vec3 j;
    n = mUnk_4b8->mUnk_28->mUnk_0a;
    f.x = (f.x * n) >> 12;
    f.z = (f.z * n) >> 12;
    j = GetFacingPointPosition(c);
    g.x = j.x;
    g.y = j.y;
    g.z = j.z;
    if (e != 0) {
        e->x = g.x;
        e->y = g.y;
        e->z = g.z;
    }
    c = mUnk_4b8->mUnk_28->mUnk_00;
    if (c == 0x18e) {
        if (func_02044ab4(2) != 0) {
            c = 0x18f;
        }
    }
    if (mState == 13) {
        int p = 0;
        int q = 0;
        int r = func_02044ab4(100);
        for (; data_020dd88c[p].mUnk_00 != 0; p++) {
            q += data_020dd88c[p].mUnk_02;
            if (q >= r) {
                c = data_020dd88c[p].mUnk_00;
                break;
            }
        }
    }
    mUnk_673 = mUnk_4b8->mUnk_28->mUnk_07;
    if (d != 0) {
        func_0203ffe0(&k, this, c, &g, &f, d, 0xffff);
        b->mUnk_00 = k.mUnk_00;
        b->mUnk_04 = k.mUnk_04;
    } else {
        func_0203fffc(&l, this, c, &g, &f, 0xffff);
        b->mUnk_00 = l.mUnk_00;
        b->mUnk_04 = l.mUnk_04;
    }
    mUnk_673 = 0;
    if (vfunc_7() == 209) {
        h.x = g.x;
        h.y = g.y;
        h.z = g.z;
        h.y = g.y + 0x8000;
        func_0203fffc(&m, this, 0x164, &h, &f, 0xffff);
    }
    switch (mState) {
        case 12:
        case 13: {
            Unk0205f51c *s = (Unk0205f51c *) &mUnk_2f8->mUnk_374;
            if (s != 0) {
                switch (c) {
                    case 51:
                        func_0205f588(s, &g);
                        break;
                    case 52:
                        func_0205f68c(s, &g);
                        break;
                    case 53:
                        func_0205f5f4(s, &g);
                        break;
                    case 47:
                        func_0205f51c(s, &g);
                        break;
                }
            }
        }
    }
    if (mUnk_4a0 == 1) {
        u32 t = 0;
        switch (vfunc_17()) {
            case 17:
                t = 0x80;
                break;
            case 18:
                t = 0x400000;
                break;
            case 48:
                t = 0x200000;
                break;
        }
        if (t != 0) {
            UnkStruct_020346f0 *u = mUnk_48c->mUnk_00;
            while (u != 0) {
                if (u != this && (u->mUnk_418 & 16) && u->mUnk_4a0 == 0) {
                    if (u->func_020043d8() != 0) {
                        u->func_0203ea1c(t, 0);
                    }
                }
                u = u->mUnk_490;
            }
        }
    }
}
