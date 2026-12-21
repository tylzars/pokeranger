#include "ov002/code_0210a8c0.h"
#include "ov002/code_020fb90c.h"
#include "main/code_02045a9c.h"
#include "main/code_0201950c.h"
#include "main/code_0201c424.h"
#include "main/code_0201b854.h"
#include "main/code_0201a654.h"
#include "main/code_02064494.h"
#include "main/code_020644a0.h"
#include "main/code_020b5504.h"
#include "main/code_02095958.h"
#include "main/code_02017b34.h"
#include "main/code_0201233c.h"
#include "main/code_0201800c.h"
#include "main/code_02047210.h"
#include "main/code_020202e8.h"
#include "main/code_020202dc.h"
#include "main/code_020201f0.h"
#include "main/code_020200e8.h"
#include "main/code_02074ad4.h"
#include "main/code_0201cf54.h"
#include "main/code_020b6714.h"
#include "main/code_0209abc0.h"
#include "main/code_02001afc.h"
#include "main/code_0201f150.h"
#include "main/code_0207107c.h"
#include "main/code_02063c04.h"
#include "main/code_02096af4.h"
#include "main/code_02098ad4.h"
#include "main/code_02048acc.h"
#include "main/code_020346f0.h"
#include "main/code_020b44a0.h"
#include "ov002/code_0210b2c0.h"
#include "main/code_0201b174.h"
#include "main/code_0206450c.h"
#include "main/code_02092d04.h"
#include "main/code_020b567c.h"
#include "main/code_0207018c.h"
#include "main/code_02097ef0.h"
#include "main/code_0209a708.h"
#include "main/code_020a2fb4.h"
#include "main/code_02001418.h"
#include "main/code_02003e88.h"
#include "main/code_0201cff4.h"
#include "main/code_02001184.h"

enum Unk0210a8c0C { Unk0210a8c0C_0 };

static inline s32 func_ov002_0210a8c0_inline(Unk020f18b4 *h) {
    s32 r = 0;
    s32 v = h->mUnk_000;
    if (v != 0) {
        if (v <= 20) {
            r = 1;
        } else if (v >= 0x1000) {
            s32 i = v - 0x1000;
            if (i < 0) {
                i = 0;
            }
            u8 *p = h->mUnk_144 + i * 100;
            r = p[32] != 0;
        }
    }
    return r;
}

static inline s32 func_ov002_0210a8c0_inlineB(Unk020f18b4 *h) {
    s32 r = 0;
    s32 v = h->mUnk_000;
    if (v != 0 && v > 20 && v >= 0x1000) {
        s32 i = v - 0x1000;
        if (i < 0) {
            i = 0;
        }
        u8 *p = h->mUnk_144 + i * 100;
        r = p[33] != 0;
    }
    return r;
}

static inline s32 func_ov002_0210a8c0_inlineC(Unk020f18b4 *h) {
    s32 r = func_ov002_0210a8c0_inline(h);
    if (!r) {
        r = func_ov002_0210a8c0_inlineB(h);
    }
    return r;
}

#pragma thumb on
// non-matching: regs: the data_020f18b4 pointer in r0 and the index in r1 vs the pointer in r1 and the index in r0 from
// +0x314 to +0x400; 18 words differ (first +0x314)
UnkStruct_0201e8d0B *ModeField::func_v118() {
    s32 e = 0;
    s32 f = 0;
    Unk02014c24 *r4;
    s32 r6;
    func_02045b7c(OFFSET_PTR(UnkStruct_02045bc0, this, 0x34));
    if (mUnk_bf90 == 0) {
        return 0;
    }
    if (mUnk_bf90 == 1) {
        Unk020f18ac *g = data_020f18ac;
        Unk0210a8c0B l;
        Unk0201c78c *p;
        r4 = func_02019d08(data_020f18ac);
        g = data_020f18ac;
        g->mUnk_56ec[g->mUnk_56e6[g->mUnk_56e4]].mUnk_024[202] = 0;
        p = (Unk0201c78c *) mUnk_00d0;
        if (p != 0) {
            if (p != 0) {
                func_0201c760(p);
                func_020b20cc(p);
            }
        }
        func_0201b8c0((Unk0201b174 *) data_020f18b4);
        func_ov002_0210b530(this);
        func_020644b8(func_02064494());
        func_020b55d0((Unk020b5504 *) data_020f5004);
        func_ov002_0210b2c0();
        r6 = 0;
        if (r4->mUnk_150c.mUnk_00 != 0) {
            mUnk_b980 = r4->mUnk_150c.mUnk_raw[1];
            mUnk_b984 = r4->mUnk_150c.mUnk_raw[2];
            mUnk_b988 = r4->mUnk_150c.mUnk_raw[3];
            r6 = 1;
            mUnk_b99a = *OFFSET_PTR(u8, r4, 0x150d);
        }
        func_ov002_0210b598(this);
        func_ov002_0210b7a8(this, data_020f18ac->mUnk_56e4);
        mUnk_b9b4 = func_0201b088((Unk0201b174 *) data_020f18b4);
        if (mUnk_b9b4 != 1 && mUnk_b9b4 != 0) {
            mUnk_b9a7 = 0;
            mUnk_bf90 = 5;
            goto L5;
        } else {
            l = *OFFSET_PTR(Unk0210a8c0B, data_020f18ac, 0x741c);
            {
                Unk020f18b4 *h = data_020f18b4;
                if (!func_ov002_0210a8c0_inlineC(h)) {
                    *OFFSET_PTR(u8, &l, 12) = 1;
                }
            }
            p = (Unk0201c78c *) func_020b2118(0x40);
            if (p != 0) {
                p = func_0201c78c(p, (Unk0201c78c *) &l, r4);
            }
            mUnk_00d0 = p;
            func_02095958(OFFSET_PTR(Unk02095958A, this, 0xe4), (Unk02095958 *) r4);
            func_ov002_0210b55c(this, r4);
            if (r4->mUnk_150c.mUnk_00 != 0) {
                UnkStruct_02007bc4 *q = func_02017b34(&data_020f18ac->mUnk_60dc[data_020f18ac->mUnk_56e4]);
                if (q != 0) {
                    func_02012c50(q);
                }
            }
            func_02015834(data_020f18ac->mUnk_60dc);
            func_02019cf8(data_020f18ac);
            if (r6 != 0) {
                func_v84(mUnk_b980, 0);
            } else {
                Map *c = mUnk_bfa4[data_020f18ac->mUnk_56e4]->mUnk_1cB;
                Unk0210a8c0C m = *OFFSET_PTR(Unk0210a8c0C, c, 8);
                s32 t = func_0204769c(data_020f44bc, (s32) m, c);
                if (mUnk_00d0 != 0) {
                    s32 u = func_0201c43c((Unk0201c46c *) mUnk_00d0);
                    if (u == 0x270f) {
                        t = 0x11000;
                    } else if (u != 0) {
                        t = u;
                    }
                }
                if (l.mUnk_00[0] != 0x1012) {
                    func_v83(t, 0);
                }
            }
            {
                s32 w = (mUnk_b9a6 & 4) > 0 ? 1 : 0;
                func_ov002_02108238(this);
                if (w != 0) {
                    func_v49(1);
                }
            }
            func_0202036c(this, 30);
            func_02020360(this, 30);
            func_020202dc(this, 10);
            mUnk_bf90 = 3;
        }
    }
    if (mUnk_bf90 == 2) {
        Unk0201c78c *x = (Unk0201c78c *) data_020f18b8;
        Unk0210a8c0B l;
        Unk0201c78c *p;
        s32 a = x->mUnk_18;
        s32 b = x->mUnk_1c;
        s32 c = x->mUnk_20;
        s32 d = x->mUnk_24;
        s32 k = x->mUnk_28;
        Unk020f18ac *g;
        func_ov002_0210b7a8(this, data_020f18ac->mUnk_56e4);
        g = data_020f18ac;
        g->mUnk_56ec[g->mUnk_56e6[g->mUnk_56e4]].mUnk_024[202] = 1;
        p = (Unk0201c78c *) mUnk_00d0;
        if (p != 0) {
            if (p != 0) {
                func_0201c760(p);
                func_020b20cc(p);
            }
        }
        func_0201afe4((Unk0201b174 *) data_020f18b4, mUnk_b978, mUnk_b97c);
        l = *OFFSET_PTR(Unk0210a8c0B, data_020f18ac, 0x741c);
        {
            s32 z;
            Unk020f18b4 *h = data_020f18b4;
            if (!func_ov002_0210a8c0_inlineC(h)) {
                z = 1;
            } else {
                z = 0;
            }
            *OFFSET_PTR(u8, &l, 12) = z;
        }
        p = (Unk0201c78c *) func_020b2118(0x40);
        if (p != 0) {
            p = func_0201c78c(p, (Unk0201c78c *) &l, 0);
        }
        mUnk_00d0 = p;
        x = (Unk0201c78c *) data_020f18b8;
        x->mUnk_18 = a;
        x->mUnk_1c = b;
        x = (Unk0201c78c *) data_020f18b8;
        x->mUnk_20 = c;
        x = (Unk0201c78c *) data_020f18b8;
        x->mUnk_24 = d;
        x->mUnk_28 = k;
        func_ov002_0210b4c0(this);
        func_02015834(data_020f18ac->mUnk_60dc);
        mUnk_bf90 = 3;
    }
    if (mUnk_bf90 == 3) {
        func_0201c424((Unk0201c78c *) mUnk_00d0);
        if (mUnk_b98f != 0) {
            if (mUnk_bf90 != 4) {
                func_02020214(this, 30);
                mUnk_bf90 = 4;
            }
        }
    }
    if (mUnk_bf90 == 4) {
        if (func_02020278(this) != 0) {
            mUnk_bf90 = 0;
        }
    }
    if (mUnk_bf90 == 5) {
    L5:
        u8 s = mUnk_b9a7;
        if (s == 0) {
            func_02020114(this, 18);
            func_ov002_0210b530(this);
            func_02019cf8(data_020f18ac);
            mUnk_b9a8 = func_0201cf80(data_020f18c0, 2, 1);
            func_020b6674(data_020f5008, 54, (s32) data_ov002_0210c4e0, (**mUnk_b9a8).mUnk_00, 2);
            func_020202dc(this, 1);
            if (mUnk_b9b4 == 3) {
                func_0209ac38(3, 0x012e0065, 0, 0, 0, 0);
                data_020f18c8->mUnk_14604 = 0;
                mUnk_b9a7 = 1;
            } else {
                mUnk_b9a7 = 240;
            }
        } else if (s == 1) {
            if (func_0209ac08(3) == 0) {
                MessageWindow *r;
                func_0209abe0(3);
                r = func_0209ac38(3, 0x012e0067, 0, 0, 0, 0);
                r->mUnk_f4 = 0;
                r->mUnk_f6 = 0;
                data_020f18c8->mUnk_14604 = 0;
                mUnk_b9a7 = 2;
            }
        } else if (s >= 2 && s < 100) {
            mUnk_b9a7 = s + 1;
        } else if (s == 100) {
            func_0201b854((Unk0201b174 *) data_020f18b4);
            mUnk_b9ac = func_020b2118(0x260c);
            func_0201579c(data_020f18ac, (Unk020f18ac *) mUnk_b9ac);
            DC_FlushRange(mUnk_b9ac, 0x260c);
            if (func_02001dd8(data_020f187c, mUnk_b9ac, 0x260c, 0, 0) == 0) {
                mUnk_b9a7 = 160;
            } else {
                func_020b20cc(mUnk_b9ac);
                mUnk_b9ac = 0;
                mUnk_b9a7 = 250;
            }
        } else if (s == 160) {
            s32 t = func_02001d0c(data_020f187c);
            if (t != 6) {
                if (t == 0) {
                    mUnk_b9a7 = 161;
                } else {
                    mUnk_b9a7 = 250;
                }
                func_020b20cc(mUnk_b9ac);
                mUnk_b9ac = 0;
            }
        } else if (s == 161) {
            mUnk_b9b0 = func_020b2118(0x30d4);
            if (func_02001f94(data_020f187c, mUnk_b9b0, 0x30d4, 1) == 0) {
                func_02019d14(data_020f18ac, (Unk02014c24 *) mUnk_b9b0);
                mUnk_b9a7 = 162;
            } else {
                mUnk_b9a7 = 240;
            }
            func_020b20cc(mUnk_b9b0);
            mUnk_b9b0 = 0;
        } else if (s == 162) {
            func_0201cf54(data_020f18c0, mUnk_b9a8);
            func_0209abe0(3);
            func_02020214(this, 30);
            mUnk_b9a7 = 163;
        } else if (s == 163) {
            if (func_02020278(this) != 0) {
                func_0201f158((Unk0201f158 *) data_020f18c8, data_020f18fc);
            }
        } else if (s == 240) {
            MessageWindow *r;
            func_0209abe0(3);
            r = func_0209ac38(3, 0x012e0066, 0, 0, 0, 0);
            r->mUnk_f4 = 0;
            r->mUnk_f6 = 0;
            data_020f18c8->mUnk_14604 = 0;
            mUnk_b9a7 = 255;
        } else if (s == 250) {
            MessageWindow *r;
            func_0209abe0(3);
            r = func_0209ac38(3, 0x012e0069, 0, 0, 0, 0);
            r->mUnk_f4 = 0;
            r->mUnk_f6 = 0;
            data_020f18c8->mUnk_14604 = 0;
            mUnk_b9a7 = 255;
        }
    }
    if (mUnk_bfa4[0] != 0) {
        s32 t = func_ov002_021001a4();
        if (t == 1) {
            e = 1;
        } else if (t == 2) {
            f = 1;
        }
    }
    if (mUnk_b98d != 0 || e != 0) {
        OFFSET_PTR(MapMgr, this, 0x910)->func_020480bc();
    } else if (mUnk_b98e != 0 || f != 0) {
        OFFSET_PTR(MapMgr, this, 0x910)->func_020480cc();
    } else {
        OFFSET_PTR(MapMgr, this, 0x910)->func_020480dc();
    }
    func_ov002_02106d2c(this);
    if (mUnk_bf90 == 3) {
        func_ov002_0210c0f4(this);
        func_02071104((MenuMgr *) mUnk_bfa8);
        if (data_020f18c8->mUnk_14606 == 0) {
            OFFSET_PTR(UnkStruct_02063c04, this, 0xb38c)->func_02063fbc();
        }
    }
    if (mUnk_bf90 == 3 || mUnk_bf90 == 5) {
        func_02096e40(OFFSET_PTR(UnkStruct_02096d18, this, 0x7ce0));
        func_02098b48(OFFSET_PTR(Unk020f4754, this, 0xb320));
        func_02096e24((UnkStruct_02096d18 *) ((s32) this + 0x7ce0));
    }
    func_02018260(data_020f18ac->mUnk_60dc);
    return 0;
}
#pragma thumb off
