#include "main/code_020925bc.h"
#include "main/code_02091280.h"
#include "main/code_020346f0.h"
#include "main/code_02007010.h"
#include "main/code_02006fc8.h"
#include "main/code_020071f8.h"
#include "main/code_02007484.h"
#include "main/code_02044b28.h"
#include "main/code_02045384.h"
#include "main/code_02045564.h"
#include "main/code_020b11c4.h"
#include "fixed_vector_math.h"
#include "main/code_01ff8000.h"
#include "main/code_020020d4.h"
#include "main/code_02064a28.h"
#include "main/code_020654c4.h"
#include "main/code_02065610.h"
#include "main/code_02048acc.h"
#include "main/code_02003260.h"
#include "main/code_020935ec.h"
#include "main/code_020651f8.h"
#include "main/code_02002398.h"
#include "main/code_0200568c.h"
#include "itcm/code_01ffe930.h"
#include "main/code_020951d8.h"

#pragma thumb off

static inline int func_02092a58_inline(s32 a) {
    if (a == 3 || a == 4 || a == 5 || a == 6 || a == 7 || a == 19 || a == 21 || a == 27 || a == 25 || a == 24 ||
        a == 30 || a == 28) {
        return 1;
    }
    return 0;
}

void func_02092c24(Unk02092d04 *a) {
    Unk0206549cB *l;
    Unk0206549c *p;
    Unk02092d04 *z;
    if ((a->mUnk_418 & 3) == 0) {
        return;
    }
    if (a->mUnk_4f1 == 0) {
        return;
    }
    l = &data_020f44bc->mUnk_6f2c->mUnk_798;
    if (l == 0) {
        return;
    }
    z = 0;
    for (p = l->mUnk_00; p != 0; p = func_020655d8(p)) {
        if ((p->mUnk_44 & 1) != 0) {
            if ((p->mUnk_45 & 8) != 0) {
                if (((func_02007818(&p->mUnk_2c) != 0) ? ((Unk02092d04 *) p->mUnk_2c.mUnk_00) : (z)) != a) {
                    func_02064e58((CollCommon *) ((u8 *) a + 0x2b8));
                    if (func_01ffea60(p, &a->CollCommon::mUnk_08) != 0) {
                        func_02065610(p, (UnkStruct_02007bc4 *) a);
                        a->func_020024ac(p);
                    }
                }
            }
        }
    }
}

void Unk02092d04::func_020045d4() {
    if (mUnk_494 != 0 && mUnk_494->mUnk_14 != 0 && mUnk_50c == 1 && func_020043d8((UnkStruct_020346f0 *) this) == 0) {
        return;
    }
    if (mUnk_650[mUnk_3f8] == 0) {
        return;
    }
    Character::func_020045d4();
    if (mUnk_5c0 != 0 && (mUnk_418 & 0x400) != 0) {
        func_01ff8b04(mUnk_5c0);
    }
    if (mUnk_4f8 != 0) {
        func_02045590((Unk02044b58 *) mUnk_4f8, 0);
    }
    func_02093818(this);
    if (func_02092a58_inline(mUnk_500) != 0) {
        if (func_020020d4(&mUnk_2a0, mUnk_30) != 0) {
            mUnk_2a0.mUnk_0f |= 1;
        }
        if (func_02091910(this) == 0) {
            return;
        }
        if (mUnk_500 == 27) {
            func_02091574(this, 23);
        } else if (mUnk_500 == 24) {
            func_02091574(this, 26);
        } else if (mUnk_500 == 30) {
            func_02091574(this, 23);
        } else if (mUnk_500 == 28) {
            func_02091574(this, 29);
        } else {
            func_020918e4(this, 1);
        }
    } else {
        if ((u32) (mUnk_500 - 8) > 1) {
            return;
        }
        mUnk_2a0.mUnk_0f |= 1;
        func_020918e4(this, 1);
    }
}

// non-matching: frame, regs, order: push at +0x0: {r4, r5, r6, r7, lr} vs {r4, r5, r6, r7, r8, lr}; sub sp at +0x4: #28
// vs #24; at +0x5c: ldrh #136 then ldrh #12 vs ldrh #12 then ldrh #136; 117 words differ (first +0x0)
void Unk02092d04::func_0200455c() {
    s32 t;
    s32 i;
    Vec3 w;
    if (func_020043d8((UnkStruct_020346f0 *) this) == 0) {
        func_0200702c((Billboard *) ((u8 *) this + 8), vfunc_08());
        return;
    }
    if ((mUnk_418 & 0xe000) == 0) {
        if (mUnk_498 != 0) {
            u16 c1;
            u16 c2;
            s32 r;
            s32 g;
            s32 b;
            u16 c3;
            u16 c4;
            u8 c5;
            u32 x;
            u32 y;
            u32 z;
            s32 p;
            s16 v;
            c1 = mUnk_40c;
            c2 = mUnk_520.mUnk_68.mUnk_00;
            r = (c1 & 31) + (c2 & 31);
            g = ((c1 & 0x3e0) >> 5) + ((c2 & 0x3e0) >> 5);
            b = ((c1 & 0x7c00) >> 10) + ((c2 & 0x7c00) >> 10);
            if (r > 31) {
                r = 31;
            }
            if (g > 31) {
                g = 31;
            }
            if (b > 31) {
                b = 31;
            }
            c3 = r | (g << 5) | (b << 10);
            Billboard::mUnk_8c.mUnk_0e = c3;
            mUnk_84 |= 0x100;
            if (mUnk_5c0 != 0) {
                mUnk_5c0->mUnk_8c.mUnk_0e = c3;
                mUnk_5c0->mUnk_84 |= 0x100;
            }
            c1 = mUnk_40e;
            c2 = mUnk_520.mUnk_54.mUnk_00;
            func_020b11e8((c1 & 31) * (c2 & 31), 31);
            p = ((c1 & 0x3e0) >> 5) * ((c2 & 0x3e0) >> 5);
            x = func_020b11c4();
            func_020b11e8(p, 31);
            p = ((c1 & 0x7c00) >> 10) * ((c2 & 0x7c00) >> 10);
            y = func_020b11c4();
            z = FX_DivS32(p, 31);
            x |= y << 5;
            c4 = (z << 10) | x;
            func_02006fc8((Billboard *) ((u8 *) this + 8), c4);
            if (mUnk_5c0 != 0) {
                func_02006fc8(mUnk_5c0, c4);
            }
            c3 = mUnk_410;
            c5 = mUnk_412;
            Billboard::mUnk_8c.mUnk_10 = c3;
            Billboard::mUnk_8c.mUnk_0c = c5;
            mUnk_84 |= 0x100;
            if (mUnk_5c0 != 0) {
                mUnk_5c0->mUnk_8c.mUnk_10 = c3;
                mUnk_5c0->mUnk_8c.mUnk_0c = c5;
                mUnk_5c0->mUnk_84 |= 0x100;
            }
            mUnk_41f = (((mUnk_520.mUnk_7c << 8) / 30) * mUnk_498->mUnk_0c) >> 8;
            v = mUnk_520.mUnk_8c;
            if (v == 0) {
                mUnk_84 &= ~2;
            } else {
                mUnk_84 |= 2;
                mUnk_82 = v;
            }
            w = *vfunc_08();
            w.x += mUnk_498->mUnk_08 << 9;
            w.z -= mUnk_498->mUnk_0a << 9;
            w.x += mUnk_5b8;
            w.z += mUnk_5bc;
            w.x += mUnk_520.mUnk_48 << 9;
            w.y += (mUnk_520.mUnk_4a - v) << 9;
            func_0200702c((Billboard *) ((u8 *) this + 8), &w);
            if (mUnk_5c0 != 0) {
                func_0200702c(mUnk_5c0, &w);
            }
            t = mUnk_41f;
            if (mUnk_4f8 != 0) {
                if (func_02094288(this, vfunc_08()) != 0) {
                    t = 0;
                }
            }
            if (t > 0) {
                func_020071f8((Billboard *) ((u8 *) this + 8), 0, 0, 3, 1, t, 0);
                if (mUnk_5c0 != 0) {
                    func_020071f8(mUnk_5c0, 0, 0, 3, 1, t, 0);
                }
                if (mUnk_498->mUnk_0d == 0) {
                    func_02007484((Billboard *) ((u8 *) this + 8), w.z, 3);
                    if (mUnk_5c0 != 0) {
                        func_02007484(mUnk_5c0, w.z, 3);
                    }
                } else if (mUnk_498->mUnk_0d == 1) {
                    func_02007484((Billboard *) ((u8 *) this + 8), w.z - 0x1f4000, 3);
                    if (mUnk_5c0 != 0) {
                        func_02007484(mUnk_5c0, w.z - 0x1f4000, 3);
                    }
                } else if (mUnk_498->mUnk_0d == 2) {
                    func_02007484((Billboard *) ((u8 *) this + 8), w.z + 0x1f4000, 3);
                    if (mUnk_5c0 != 0) {
                        func_02007484(mUnk_5c0, w.z + 0x1f4000, 3);
                    }
                }
            }
            if (mUnk_4f8 != 0) {
                for (i = 0; i < mUnk_4f8->mUnk_00->mUnk_00; i++) {
                    Vec3 *e = func_02044b28(mUnk_4f8, i);
                    if (e != 0) {
                        s32 f = func_02094288(this, e);
                        if (mUnk_4f8->mUnk_00 != 0 && i <= mUnk_4f8->mUnk_00->mUnk_00) {
                            Billboard *h = mUnk_4f8->mUnk_214[i].mUnk_00;
                            if (f != 0) {
                                h->mUnk_84 |= 1;
                            } else {
                                h->mUnk_84 &= ~1;
                            }
                        }
                    }
                }
                func_02045384(mUnk_4f8);
            }
        }
        func_020951d8(&mUnk_520, 0);
    } else {
        func_020951d8(&mUnk_520, 1);
    }
}
