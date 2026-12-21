#include "main/code_02092d04.h"
#include "main/code_02091280.h"
#include "main/code_0201a654.h"
#include "main/code_02004238.h"
#include "main/code_02004768.h"
#include "main/code_020346f0.h"
#include "main/code_0203041c.h"
#include "main/code_0202d20c.h"
#include "main/code_02058918.h"
#include "main/code_02090d04.h"
#include "main/code_020935ec.h"
#include "main/code_020950cc.h"
#include "main/code_020951d8.h"
#include "main/code_02007818.h"
#include "main/code_02002e6c.h"
#include "main/code_02005450.h"
#include "main/code_02006dbc.h"
#include "main/code_020147d4.h"
#include "main/code_02040018.h"
#include "main/code_02044bd4.h"
#include "main/code_0204efa8.h"
#include "main/code_02059db8.h"
#include "main/code_020701e4.h"
#include "main/code_02003e88.h"
#include "main/code_0204307c.h"
#include "main/code_020438f4.h"

#pragma thumb off

static inline int func_02092d04_inline(Unk02092d04I *p) {
    int r = 0;
    if (p != 0) {
        if (p->mUnk_1b != 0) {
            r = 1;
        }
    }
    return r;
}

// non-matching: size, frame: the frame is 468 bytes where 300; the object pointer is in r4 where r9; the flag is in r5
// where r4; 4 bytes smaller
void Unk02092d04::vfunc_43() {
    int r4 = mUnk_464 != 0;
    if (mUnk_4f3 == 0) {
        func_02093ec8(this);
    }
    func_020935ec(this);
    if (mUnk_50c == 1) {
        if ((mUnk_418 & 3) == 0) {
            func_02004388((UnkStruct_0200568c *) this);
            return;
        }
    }
    func_02004a24((UnkStruct_02007bc4 *) this);
    func_02004768((UnkStruct_02007bc4 *) this);
    if ((mUnk_418 & 0xe000) == 0) {
        func_02095264(&mUnk_520, this, r4);
    }
    if (mUnk_4f8 != 0) {
        func_020452a0(mUnk_4f8);
    }
    func_02093a2c(this);
    if (r4 != 0) {
        return;
    }
    switch (mUnk_50c) {
        case 0:
        case 6:
            break;
        case 1: {
            if (func_02092d04_inline(mUnk_494)) {
                int g;
                if (this == 0) {
                    g = 0;
                } else if (mUnk_464 != 0) {
                    g = 0;
                } else if (!func_02092d04_inline(mUnk_494)) {
                    g = 0;
                } else {
                    g = data_020f18c8->vfunc_66() == 0 ? 1 : 0;
                }
                if (g != 0) {
                    if (mUnk_4f4 == 0) {
                        if (func_020950cc(mUnk_2f8, mUnk_516) == 0) {
                            if (mUnk_518 != 0) {
                                mUnk_518 = mUnk_518 - 1;
                            } else {
                                func_02093e28(this);
                            }
                        }
                    }
                }
            }
            func_02093c1c(this);
            break;
        }
        case 2:
        case 3:
        case 4:
        case 5: {
            int c;
            Unk02095940B *p = mUnk_520.mUnk_00[1].mUnk_00;
            if (p == 0) {
                c = 1;
            } else if (mUnk_520.mUnk_00[1].mUnk_0a == -1) {
                c = 1;
                if (p->mUnk_00 != 2) {
                    if (p->mUnk_00 != 24) {
                        c = 0;
                    }
                }
            } else {
                c = 0;
            }
            if (c == 0) {
                break;
            }
            if (mUnk_51c->mUnk_10 != 0) {
                if (func_020020d4(&mUnk_2a8, mUnk_38) == 0) {
                    break;
                }
            }
            Unk02092d04 *r8 = 0;
            Unk02003260A *sl = 0;
            int r7 = 0;
            if (mUnk_51a != -1) {
                func_02093704(this, mUnk_51a);
            }
            if (mUnk_51c->mUnk_12 == 1) {
                if (!func_02092d04_inline(mUnk_494)) {
                    if (mUnk_510 != 0) {
                        mUnk_510->mUnk_04 = 5;
                    }
                }
                mUnk_418 = mUnk_418 | 4;
                if (func_02091160(this) != 0) {
                    Unk02092d04 *q = *mUnk_480;
                    while (q != 0) {
                        func_02091280(q);
                        q = q->mUnk_488;
                    }
                }
            } else if (mUnk_51c->mUnk_12 == 2) {
                Unk02040018R s;
                if (mUnk_510 != 0) {
                    mUnk_510->mUnk_04 = 6;
                    mUnk_510->mUnk_00 = mUnk_51c->mUnk_14;
                }
                mUnk_418 = mUnk_418 | 4;
                s.mUnk_00 = mUnk_51c->mUnk_14;
                Vec3 *v = vfunc_76();
                s.mUnk_04 = v->x;
                s.mUnk_08 = v->y;
                s.mUnk_0c = v->z;
                s.mUnk_04 = s.mUnk_04 + (mUnk_520.mUnk_48 << 9);
                s.mUnk_08 = s.mUnk_08 + (mUnk_520.mUnk_4a << 9);
                s.mUnk_0c = s.mUnk_0c + (mUnk_520.mUnk_4c << 9);
                s.mUnk_10 = mUnk_514;
                s.mUnk_12 = mUnk_516;
                Unk02003260A *t = func_020038b0(data_020f1884);
                r8 = (Unk02092d04 *) t;
                if (t != 0) {
                    r8 = (Unk02092d04 *) func_02094888(t, &s, mUnk_2f8);
                }
                if (mUnk_520.mUnk_1c != 0) {
                    func_02091548(r8, 1, mUnk_520.mUnk_1c);
                }
                mUnk_520.mUnk_1c = 0;
                func_02093704(r8, mUnk_51a);
            }
            Unk02059db8E *r5 = mUnk_2f8->mUnk_19e4;
            if (mUnk_51c->mUnk_18 != 0) {
                int i;
                if (mUnk_50c == 2) {
                    i = 0;
                } else if (mUnk_50c == 3) {
                    i = 1;
                } else if (mUnk_50c == 4) {
                    i = 2;
                } else if (mUnk_50c == 5) {
                    i = 3;
                } else {
                    i = 0;
                }
                if (mUnk_5e4[i].mUnk_00 != 0) {
                    r7 = mUnk_5e4[i].mUnk_00;
                }
                s16 r6 = mUnk_516;
                if ((mUnk_418 & 4) == 0) {
                    if (r5 != 0) {
                        if (mUnk_510 != 0) {
                            if (mUnk_510->mUnk_08 == -1) {
                                mUnk_510->mUnk_08 = func_02058e0c(r5);
                            }
                            r6 = mUnk_510->mUnk_08;
                        }
                    }
                }
                int skip = 0;
                if (mUnk_510 != 0) {
                    if (mUnk_510->mUnk_08 != -1) {
                        if (func_02058c70(r5, mUnk_510->mUnk_08) != 0) {
                            skip = 1;
                        }
                    }
                }
                if (!skip && r7 != 0) {
                    Vec3 w = *vfunc_76();
                    w.x = w.x + (mUnk_51c->mUnk_19 << 9);
                    w.y = w.y + (mUnk_51c->mUnk_1a << 9);
                    w.z = w.z + (mUnk_51c->mUnk_1b << 9);
                    Unk02040018S S;
                    S.mUnk_00 = r7;
                    S.mUnk_04 = 0;
                    S.mUnk_08 = 0;
                    S.mUnk_0c = w;
                    S.mUnk_18 = 0x3244;
                    S.mUnk_24 = mUnk_514;
                    S.mUnk_26 = r6;
                    S.mUnk_28 = 1;
                    S.mUnk_2a = 0;
                    S.mUnk_2c = 0;
                    sl = func_020038b0(data_020f1884);
                    if (sl != 0) {
                        sl = func_0202d20c(sl, &S, mUnk_2f8);
                    }
                    if (func_02092d04_inline(mUnk_494)) {
                        func_02043b2c((UnkStruct_020346f0 *) sl);
                    } else if (mUnk_5e4[i].mUnk_0a == 1) {
                        func_0204371c((UnkStruct_020346f0 *) sl, func_0205b688(mUnk_5e4[i].mUnk_08));
                    } else if (mUnk_5e4[i].mUnk_0a == 2) {
                        func_020436d4((UnkStruct_020346f0 *) sl, func_0205b688(mUnk_5e4[i].mUnk_08));
                    }
                    if (vfunc_23() != 0) {
                        if (mUnk_51c->mUnk_1f != 0) {
                            UnkStruct_020f18c8 *g = data_020f18c8;
                            Unk02092d04E e = g->vfunc_50(vfunc_76(), sl);
                            e.mUnk_00 = mUnk_51a;
                            if (e.mUnk_06 < 7) {
                                e.mUnk_30[e.mUnk_06].mUnk_00 = r7;
                                func_02007830(&e.mUnk_30[e.mUnk_06].mUnk_0c, sl);
                                e.mUnk_30[e.mUnk_06].mUnk_04 = sl->vfunc_138();
                                e.mUnk_30[e.mUnk_06].mUnk_08 = 0;
                                e.mUnk_06 = e.mUnk_06 + 1;
                            } else {
                                e.mUnk_30[0].mUnk_00 = r7;
                                func_02007830(&e.mUnk_30[0].mUnk_0c, sl);
                                e.mUnk_30[0].mUnk_04 = sl->vfunc_138();
                                e.mUnk_30[0].mUnk_08 = 0;
                            }
                            data_020f18c8->vfunc_53(&e);
                        }
                    }
                }
                Unk02040018G *r4 = (Unk02040018G *) (r8 != 0 ? (void *) r8 : (void *) sl);
                if (r4 != 0) {
                    if (r5 != 0) {
                        if ((mUnk_418 & 4) != 0) {
                            int r2 = func_02058cf0(r5, (Unk02003260A *) this);
                            if (r2 != -1) {
                                func_02058c0c(r5, (Unk02003260A *) r4, r2);
                            }
                            if (mUnk_478 != 0) {
                                r4->mUnk_478 = mUnk_478;
                            }
                        } else {
                            int r2 = -1;
                            if (mUnk_510 != 0) {
                                r2 = mUnk_510->mUnk_08;
                            }
                            if (r2 != -1) {
                                func_02058c0c(r5, (Unk02003260A *) r4, r2);
                            }
                        }
                    }
                }
            }
            if (vfunc_23() != 0) {
                data_020f18c8->vfunc_32(mUnk_51a, mUnk_51c->mUnk_04, this, r8, sl);
                if (mUnk_504 != 0) {
                    data_020f18c8->vfunc_33(mUnk_51a, mUnk_504);
                } else if (data_020f18b8 != 0) {
                    s32 r2 = func_0201a92c(data_020f18b4, this);
                    if (r2 != 0) {
                        data_020f18c8->vfunc_33(mUnk_51a, r2);
                    }
                }
            }
            mUnk_51a = -1;
            if (mUnk_51c->mUnk_12 == 0) {
                if (mUnk_490 != 0) {
                    func_02091574(this, mUnk_490->mUnk_16);
                } else if (mUnk_494 != 0) {
                    func_02091574(this, mUnk_494->mUnk_0e);
                }
                mUnk_4f2 = 0;
                mUnk_50c = 1;
            } else {
                mUnk_4f2 = 0;
                mUnk_50c = 6;
            }
            break;
        }
    }
}
