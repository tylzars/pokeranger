#include "main/code_02049e1c.h"
#include "main/code_0201950c.h"
#include "main/code_0201a000.h"
#include "main/code_0201e000.h"
#include "main/code_02007bc4.h"
#include "main/code_02017000.h"
#include "main/code_02017b34.h"
#include "main/code_02019000.h"
#include "main/code_02020000.h"
#include "main/code_02028000.h"
#include "main/code_02042000.h"
#include "main/code_02043000.h"
#include "main/code_02048000.h"
#include "main/code_02049000.h"
#include "main/code_0204a000.h"
#include "main/code_0204c000.h"
#include "main/code_0204d000.h"
#include "main/code_0204e000.h"
#include "main/code_0204f000.h"
#include "main/code_02050000.h"
#include "main/code_02053000.h"
#include "main/code_0205f000.h"
#include "main/code_02070000.h"
#include "main/code_020707e8.h"
#include "main/code_020201f0.h"
#include "main/code_020202dc.h"
#include "main/code_020a5000.h"
#include "main/code_020a5c54.h"
#include "main/code_02027124.h"
#include "main/code_0204e954.h"
#include "main/code_02007818.h"
#include "main/code_020147d4.h"
#include "main/code_0201a5c8.h"
#include "main/code_0201b854.h"
#include "main/code_02022808.h"
#include "main/code_0204efa8.h"
#include "main/code_0206facc.h"
#include "main/code_02092d04.h"
#include "main/code_0209b1a4.h"
#include "main/code_0207018c.h"
#include "main/code_020a5df4.h"
#include "main/code_02028da8.h"
#include "main/code_020a2fb4.h"
#include "main/code_02001afc.h"
#include "main/code_02019218.h"
#include "main/code_0201f8d4.h"
#include "main/code_0201a2f0.h"
#include "main/code_0204f568.h"
#include "main/code_020701e4.h"

#pragma thumb off

static inline Unk020194b0 *func_0204ac68_inline(s16 a) {
    return data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a];
}

// non-matching: regs, order: the loop locals in r7/r8/r9 vs r9/r7/r8 (+0x1750 to +0x201c); 52 words differ (first
// +0x1068)
int UnkStruct_02049e1c::func_0204ac68() {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 j;
    s32 k;
    s32 l;
    s32 m;
    UnkStruct_020346f0 *p;
    UnkStruct_020346f0 *q;
    UnkStruct_020346f0 *r;
    Unk020f4724B *o;
    Unk020f18acB *g;
    Unk020194b0 *x;
    UnkStruct_020519cc::vfunc_2();
    o = data_020f4724->mUnk_09c;
    if (o == 0) {
        b = -1;
    } else {
        b = o->vfunc_19();
    }
    if (b == 8) {
        mUnk_1b05 = 1;
    }
    if (mUnk_1afc != 0) {
        mUnk_1ba0++;
        func_0204a894(this, 0);
    }
    a = 0;
    if (mUnk_1a31 == 0) {
        if (func_02020414(data_020f18c8) != 0) {
            if (mUnk_1b04 != 0) {
                if (vfunc_39() > 0) {
                    a = 1;
                }
                mUnk_1b04 = 0;
                mUnk_1b05 = 0;
            }
        }
    }
    f = mUnk_1ba4;
    switch (mUnk_1aec) {
        case 0:
            mUnk_1b01 = 0;
            break;
        case 1:
            a = 0;
            mUnk_1b01 = 0;
            if (func_02020278((UnkStruct_02074ad4 *) data_020f18c8) != 0) {
                data_020f1908 = 1;
                data_020f1904 = 1;
                func_020202dc(data_020f18c8, 10);
                func_0204d010(this);
                mUnk_1ba4 = 0;
                a = 1;
            }
            if (a != 0) {
                mUnk_1b2f = 0;
                func_02049ba0(this);
                func_0204cd5c(this);
                if (mUnk_1b74 != 0) {
                    func_0204dbd8(this);
                    mUnk_1aec = 15;
                } else if (mUnk_1b75 != 0) {
                    func_0204dab4(this);
                    mUnk_1aec = 16;
                } else if (mUnk_1b76 != 0) {
                    func_0204d968(this);
                    mUnk_1aec = 17;
                } else if (mUnk_1b77 != 0) {
                    func_0204d7cc(this);
                    mUnk_1aec = 20;
                } else {
                    func_020707e8((Unk020707e8 *) data_020f4724);
                    if (vfunc_39() > 0) {
                        vfunc_52(0);
                    }
                    vfunc_54(0);
                    mUnk_1aec = 2;
                }
            }
            break;
        case 2:
            mUnk_1b01 = 1;
            if (vfunc_39() > 0) {
                vfunc_52(0);
            }
            vfunc_54(0);
            if (func_02049090(this) != 0) {
                mUnk_1ba2 = 0;
                mUnk_1aec = 8;
            } else if (mUnk_1afe != 0) {
                mUnk_1aec = 29;
            } else if (mUnk_1b78 != 0) {
                func_0204d780(this);
                mUnk_1aec = 21;
            } else if (mUnk_1b79 != 0) {
                func_0204d618(this);
                mUnk_1aec = 22;
            } else if (a != 0) {
                mUnk_1ba8 = 0;
                mUnk_1ba2 = 10;
                func_020707c8(data_020f4724);
                func_02020214(data_020f18c8, 10);
                func_0204cff8(this);
                mUnk_1a1c = 2;
                mUnk_1a20 = 10;
                ((Unk02049e1cE *) mUnk_1b38)->vfunc_2(29);
                func_0204d8e0(this);
                mUnk_1aec = 3;
            } else if (func_020490f4(this) != 0) {
                vfunc_52(1);
                vfunc_54(1);
                mUnk_1ba2 = 0;
                mUnk_1aec = 9;
            } else if (mUnk_1b06 != 0) {
                vfunc_35();
                mUnk_1b06 = 0;
            }
            func_0204dda8(this);
            break;
        case 3:
            mUnk_1b01 = 0;
            if (func_02020278((UnkStruct_02074ad4 *) data_020f18c8) != 0) {
                func_020a5f58(data_020f4fb4, 0);
                data_020f1908 = 1;
                data_020f1904 = 0;
                mUnk_1ba4 = 0x60000;
                vfunc_52(1);
                vfunc_54(1);
                vfunc_56(0);
                func_02049bf4(this);
                func_0204d8e0(this);
                func_020202dc(data_020f18c8, 10);
                func_0204d010(this);
                mUnk_1b2f = 1;
                func_0204ea7c(this);
                mUnk_1aec = 4;
            }
            break;
        case 4:
            mUnk_1b01 = 0;
            func_0204d3f4(this);
            if (mUnk_1afe != 0 || mUnk_1b06 != 0 || func_02049090(this) != 0) {
                vfunc_22();
            }
        L_case4:
            if (a != 0) {
                mUnk_1ba8 = 0;
                mUnk_1ba2 = 10;
                func_02020214(data_020f18c8, 10);
                func_0204cff8(this);
                mUnk_1a1c = 1;
                mUnk_1a20 = 10;
                ((Unk02049e1cE *) mUnk_1b38)->vfunc_2(31);
                if (mUnk_1cb0 != -1) {
                    if (mUnk_1cbc[mUnk_1cb0].mUnk_00 != 0) {
                        mUnk_1cbc[mUnk_1cb0].mUnk_00->mUnk_418 &= ~0x200;
                    }
                }
                func_0204eb6c(this);
                mUnk_1aec = 1;
            }
            break;
        case 7:
            mUnk_1b01 = 0;
            if (func_02007818(&mUnk_1ca8) != 0) {
                p = (UnkStruct_020346f0 *) ((Unk02003260G *) &mUnk_1ca8)->mUnk_00;
            } else {
                p = 0;
            }
            if (p == 0 || func_02042ea4(p) != 0) {
                mUnk_1ba2 = mUnk_1ba2 - 1;
                if (mUnk_1ba2 < 0) {
                    data_020f4fb8->mUnk_150 = 0;
                    mUnk_1ba8 = 0;
                    mUnk_1ba2 = 10;
                    func_02020214(data_020f18c8, 10);
                    func_0204cff8(this);
                    mUnk_1a1c = 1;
                    mUnk_1a20 = 10;
                    func_0204eb6c(this);
                    mUnk_1aec = 1;
                }
            }
            break;
        case 5:
            mUnk_1b01 = 0;
            o = data_020f4724->mUnk_09c;
            if (o == 0) {
                b = -1;
            } else {
                b = o->vfunc_19();
            }
            if (a != 0) {
                if (data_020f4724->mUnk_09c != 0) {
                    data_020f4724->mUnk_09c->vfunc_11(15);
                }
                func_0204eb6c(this);
                goto L_case4;
            }
            if (b == 0) {
                mUnk_1aec = 6;
            } else if (mUnk_1afe != 0 || func_02049090(this) != 0) {
                if (data_020f4724->mUnk_09c != 0) {
                    data_020f4724->mUnk_09c->vfunc_11(15);
                }
                func_0204eb6c(this);
                mUnk_1aec = 4;
            }
            break;
        case 6:
            mUnk_1b01 = 0;
            if (func_020708b0(data_020f4724) == 0) {
                q = mUnk_1cbc[mUnk_1cb0].mUnk_00;
                data_020f4fb8->mUnk_150 = 1;
                func_02007830((Unk02003260G *) &mUnk_1ca8, (Unk02003260A *) q);
                q->mUnk_418 &= ~0x200;
                data_020f18c8->vfunc_77(mUnk_1af0, q, mUnk_1cbc[mUnk_1cb0].mUnk_10 != -1 ? 1 : 2);
                func_02042eb8(q);
                if (mUnk_1cbc[mUnk_1cb0].mUnk_12 == 0) {
                    mUnk_1cbc[mUnk_1cb0].mUnk_00 = 0;
                }
                vfunc_52(1);
                mUnk_1cb4 = q->vfunc_33();
                if (mUnk_1cb4 != 0) {
                    func_0201a2f0(data_020f18b0, 0x21000000, mUnk_1cb4, 1);
                }
                if (mUnk_1cbc[mUnk_1cb0].mUnk_12 != 0) {
                    mUnk_1b74 = 1;
                } else if (mUnk_1cb4 == 11) {
                    mUnk_1b75 = 1;
                } else if (mUnk_1cb4 == 14) {
                    mUnk_1b77 = 1;
                } else if (mUnk_1cb4 == 16) {
                    c = q->vfunc_34();
                    d = q->vfunc_35();
                    func_020273bc((Unk02022808 *) mUnk_19e8, mUnk_1cb4, c, d);
                    mUnk_1b76 = 1;
                } else {
                    c = q->vfunc_34();
                    d = q->vfunc_35();
                    func_020273bc((Unk02022808 *) mUnk_19e8, mUnk_1cb4, c, d);
                }
                mUnk_1ba2 = 40;
                mUnk_1aec = 7;
            }
            break;
        case 15:
            mUnk_1b01 = 0;
            if (func_020434f8((UnkStruct_020346f0 *) mUnk_1b70) != 0) {
                mUnk_1b74 = 0;
                if (mUnk_1b70 != 0) {
                    mUnk_1b70->vfunc_1();
                }
                mUnk_1b70 = 0;
                func_0204dd20(this);
                func_020707e8((Unk020707e8 *) data_020f4724);
                if (vfunc_39() > 0) {
                    vfunc_52(0);
                }
                vfunc_54(0);
                func_020494d0(this);
                mUnk_1aec = 2;
            }
            break;
        case 16:
            mUnk_1b01 = 0;
            if (func_02043490((UnkStruct_020346f0 *) mUnk_1b70) != 0) {
                mUnk_1b75 = 0;
                if (mUnk_1b70 != 0) {
                    mUnk_1b70->vfunc_1();
                }
                mUnk_1b70 = 0;
                func_020707e8((Unk020707e8 *) data_020f4724);
                if (vfunc_39() > 0) {
                    vfunc_52(0);
                }
                vfunc_54(0);
                func_020494d0(this);
                mUnk_1aec = 2;
            }
            break;
        case 17:
            mUnk_1b01 = 0;
            if (func_02043460((UnkStruct_020346f0 *) mUnk_1b70) != 0) {
                c = mUnk_1b70->vfunc_12();
                func_0204eb14(this, 0xd60017, c, mUnk_1b82, mUnk_1b84);
                if (mUnk_1b70 != 0) {
                    mUnk_1b70->vfunc_1();
                }
                mUnk_1b70 = 0;
                mUnk_1aec = 18;
            }
            break;
        case 18:
            mUnk_1b01 = 0;
            if (func_0204eb40(this) == 0) {
                func_0204eb6c(this);
                mUnk_1b76 = 0;
                func_020707e8((Unk020707e8 *) data_020f4724);
                if (vfunc_39() > 0) {
                    vfunc_52(0);
                }
                vfunc_54(0);
                func_020494d0(this);
                mUnk_1aec = 2;
            }
            break;
        case 20:
            mUnk_1b01 = 0;
            if (func_02043430((UnkStruct_020346f0 *) mUnk_1b70) != 0) {
                mUnk_1b77 = 0;
                if (mUnk_1b70 != 0) {
                    mUnk_1b70->vfunc_1();
                }
                mUnk_1b70 = 0;
                func_020707e8((Unk020707e8 *) data_020f4724);
                if (vfunc_39() > 0) {
                    vfunc_52(0);
                }
                vfunc_54(0);
                func_020494d0(this);
                mUnk_1aec = 2;
            }
            break;
        case 21:
            a = 0;
            mUnk_1b01 = 0;
            if (mUnk_1ba2 < 120) {
                mUnk_1ba2 = mUnk_1ba2 + 1;
                if (mUnk_1ba2 == 30) {
                    func_0204d6e0(this);
                }
            } else {
                for (s32 i = 0; i < 8; i++) {
                    if (func_02007818(&mUnk_1bc8[i]) != 0) {
                        if (func_02007818(&mUnk_1bc8[i]) != 0) {
                            p = (UnkStruct_020346f0 *) mUnk_1bc8[i].mUnk_00.mUnk_00;
                        } else {
                            p = 0;
                        }
                        if (p != 0) {
                            if ((p->mUnk_418 & 0x10) != 0) {
                                if (p->mUnk_636 == 0) {
                                    if (p->vfunc_36() == 0) {
                                        if (p->vfunc_30() == 0) {
                                            p->vfunc_29();
                                        }
                                    }
                                }
                            }
                        }
                        a = 1;
                        break;
                    }
                }
                if (a == 0) {
                    func_0204d690(this);
                    mUnk_1aec = 2;
                }
            }
            break;
        case 22:
            mUnk_1b01 = 0;
            if (mUnk_1ba2 < 60) {
                mUnk_1ba2 = mUnk_1ba2 + 1;
            } else if (mUnk_1ba2 == 60) {
                func_0204eac0(this, 0xda0019, 0);
                mUnk_1ba2 = mUnk_1ba2 + 1;
            } else {
                if (func_0204eb40(this) == 0) {
                    func_0204eb6c(this);
                    func_0204d5e0(this);
                    mUnk_1aec = 29;
                }
            }
            break;
        case 8:
            if (mUnk_1ba2 == 0) {
                vfunc_79();
                data_020f1878->mUnk_54.mUnk_01 = 1;
                func_0204a894(this, 1);
                vfunc_26(0);
                vfunc_52(1);
                vfunc_54(1);
                if (vfunc_59() > 0) {
                    data_020f18c8->vfunc_84(0x91001, 0);
                    mUnk_1ba2 = 1;
                } else {
                    mUnk_1ba2 = 0;
                    data_020f18c8->vfunc_85(10);
                    mUnk_1aec = 29;
                }
            } else if (mUnk_1ba2 == 1) {
                if (func_0201e4b4(&data_020f18c8->mUnk_08) == 0) {
                    c = func_020490f4(this);
                    if (mUnk_1a2b == 0) {
                        if (mUnk_1b9c != 0) {
                            func_0204eb14(this, mUnk_1b9c, 0, mUnk_1b98, 0);
                        } else if (mUnk_1b98 != 0) {
                            if (func_0201979c(func_0204ac68_inline(mUnk_1af0)) == 0) {
                                func_0204eb14(this, 0x12e0014, 0, mUnk_1b98, 0);
                            } else {
                                func_0204eb14(this, 0x12e000a, 0, mUnk_1b98, 0);
                            }
                        }
                    }
                    if (c != 0) {
                        mUnk_1ba2 = 2;
                    } else {
                        mUnk_1ba2 = 3;
                    }
                }
            } else {
                if (func_0201e4b4(&data_020f18c8->mUnk_08) == 0) {
                    data_020f18c8->vfunc_84(0x2c102c, 600);
                }
                if (func_0204eb40(this) == 0) {
                    func_0204eb6c(this);
                    if (mUnk_1ba2 == 2) {
                        vfunc_52(1);
                        vfunc_54(1);
                        mUnk_1ba2 = 0;
                        mUnk_1aec = 9;
                    } else {
                        mUnk_1ba2 = 0;
                        mUnk_1aec = 29;
                    }
                }
            }
            break;
        case 9:
            mUnk_1b01 = 0;
            vfunc_79();
            data_020f1878->mUnk_54.mUnk_01 = 1;
            func_0204a894(this, 1);
            if (mUnk_1ba2 == 0) {
                mUnk_1a1c = 2;
                mUnk_1a20 = 45;
            }
            mUnk_1ba2 = mUnk_1ba2 + 1;
            if (mUnk_1ba2 > 60) {
                mUnk_1ba2 = 0;
                mUnk_1aec = 10;
            }
            break;
        case 10:
            mUnk_1b01 = 0;
            if (mUnk_1ba2 == 0) {
                Unk020f18acB *h;
                e = func_0204ac68_inline(mUnk_1af0)->mUnk_9da;
                if (e < 1) {
                    e = 1;
                } else if (e > data_020f18ac->mUnk_743c) {
                    e = data_020f18ac->mUnk_743c;
                }
                h = data_020f18ac->mUnk_7438 + e - 1;
                g = func_02019664(func_0204ac68_inline(mUnk_1af0));
                j = g->mUnk_02 - h->mUnk_02;
                k = g->mUnk_08 - h->mUnk_08;
                mUnk_1b94 = data_020f18c8->vfunc_86();
                data_020f18c8->vfunc_84(0x38103d, 0);
                func_0204eb14(this, 0x12e000b, 0, j, k);
                mUnk_1ba2 = 1;
            } else {
                if (func_0201e4b4(&data_020f18c8->mUnk_08) == 0) {
                    data_020f18c8->vfunc_84(0x2c102c, 600);
                }
                if (func_0204eb40(this) == 0) {
                    func_0204eb6c(this);
                    mUnk_1ba2 = 0;
                    mUnk_1aec = 11;
                }
            }
            break;
        case 11:
            mUnk_1b01 = 0;
            if (func_0201e4b4(&data_020f18c8->mUnk_08) == 0) {
                data_020f18c8->vfunc_84(0x2c102c, 600);
            }
            if (mUnk_1ba2 == 0) {
                func_02070878(data_020f4724, func_02019664(func_0204ac68_inline(mUnk_1af0))->mUnk_02);
                mUnk_1ba2 = 1;
            } else if (mUnk_1ba2 < 60) {
                mUnk_1ba2 = mUnk_1ba2 + 1;
            } else if (mUnk_1ba2 == 60) {
                data_020f18c8->vfunc_108(mUnk_1af0, data_020f4724->mUnk_0b4.mUnk_104, 0);
                mUnk_1ba2 = 100;
            } else if (mUnk_1ba2 == 100) {
                if (data_020f18c8->vfunc_109(mUnk_1af0) != 0) {
                    mUnk_1ba2 = 0;
                    mUnk_1aec = 14;
                }
            }
            break;
        case 14:
            mUnk_1b01 = 0;
            g = func_02019664(func_0204ac68_inline(mUnk_1af0));
            x = func_0204ac68_inline(mUnk_1af0);
            x->mUnk_9da = g->mUnk_00;
            func_02019550(x);
            func_02019520(x);
            func_02019920(func_0204ac68_inline(mUnk_1af0), data_020f4724->mUnk_204);
            if (vfunc_24() != 0) {
                mUnk_1ba2 = 0;
                mUnk_1aec = 29;
            } else {
                func_0204a894(this, 0);
                u8 *x = &data_020f1878->mUnk_54.mUnk_00;
                *x = 0;
                x[1] = *x;
                mUnk_1a1c = 1;
                mUnk_1a20 = 45;
                data_020f18c8->vfunc_84(mUnk_1b94, 120);
                mUnk_1ba2 = 0;
                mUnk_1aec = 2;
            }
            break;
        case 24:
            mUnk_1b2f = 1;
            mUnk_1ba4 = 0x60000;
            if (mUnk_1b22 != 0) {
                mUnk_1b22 = mUnk_1b22 - 1;
            } else if (func_02020414(data_020f18c8) != 0) {
                func_02048d0c(this);
                func_02070aac(data_020f4724, 7, 128, 96, 0);
                func_0204eb6c(this);
                func_0204eae8(this, 0x12e0005, 0, func_0204f568(mUnk_1af0), 0);
                mUnk_1aec = 23;
            }
            break;
        case 23:
            mUnk_1ba4 = 0x60000;
            o = data_020f4724->mUnk_09c;
            if (o == 0) {
                b = -1;
            } else {
                b = o->vfunc_19();
            }
            if (b == 0) {
                func_0204eb6c(this);
                mUnk_1b22 = 2;
                mUnk_1aec = 26;
            } else if (b == 1) {
                c = func_0204f568(mUnk_1af0);
                s32 i = mUnk_1cb8 - 1;
                while (c > 0) {
                    if (mUnk_1cbc[i].mUnk_00 != 0) {
                        if (func_020177fc(&data_020f18ac->mUnk_60dc[mUnk_1af0], mUnk_1cbc[i].mUnk_10) != 0) {
                            c = c - 1;
                            mUnk_1cbc[i].mUnk_00->mUnk_418 |= 0x200;
                        }
                    }
                    i = i - 1;
                }
                func_0204eb6c(this);
                mUnk_1b22 = 2;
                mUnk_1aec = 27;
            }
            break;
        case 26:
            mUnk_1b2f = 1;
            mUnk_1ba4 = 0x60000;
            if (mUnk_1b22 != 0) {
                mUnk_1b22 = mUnk_1b22 - 1;
            } else if (func_02020414(data_020f18c8) != 0) {
                if (func_020708b0(data_020f4724) == 0) {
                    func_02048ca8(this);
                    func_0204eb6c(this);
                    func_0204ea98(this, 0x12e0004, 0);
                    mUnk_1af8 = 0;
                    func_0204ea7c(this);
                    mUnk_1aec = 25;
                }
            }
            break;
        case 25:
            mUnk_1b05 = 0;
            if (mUnk_1af8 != 0) {
                if (mUnk_1af8 == 200) {
                    func_0204eb6c(this);
                    func_0204ea98(this, 0x12e0002, mUnk_1af4);
                }
                mUnk_1af8 = mUnk_1af8 - 1;
                if (mUnk_1af8 == 0) {
                    func_0204eb6c(this);
                    func_0204ea98(this, 0x12e0004, 0);
                }
            }
            if (func_0204ccfc(this) > 0) {
                if (mUnk_1afa == 0) {
                    if (data_020f4724->mUnk_09c != 0) {
                        data_020f4724->mUnk_09c->vfunc_10(13);
                    }
                    mUnk_1afa = 1;
                }
            } else if (mUnk_1afa != 0) {
                if (data_020f4724->mUnk_09c != 0) {
                    data_020f4724->mUnk_09c->vfunc_11(13);
                }
                mUnk_1afa = 0;
            }
            mUnk_1ba4 = 0x60000;
            o = data_020f4724->mUnk_09c;
            if (o == 0) {
                b = -1;
            } else {
                b = o->vfunc_19();
            }
            if (b == 6 && func_0204ccfc(this) > 0) {
                func_0204eb6c(this);
                if (func_0204ccfc(this) <= 0) {
                    mUnk_1aec = 26;
                } else {
                    mUnk_1b22 = 60;
                    mUnk_1aec = 27;
                }
            } else if (b == 8) {
                func_0204eb6c(this);
                if (func_0204f568(mUnk_1af0) > 0) {
                    mUnk_1b22 = 2;
                    mUnk_1aec = 24;
                } else {
                    if (data_020f4724->mUnk_09c != 0) {
                        data_020f4724->mUnk_09c->vfunc_11(12);
                    }
                    if (data_020f4724->mUnk_09c != 0) {
                        data_020f4724->mUnk_09c->vfunc_11(13);
                    }
                    mUnk_1afa = 0;
                    mUnk_1aec = 29;
                }
            }
            break;
        case 27:
            if (mUnk_1b22 != 0) {
                mUnk_1b22 = mUnk_1b22 - 1;
            } else if (func_020708b0(data_020f4724) == 0) {
                if (data_020f4724->mUnk_09c != 0) {
                    data_020f4724->mUnk_09c->vfunc_11(12);
                }
                if (data_020f4724->mUnk_09c != 0) {
                    data_020f4724->mUnk_09c->vfunc_11(13);
                }
                mUnk_1afa = 0;
                q = 0;
                for (s32 i = 0; i < mUnk_1cb8; i++) {
                    p = mUnk_1cbc[i].mUnk_00;
                    if (p != 0) {
                        if ((p->mUnk_418 & 0x3e0) != 0) {
                            if (q == 0) {
                                q = p;
                            } else {
                                q = 0;
                                break;
                            }
                        }
                    }
                }
                for (s32 i = 0; i < mUnk_1cb8; i++) {
                    if (mUnk_1cbc[i].mUnk_00 != 0) {
                        if ((*(const u32 *) &mUnk_1cbc[i].mUnk_00->mUnk_418 & 0x3e0) != 0) {
                            mUnk_1cbc[i].mUnk_00->mUnk_418 &= ~0x200;
                            mUnk_1cbc[i].mUnk_00->vfunc_28();
                            mUnk_1cbc[i].mUnk_14 = 0;
                        }
                    }
                }
                func_0204eb6c(this);
                if (q != 0) {
                    func_0204ea98(this, 0x12e0006, q->vfunc_12());
                } else {
                    func_0204ea98(this, 0x12e0007, 0);
                }
                mUnk_1aec = 28;
            }
            break;
        case 28:
            a = 0;
            for (s32 i = 0; i < mUnk_1cb8; i++) {
                if (mUnk_1cbc[i].mUnk_00 != 0) {
                    if (mUnk_1cbc[i].mUnk_14 == 0) {
                        if (mUnk_1cbc[i].mUnk_00->vfunc_30() == 0) {
                            a = 1;
                            break;
                        }
                    }
                }
            }
            if (a == 0) {
                for (s32 i = 0; i < mUnk_1cb8; i++) {
                    if (mUnk_1cbc[i].mUnk_00 != 0) {
                        if (mUnk_1cbc[i].mUnk_14 == 0) {
                            UnkStruct_02007bc4 *t;
                            j = mUnk_1cbc[i].mUnk_10;
                            t = func_02017b74(&data_020f18ac->mUnk_60dc[mUnk_1af0], j);
                            if (t != 0) {
                                if (t != 0) {
                                    t->vfunc_04();
                                }
                            }
                            func_020172b4(&data_020f18ac->mUnk_60dc[mUnk_1af0], j);
                            if (mUnk_1cbc[i].mUnk_00 != 0) {
                                mUnk_1cbc[i].mUnk_00->vfunc_1();
                            }
                            mUnk_1cbc[i].mUnk_00 = 0;
                            mUnk_1cbc[i].mUnk_10 = -1;
                            for (l = 0; l < mUnk_1cb8; l++) {
                                m = mUnk_1cbc[l].mUnk_10;
                                if (m != -1 && m > j) {
                                    mUnk_1cbc[l].mUnk_10 = m - 1;
                                }
                            }
                        }
                    }
                }
                func_0204eb6c(this);
                if (func_020176e4(&data_020f18ac->mUnk_60dc[mUnk_1af0]) == 0) {
                    mUnk_1aec = 29;
                } else if (mUnk_1afb != 0 && func_0204f568(mUnk_1af0) < 1) {
                    mUnk_1aec = 29;
                } else {
                    mUnk_1b22 = 60;
                    mUnk_1aec = 26;
                }
            }
            break;
        case 29:
            mUnk_1b01 = 0;
            break;
        default:
            break;
    }
    if (f != mUnk_1ba4) {
        Vec3 v = mUnk_19ec;
        v.x += 0x11000;
        v.z += mUnk_1ba4 + 0xc800;
        ((UnkStruct_02053f40 *) data_020f44bc->mUnk_6f18)->func_02053adc(&v, 0);
    }
    if (mUnk_1aec == 2 || mUnk_1aec == 8 || mUnk_1aec == 19 || mUnk_1aec == 21 || mUnk_1aec == 22 || mUnk_1aec == 29) {
        func_0205f42c(&mUnk_0374);
    }
    func_0204cf80(this);
    func_0204ce38(this);
    func_0204dee8(this);
    for (s32 i = 0; i < 8; i++) {
        s32 n = i * 12;
        Unk02003260G *w = (Unk02003260G *) ((u8 *) this + 0x1c48 + n);
        if (func_02007818(w) != 0) {
            if (func_02007818(w) != 0) {
                r = (UnkStruct_020346f0 *) w->mUnk_00;
            } else {
                r = 0;
            }
            if (r->mUnk_660 != 0) {
                if (mUnk_1b03 != 0) {
                    c = r->mUnk_728 - 1;
                    j = *(s16 *) ((u8 *) this + n + 0x1c50);
                    k = *(s16 *) ((u8 *) this + n + 0x1c52);
                    d = r->mUnk_72c;
                    if (c < 0) {
                        c = 0;
                    } else if (c > 10) {
                        c = 10;
                    }
                    e = c * 60 + k;
                    e = mUnk_1b18 + e;
                    if ((u32) e < 0x14996ff) {
                        mUnk_1b18 = e;
                    } else {
                        mUnk_1b18 = 0x14996ff;
                    }
                    if (d > 1) {
                        mUnk_1b48->func_02028da8(r->vfunc_76(), d);
                        j = j * d;
                    }
                    if (j > 0) {
                        data_020f18c8->vfunc_26(mUnk_1af0, j);
                    }
                }
                func_02007830(w, 0);
            }
        }
    }
    return 0;
}
