#include "main/code_0203041c.h"
#include "main/code_020375f0.h"
#include "main/code_02041584.h"
#include "main/code_0203ffe0.h"
#include "main/code_02040018.h"
#include "main/code_0203a618.h"

UnkStruct_0203041c *UnkStruct_0203041c::func_02031034() {
    UnkStruct_0203041c *p;
    UnkStruct_0203041c *q = 0;
    int d = 0x7fffffff;
    for (p = *mUnk_48c; p != 0; p = p->mUnk_490) {
        if (p != this && (p->mUnk_418 & 0x10) && p->mUnk_4a0 == 1) {
            void *g = data_020f398c;
            if (func_0202c42c(g, p->vfunc_4()) == 0) {
                Vec3 *a = vfunc_76();
                Vec3 *b = p->vfunc_76();
                Vec3 *c = vfunc_76();
                Vec3 *e = p->vfunc_76();
                int r = func_020446f0(a->x - b->x, c->z - e->z);
                if (r < d) {
                    q = p;
                    d = r;
                }
            }
        }
    }
    if (d > func_02043d44(((UnkStruct_020346f0 *) this))) {
        q = 0;
    }
    return q;
}

void UnkStruct_0203041c::func_02030f0c(Vec3 *p) {
    func_0203a99c(((UnkStruct_020346f0 *) this), p);
    switch (mUnk_61a) {
        case 0:
            mUnk_6cc = mUnk_604;
            mUnk_4a8 |= 0x10;
            func_02041de0(((UnkStruct_020346f0 *) this));
            if (mUnk_4e4) {
                func_02041724(((UnkStruct_020346f0 *) this), 10);
                mUnk_61a = 1;
            } else {
                func_02041724(((UnkStruct_020346f0 *) this), 5);
                mUnk_61a = 2;
            }
            break;
        case 1:
            if (func_020020d4(mUnk_2a8, mUnk_38)) {
                func_02041724(((UnkStruct_020346f0 *) this), 5);
                mUnk_61a = 2;
            }
            break;
        case 2:
            mUnk_61c = func_02044ab4(120) + 180;
            mUnk_61a = 3;
            break;
        case 3:
            if (mUnk_61c == 0) {
                if (mUnk_4e8) {
                    func_02041724(((UnkStruct_020346f0 *) this), 11);
                    mUnk_61a = 4;
                } else {
                    mUnk_61a = 10;
                }
            }
            break;
        case 4:
            if (func_020020d4(mUnk_2a8, mUnk_38)) {
                mUnk_61a = 10;
            }
            break;
        case 10:
            func_0203fe78(((UnkStruct_020346f0 *) this));
            if ((s32) mUnk_682 < 240) {
                mUnk_682 = 240;
            }
            func_0203fd6c(((UnkStruct_020346f0 *) this), 2);
            break;
    }
}

void UnkStruct_0203041c::func_02030e4c(Vec3 *p) {
    u8 c = mUnk_63d;
    if (c == 0) {
        func_0203fd6c(((UnkStruct_020346f0 *) this), 2);
        return;
    }
    Vec3 *q = &mUnk_78;
    s32 x = mUnk_78.x;
    s32 y = q->y;
    s32 z = q->z;
    switch (mUnk_61a) {
        case 0:
            if (c == 0) {
                func_0203fd6c(((UnkStruct_020346f0 *) this), 2);
                return;
            }
            mUnk_62a = 1;
            func_02041724(((UnkStruct_020346f0 *) this), 3);
            mUnk_710 = func_02030de8(x);
            mUnk_61a = 1;
            break;
        case 1:
            if (mUnk_66c) {
                if (mUnk_620 & 2) {
                    x += 0x8000;
                } else {
                    y += 0x8000;
                }
            } else {
                x += 0x1000;
                y += 0x1000;
            }
            if (x >= mUnk_710) {
                x = mUnk_710;
                y = mUnk_710;
                func_0203fd6c(((UnkStruct_020346f0 *) this), 2);
            }
            mUnk_78.x = x;
            mUnk_78.y = y;
            mUnk_78.z = z;
            break;
    }
}

int UnkStruct_0203041c::func_02030e2c(int a) {
    if (mUnk_66c) {
        return 0x30000;
    }
    return (a << 14) + 0x10000;
}

int UnkStruct_0203041c::func_02030de8(int a) {
    int i;
    int r;
    if (mUnk_66c) {
        return func_02030e2c(0);
    }
    for (i = 1; i <= 8; i++) {
        r = func_02030e2c(i);
        if (r > a) {
            i++;
            if (i > 8) {
                i = 8;
            }
            return func_02030e2c(i);
        }
    }
    return r;
}

void UnkStruct_0203041c::func_02030d64() {
    if (mUnk_62a) {
        if (mUnk_618 != 33) {
            Vec3 *q = &mUnk_78;
            s32 x = mUnk_78.x;
            s32 y = q->y;
            s32 z = q->z;
            if (x > 0x10000) {
                if (mUnk_66c) {
                    if (mUnk_620 & 2) {
                        x -= 0x2000;
                    } else {
                        y -= 0x2000;
                    }
                } else {
                    x -= 0x100;
                    y -= 0x100;
                }
                if (x <= 0x10000) {
                    func_02040eb0(((UnkStruct_020346f0 *) this));
                } else {
                    mUnk_78.x = x;
                    mUnk_78.y = y;
                    mUnk_78.z = z;
                }
            } else {
                func_02040eb0(((UnkStruct_020346f0 *) this));
            }
        }
    }
}

void UnkStruct_0203041c::func_02030be0(Vec3 *p) {
    switch (mUnk_61a) {
        case 0: {
            Unk0206a318C e;
            Vec3 a;
            Vec3 b;
            int r;
            func_02041724(((UnkStruct_020346f0 *) this), 3);
            func_02042e7c(((UnkStruct_020346f0 *) this));
            func_020426a4(((UnkStruct_020346f0 *) this));
            r = func_02042d84(((UnkStruct_020346f0 *) this));
            if (r) {
                a = func_02041028(((UnkStruct_020346f0 *) this), func_020415d8(((UnkStruct_020346f0 *) this)));
                b = func_020447c0(mUnk_6bc);
                Vec3 c = func_02041078(((UnkStruct_020346f0 *) this), func_020415d8(((UnkStruct_020346f0 *) this)));
                c.z = 0;
                c.x = 0;
                func_0203ffe0(&e, ((UnkStruct_020346f0 *) this), r, &a, &b, &c, 0xffff);
            }
            if (mUnk_4a0 == 0) {
                Vec3 n;
                Vec3 *v = vfunc_76();
                s32 v1 = v->x - func_02044934()->x;
                Vec3 *w = vfunc_76();
                s32 v2 = w->z - func_02044934()->z;
                func_020b1468(&n, -v1, 0, -v2);
                func_020b132c(&n);
                mUnk_6a4 = n.x;
                mUnk_6a8 = n.y;
                mUnk_6ac = n.z;
                mUnk_6a0 = 0x1000;
            } else if (mUnk_4a0 == 2) {
                mUnk_6a0 = mUnk_4b8->mUnk_28->mUnk_07;
            }
            mUnk_2be = 2;
            mUnk_61a = 1;
            break;
        }
        case 1:
            if (func_020020d4(mUnk_2a8, mUnk_38)) {
                if ((s32) mUnk_682 < 240) {
                    mUnk_682 = 240;
                }
                mUnk_2be = 0;
                func_0203fd6c(((UnkStruct_020346f0 *) this), 2);
            }
            break;
    }
}

void UnkStruct_0203041c::func_02030b74(Vec3 *q) {
    Unk0206a318C e;
    Vec3 z;
    Vec3 v;
    func_02042e7c(((UnkStruct_020346f0 *) this));
    mUnk_680 = 300;
    int r = func_02042d84(((UnkStruct_020346f0 *) this));
    func_020b1468(&z, 0, 0, 0);
    Vec3 *p = vfunc_80();
    v.x = p->x;
    v.y = p->y;
    v.z = p->z;
    func_0203fffc(&e, ((UnkStruct_020346f0 *) this), r, &v, &z, 0xffff);
    func_0203fd6c(((UnkStruct_020346f0 *) this), 2);
}

void UnkStruct_0203041c::func_02030a78(Vec3 *p) {
    switch (mUnk_61a) {
        case 0:
            func_02041724(((UnkStruct_020346f0 *) this), 3);
            func_02042e7c(((UnkStruct_020346f0 *) this));
            func_020426a4(((UnkStruct_020346f0 *) this));
            mUnk_61c = 180;
            mUnk_61a = 1;
            break;
        case 1: {
            Vec3 t;
            t = func_020447c0(mUnk_6bc);
            s32 a = t.x;
            s32 b = t.z;
            Vec3 w = *vfunc_76();
            w.x += a << 3;
            w.z += b << 3;
            mUnk_688 = w.x;
            mUnk_68c = w.y;
            mUnk_690 = w.z;
            if ((mUnk_620 & 0x3f) == 0) {
                Unk020655e0C z;
                z.mUnk_00 = 0;
                z.mUnk_04 = 0;
                func_020375f0(((UnkStruct_020346f0 *) this), &z, func_020415d8(((UnkStruct_020346f0 *) this)), 0, 0);
            }
            func_0203a618(((UnkStruct_020346f0 *) this), p, func_02041324(((UnkStruct_020346f0 *) this)));
            if (mUnk_61c == 0) {
                int r = func_02042b8c(((UnkStruct_020346f0 *) this));
                if (mUnk_682 < r) {
                    mUnk_682 = r;
                }
                func_0203fd6c(((UnkStruct_020346f0 *) this), 2);
            }
            break;
        }
    }
}

void UnkStruct_0203041c::func_02030a20(Vec3 *p) {
    switch (mUnk_61a) {
        case 0:
            func_02041724(((UnkStruct_020346f0 *) this), 5);
            func_02042e7c(((UnkStruct_020346f0 *) this));
            mUnk_61a = 1;
            break;
        case 1:
            if (func_020020d4(mUnk_2a8, mUnk_38)) {
                if ((s32) mUnk_682 < 60) {
                    mUnk_682 = 60;
                }
                func_0203fd6c(((UnkStruct_020346f0 *) this), 2);
            }
            break;
    }
}

void UnkStruct_0203041c::func_0203097c(Vec3 *p) {
    switch (mUnk_61a) {
        case 0: {
            Vec3 w;
            Unk0206a318C e;
            func_02041724(((UnkStruct_020346f0 *) this), 5);
            func_02042e7c(((UnkStruct_020346f0 *) this));
            func_020426a4(((UnkStruct_020346f0 *) this));
            w = func_020447c0(mUnk_6bc);
            Vec3 u = func_02041028(((UnkStruct_020346f0 *) this), func_020415d8(((UnkStruct_020346f0 *) this)));
            func_0203fffc(&e, ((UnkStruct_020346f0 *) this), func_02042d84(((UnkStruct_020346f0 *) this)), &u, &w, 0xffff);
            mUnk_61a = 1;
            break;
        }
        case 1:
            if (func_020020d4(mUnk_2a8, mUnk_38)) {
                func_0203fd6c(((UnkStruct_020346f0 *) this), 2);
            }
            break;
    }
}

// non-matching: frame, regs, order: the two loads from the 8-byte result at sp+0x14 and sp+0x18 come before the first
// store to mUnk_610 instead of one load, one store, one load, one store
void UnkStruct_0203041c::func_020307ac(Vec3 *p) {
    switch (mUnk_61a) {
        case 0:
            if (mUnk_4dc) {
                func_02041724(((UnkStruct_020346f0 *) this), 8);
                mUnk_61a = 1;
            } else {
                func_02041724(((UnkStruct_020346f0 *) this), 3);
                mUnk_61a = 2;
            }
            break;
        case 1:
            if (func_020020d4(mUnk_2a8, mUnk_38)) {
                func_02041724(((UnkStruct_020346f0 *) this), 3);
                mUnk_61a = 2;
            }
            break;
        case 2: {
            UnkStruct_0203041cF o;
            func_02042e7c(((UnkStruct_020346f0 *) this));
            func_020426a4(((UnkStruct_020346f0 *) this));
            Vec3 v = func_02041028(((UnkStruct_020346f0 *) this), func_020415d8(((UnkStruct_020346f0 *) this)));
            Vec3 w = *(Vec3 *) &mUnk_688;
            void *g = data_020f46b0;
            o = func_020676ec(g, &v, &w, ((UnkStruct_020346f0 *) this), 16, func_02040098(((UnkStruct_020346f0 *) this)), 0, 10);
            mUnk_610 = o.mUnk_00;
            mUnk_614 = o.mUnk_04;
            mUnk_61a = 3;
            break;
        }
        case 3: {
            UnkStruct_0203041cD *p = mUnk_610;
            if (!(p != 0 && mUnk_614 == p->mUnk_30 && p->mUnk_34 != 0)) {
                p = 0;
            }
            if (p != 0) {
                if (func_02067c70(&mUnk_610) == 0) {
                    break;
                }
            }
            if (mUnk_4a0 != 1) {
                UnkStruct_0203041cD *q = mUnk_610;
                if (!(q != 0 && mUnk_614 == q->mUnk_30 && q->mUnk_34 != 0)) {
                    q = 0;
                }
                if (q != 0) {
                    func_02067cc0((Unk02067cc0 *) &mUnk_610);
                }
            }
            if (mUnk_4e0) {
                func_02041724(((UnkStruct_020346f0 *) this), 9);
                mUnk_61a = 4;
            } else {
                int r = func_02042b8c(((UnkStruct_020346f0 *) this));
                if (mUnk_682 < r) {
                    mUnk_682 = r;
                }
                func_02041724(((UnkStruct_020346f0 *) this), 0);
                func_0203fd6c(((UnkStruct_020346f0 *) this), 2);
            }
            break;
        }
        case 4:
            if (func_020020d4(mUnk_2a8, mUnk_38)) {
                int r = func_02042b8c(((UnkStruct_020346f0 *) this));
                if (mUnk_682 < r) {
                    mUnk_682 = r;
                }
                func_02041724(((UnkStruct_020346f0 *) this), 0);
                func_0203fd6c(((UnkStruct_020346f0 *) this), 2);
            }
            break;
    }
}

// non-matching: size, frame: 0x48 bytes smaller; the block under if (0) is missing: movs r0, #0; cmp r0, #0; beq,
// then ldrb/subs/strb, an ldmia/stmia copy to sp+0 and two calls, plus push {r4, r5, lr} and sub sp, #12 in the
// prologue
void UnkStruct_0203041c::func_0203071c(Vec3 *p) {
    switch (mUnk_61a) {
        case 0:
            func_02041724(((UnkStruct_020346f0 *) this), 5);
            func_02042e7c(((UnkStruct_020346f0 *) this));
            mUnk_61a = 1;
            break;
        case 1:
            if (func_020020d4(mUnk_2a8, mUnk_38)) {
                if (0) {
                    if (mUnk_672 != 0) {
                        mUnk_672 = mUnk_672 - 1;
                    }
                    Vec3 v = mUnk_5f8;
                    func_02040140(((UnkStruct_020346f0 *) this), 0, &v, mUnk_5f4);
                    func_0204371c(0, mUnk_5f4);
                }
                func_0203fd6c(((UnkStruct_020346f0 *) this), 6);
            }
            break;
    }
}

void UnkStruct_0203041c::func_02030684(Vec3 *p) {
    switch (mUnk_61a) {
        case 0:
            if (func_020415d8(((UnkStruct_020346f0 *) this)) == 0) {
                func_02041724(((UnkStruct_020346f0 *) this), 10);
                func_02042e7c(((UnkStruct_020346f0 *) this));
                mUnk_61a = 1;
            } else {
                func_02041424(((UnkStruct_020346f0 *) this), func_02044844(0));
                func_02041584(((UnkStruct_020346f0 *) this));
            }
            break;
        case 1:
            if (func_020020d4(mUnk_2a8, mUnk_38)) {
                u16 v = mUnk_4b8->mUnk_14;
                if (v != 0) {
                    func_020400c8(((UnkStruct_020346f0 *) this), v, vfunc_76());
                    func_0203e924(((UnkStruct_020346f0 *) this));
                } else {
                    func_0203fd6c(((UnkStruct_020346f0 *) this), 6);
                }
            }
            break;
    }
}

void UnkStruct_0203041c::func_02030648(Vec3 *p) {
    if (func_020020d4(mUnk_2a8, mUnk_38)) {
        if ((s32) mUnk_682 < 240) {
            mUnk_682 = 240;
        }
        func_02041724(((UnkStruct_020346f0 *) this), 0);
        func_0203fd6c(((UnkStruct_020346f0 *) this), 2);
    }
}

void UnkStruct_0203041c::func_0203041c(Vec3 *p) {
    if (mUnk_66f) {
        if (func_02007818(&mUnk_608)) {
            func_02043ba8(func_02007818(&mUnk_608) ? mUnk_608 : 0);
        }
        func_02007830((Unk02003260G *) &mUnk_608, 0);
    }
    if (func_02007818(&mUnk_608) == 0) {
        func_02007830((Unk02003260G *) &mUnk_608, 0);
        if ((s32) mUnk_682 < 240) {
            mUnk_682 = 240;
        }
        func_0203fd6c(((UnkStruct_020346f0 *) this), 2);
        return;
    }
    switch (mUnk_61a) {
        case 0:
            func_02041584(((UnkStruct_020346f0 *) this));
            func_0203a5d0(((UnkStruct_020346f0 *) this));
            mUnk_61a = 1;
            break;
        case 1: {
            UnkStruct_0203041c *q = func_02007818(&mUnk_608) ? mUnk_608 : 0;
            if (q->mUnk_65c) {
                func_02007830((Unk02003260G *) &mUnk_608, 0);
                return;
            }
            Vec3 *v = func_020077c8((Unk02003260G *) &mUnk_608);
            mUnk_688 = v->x;
            mUnk_68c = v->y;
            mUnk_690 = v->z;
            if (func_020411d0(((UnkStruct_020346f0 *) this)) < (mUnk_4b8->mUnk_04 << 9) + 0x1000) {
                func_02043c00(func_02007818(&mUnk_608) ? mUnk_608 : 0, ((UnkStruct_020346f0 *) this));
                func_02041724(((UnkStruct_020346f0 *) this), 3);
                func_02042e7c(((UnkStruct_020346f0 *) this));
                mUnk_61c = 300;
                mUnk_61a = 2;
            } else {
                func_0203a618(((UnkStruct_020346f0 *) this), p, func_02041324(((UnkStruct_020346f0 *) this)));
            }
            break;
        }
        case 2:
            if (mUnk_61c == 0) {
                mUnk_61a = 3;
            }
            break;
        case 3:
            if (func_02007818(&mUnk_608)) {
                Vec3 *v = func_020077c8((Unk02003260G *) &mUnk_608);
                s32 y = v->y;
                s32 z = v->z;
                s32 x = v->x;
                mUnk_688 = x;
                mUnk_68c = y;
                mUnk_690 = z + 0x1000;
                if (func_0203a618(((UnkStruct_020346f0 *) this), p, func_02041324(((UnkStruct_020346f0 *) this)))) {
                    UnkStruct_0203041c *q = func_02007818(&mUnk_608) ? mUnk_608 : 0;
                    UnkStruct_0203041cE *o = (UnkStruct_0203041cE *) data_020f18c8;
                    o->vfunc_31(vfunc_13(), this, q);
                    func_020a5d28(data_020f4fb8, 0x2056);
                    func_02043bcc(func_02007818(&mUnk_608) ? mUnk_608 : 0, 0);
                    func_02007830((Unk02003260G *) &mUnk_608, 0);
                    func_02043a2c(((UnkStruct_020346f0 *) this));
                }
            }
            break;
    }
}
