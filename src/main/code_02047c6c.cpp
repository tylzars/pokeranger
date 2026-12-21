#include "main/code_02047c6c.h"
#include "main/code_02049e1c.h"
#include "main/code_020346f0.h"
#include "main/code_02017b9c.h"
#include "main/code_0201f8d4.h"
#include "main/code_020200e8.h"
#include "main/code_02053dd0.h"
#include "main/code_02053e88.h"
#include "main/code_02065784.h"
#include "main/code_02006f38.h"
#include "main/code_02007574.h"
#include "main/code_02002274.h"
#include "main/code_020b6494.h"
#include "main/code_020b46d8.h"
#include "main/code_020b5148.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_0204a000.h"
#include "main/code_0204c000.h"
#include "main/code_0204e000.h"
#include "main/code_0204f000.h"
#include "main/code_020147d4.h"
#include "main/code_020878ac.h"
#include "registers.h"
#include "main/code_0204e954.h"
#include "main/code_0204efa8.h"
#include "main/code_0206facc.h"
#include "main/code_02092d04.h"
#include "main/code_0209b1a4.h"
#include "main/code_0207018c.h"
#include "main/code_02007bc4.h"
#include "main/code_0201dba4.h"
#include "main/code_0201f150.h"
#include "main/code_020a2fb4.h"
#include "main/code_02001afc.h"
#include "main/code_0204f568.h"
#include "main/code_020b44a0.h"

#pragma thumb off

inline UnkStruct_0205399c::~UnkStruct_0205399c() {}

static inline u32 func_020486f4_inline(FSFile *f, s32 n) {
    return func_020b4554(f) * n;
}

static inline s32 func_020486f4_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

int func_020490f4(UnkStruct_02049e1c *a) {
    s32 r = 0;
    UnkStruct_020346f0 *p = a->vfunc_10()->mUnk_00;
    while (p != 0) {
        if (p->vfunc_36() != 0) {
            u32 f = p->mUnk_418;
            if ((f & 0x10) == 0 && (f & 4) == 0) {
                if (a->vfunc_81(p) != 0) {
                    r = 1;
                }
            }
        }
        p = p->mUnk_490;
    }
    return r;
}

int func_020490d8(UnkStruct_02049e1c *a) {
    return (u32) (a->mUnk_1aec - 9) <= 5 ? 1 : 0;
}

int func_02049090(UnkStruct_02049e1c *a) {
    if (a->mUnk_1b0a != 0) {
        return 0;
    }
    if (a->vfunc_24() != 0) {
        return 1;
    }
    return a->vfunc_23();
}

void UnkStruct_02049e1c::vfunc_70(s32 a) {
    if (a == 0) {
        mUnk_1bac = 0;
        mUnk_1bb4 = 0;
        mUnk_1bb0 = 0;
        mUnk_1bb8 = 0;
        return;
    }
    u32 c = data_020dd990[a].mUnk_08;
    u32 d = data_020dd990[a].mUnk_00;
    u32 e = data_020dd990[a].mUnk_04;
    func_02065784(&mUnk_1948, c);
    if (mUnk_1bac < a) {
        mUnk_1bac = a;
        mUnk_1bb4 = d;
        mUnk_1bb0 = 0;
        mUnk_1bb8 = e;
    } else if (mUnk_1bac == a) {
        if (mUnk_1bb4 < d) {
            mUnk_1bb4 = d;
        }
        mUnk_1bb0 = 0;
        mUnk_1bb8 = e;
    }
}

void func_02048fa8(UnkStruct_02049e1c *a) {
    if (a->mUnk_1bb8 != 0) {
        a->mUnk_1bb8--;
    }
    a->mUnk_1bc4 = (u32) a->mUnk_1bb8 >> 2;
}

void func_02048e28(UnkStruct_02049e1c *a) {
    if (a->mUnk_1bac != 0) {
        if (a->mUnk_1bb4 != 0) {
            a->mUnk_1bb4--;
        }
        if (a->mUnk_1bb4 == 0) {
            a->mUnk_1bac = 0;
        }
        a->mUnk_1bb0++;
    }
    if (a->mUnk_1bac != 0) {
        if (a->mUnk_1bb0 < 4) {
            reg_G3_VIEWPORT = 0xbfff0000;
            reg_G3_MTX_MODE = 0;
            reg_G3_MTX_IDENTITY = 0;
            reg_G3_MTX_STORE = 0;
            reg_G3_MTX_PUSH = 0;
            reg_G3_MTX_MODE = 2;
            reg_G3_MTX_IDENTITY = 0;
            reg_G3_COLOR = 0x318c;
            reg_G3_TEXIMAGE_PARAM = 0x20000000;
            reg_G3_POLYGON_ATTR = 0x001f00c0;
            reg_G3_BEGIN_VTXS = 1;
            reg_G3_VTX_16 = 0xf000f000;
            reg_G3_VTX_16 = 0;
            reg_G3_VTX_XY = 0xf0001000;
            reg_G3_VTX_XY = 0x10001000;
            reg_G3_VTX_XY = 0x1000f000;
            reg_G3_END_VTXS = 0;
            func_02020114(data_020f18c8, 1);
        }
    } else {
        func_02020114(data_020f18c8, a->mUnk_1bbc);
    }
}

void UnkStruct_02049e1c::vfunc_72(s32 a) {
    if (a != 0) {
        if (func_0204eb40(this) == 0) {
            return;
        }
        func_0204eb6c(this);
        return;
    }
    if ((u32) (mUnk_1aec - 4) <= 1) {
        func_0204a378(this, 0);
    }
}

void Unk020f4724B::vfunc_11(s32 a) {}

void func_02048d0c(UnkStruct_02049e1c *a) {
    s32 i;
    for (i = 0; i < a->mUnk_1cb8; i++) {
        if (a->mUnk_1cbc[i].mUnk_00 != 0) {
            a->mUnk_1cbc[i].mUnk_00->mUnk_418 &= ~0x200;
        }
    }
    data_020f18c8->vfunc_113(2, 0, 0, 0);
    if (data_020f4724->mUnk_09c != 0) {
        data_020f4724->mUnk_09c->vfunc_11(12);
    }
    if (data_020f4724->mUnk_09c != 0) {
        data_020f4724->mUnk_09c->vfunc_11(13);
    }
    a->mUnk_1afa = 0;
}

void Unk020f4724B::vfunc_10(s32 a) {}

void func_02048ca8(UnkStruct_02049e1c *a) {
    data_020f18c8->vfunc_113(2, 0, 0, 0);
    if (data_020f4724->mUnk_09c != 0) {
        data_020f4724->mUnk_09c->vfunc_10(12);
    }
}

void UnkStruct_02049e1c::vfunc_73() {
    mUnk_1afb = func_0204f568(mUnk_1af0) > 0;
    if (mUnk_1afb != 0) {
        mUnk_1aec = 0x18;
    } else {
        mUnk_1aec = 0x1a;
    }
}

s32 UnkStruct_02049e1c::vfunc_74() {
    return mUnk_1aec == 0x1d;
}

s32 UnkStruct_02049e1c::vfunc_75() {
    s32 r = 0;
    if (mUnk_1af9 != 0) {
        r = func_0204ccfc(this);
    }
    return r;
}

Unk02003260F::Unk02003260F() : mUnk_56b8(0x5c) {
    data_020f44bc = this;
    func_020486f4();
}

Unk02007048::Unk02007048() {
    func_020b6494((Unk020b6494 *) &mUnk_3c);
    func_02007574((Unk020b6494 *) &mUnk_8c);
    func_02002274(&mUnk_2a0);
    func_02006f38(this);
}

void Unk02003260F::func_020486f4() {
    FSFile f;
    Unk020b4f84 d;
    func_020b46d8(&f, data_020e6e78);
    mUnk_6f34 = func_020b20e8(func_020486f4_inline(&f, 1));
    func_020b44a0(&f, mUnk_6f34, 0);
    DC_FlushRange(mUnk_6f34, func_020b4554(&f));
    {
        u32 s = func_020b4554(&f);
        u8 *t = (u8 *) mUnk_6f34;
        func_020b5124(&d);
        func_020b5148(&d, t, s);
    }
    mUnk_6f38 = (Unk02003260P *) func_020b4fb0(&d, data_020e6e84);
    Unk02003260X *q = (Unk02003260X *) func_020b4fb0(&d, data_020e6e90);
    Unk02003260X *e = (Unk02003260X *) func_020b4fb0(&d, data_020e6e9c);
    s32 n = e - q;
    Unk02003260X *m = q;
    s32 i;
    s32 k;
    for (k = 0; k < n; k++) {
        if ((u32) q[k].mUnk_00 <= 1) {
            m = &q[k];
            break;
        }
    }
    for (i = 0; i < 32; i++) {
        s32 b = 1 << i;
        s32 j;
        mUnk_6f3c[i] = *m;
        for (j = 0; j < n; j++) {
            if (b == q[j].mUnk_00) {
                mUnk_6f3c[i] = q[j];
                break;
            }
        }
    }
    u8 *a = func_020b4fb0(&d, data_020e6eac);
    u8 *b = func_020b4fb0(&d, data_020e6ebc);
    if (a != 0 && b != 0) {
        mUnk_73c4 = (Unk02003260Q *) a;
        mUnk_73c0 = (b - a) / 0x58;
    } else {
        mUnk_73c4 = 0;
        mUnk_73c0 = 0;
    }
    a = func_020b4fb0(&d, data_020e6ecc);
    b = func_020b4fb0(&d, data_020e6ed4);
    if (a != 0 && b != 0) {
        mUnk_73cc = (Unk02003260R *) a;
        mUnk_73c8 = (b - a) / 0x3c;
    } else {
        mUnk_73cc = 0;
        mUnk_73c8 = 0;
    }
    mUnk_73bc = (Unk02048accN *) func_020b4fb0(&d, data_020e6ee0);
    if (func_020486f4_inline2(&f)) {
        FS_CloseFile(&f);
    }
    mUnk_6f2c = 0;
    mUnk_6f30 = 0;
    mUnk_6f18 = 0;
    for (i = 0; i < 4; i++) {
        mUnk_6f1c[i] = 0;
    }
}

Unk02003260F::~Unk02003260F() {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (mUnk_6f1c[i] != 0) {
            if (mUnk_6f1c[i] != 0) {
                mUnk_6f1c[i]->vfunc_04();
            }
        }
    }
    func_020b20b0(mUnk_6f34);
    data_020f44bc = 0;
}

// non-matching: frame, regs: the call result at [sp, #8] and the copy at [sp, #20] vs the call result at [sp, #20] and
// the copy at [sp, #8] (+0x78, +0x80, +0x84); r6, r7, r8 vs r8, r6, r7 in the first loop (+0xe0 to +0x1dc); 16 words
// differ (first +0x78)
void Unk02003260F::func_020480ec(s32 a) {
    u8 f[4];
    s32 z = 0;
    s32 i;
    s32 j;
    for (i = 0; i < 4; i++) {
        if (mUnk_6f1c[i] != 0) {
            f[i] = z;
            for (j = 0; j < 5; j++) {
                if (mUnk_6b6c[j].mUnk_60 != 0) {
                    const Vec3 &t = func_02053e88((u8 *) &mUnk_6b6c[j]);
                    Vec3 v = *(Vec3 *) &t;
                    if (mUnk_6f1c[i]->vfunc_34(&v) != 0) {
                        f[i] = 1;
                        break;
                    }
                }
            }
        }
    }
    if (mUnk_6f18 != 0) {
        if ((a & 1) != 0) {
            for (i = 0; i < 4; i++) {
                if (mUnk_6f1c[i] != 0) {
                    if (f[i] != 0) {
                        const Vec3 &w = func_02053dd0(mUnk_6f18, mUnk_6f1c[i]);
                        mUnk_6f1c[i]->vfunc_38((Vec3 *) &w);
                    } else {
                        const Vec3 &w = func_02053e88(mUnk_6f18);
                        mUnk_6f1c[i]->vfunc_38((Vec3 *) &w);
                    }
                    if (f[i] != 0 || mUnk_6f1c[i]->mUnk_1a64 != 2) {
                        mUnk_6f2c = (UnkStruct_020f44bc_2 *) mUnk_6f1c[i];
                        if (mUnk_6f2c->vfunc_82() != 0) {
                            mUnk_6f2c->vfunc_3();
                            mUnk_6f2c->vfunc_83();
                        }
                        mUnk_6f2c = 0;
                    }
                }
            }
        }
        for (i = 0; i < 5; i++) {
            if (mUnk_6b6c[i].mUnk_60 != 0) {
                mUnk_6b6c[i].func_02053c00();
            }
        }
        if (((UnkStruct_0201ea2c *) data_020f18c8)->mUnk_14606 == 0 && (a & 2) != 0) {
            for (i = 0; i < 4; i++) {
                if (mUnk_6f1c[i] != 0) {
                    if (f[i] != 0 || mUnk_6f1c[i]->mUnk_1a64 != 2) {
                        mUnk_6f2c = (UnkStruct_020f44bc_2 *) mUnk_6f1c[i];
                        if (mUnk_6f2c->vfunc_82() != 0) {
                            mUnk_6f2c->vfunc_6();
                            mUnk_6f2c->vfunc_83();
                        }
                        mUnk_6f2c = 0;
                    }
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (mUnk_6f1c[i] != 0) {
                mUnk_6f2c = (UnkStruct_020f44bc_2 *) mUnk_6f1c[i];
                if (mUnk_6f2c->vfunc_82() != 0) {
                    mUnk_6f2c->vfunc_9();
                    mUnk_6f2c->vfunc_83();
                }
                mUnk_6f2c = 0;
            }
        }
    }
    func_020038c8(&mUnk_56b8, (u8 *) mUnk_6b6c, 5);
}

void Unk02003260F::func_020480dc() {
    func_020480ec(3);
}

void Unk02003260F::func_020480cc() {
    func_020480ec(2);
}

void Unk02003260F::func_020480bc() {
    func_020480ec(0);
}

static inline Unk02003260C *func_02047f58_inline(Unk02003260F *p, Vec3 *v) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (p->mUnk_6f1c[i] != 0) {
            if (p->mUnk_6f1c[i]->vfunc_34(v) != 0) {
                return p->mUnk_6f1c[i];
            }
        }
    }
    return 0;
}

void Unk02003260F::func_02047f58() {
    mUnk_6f30 = 0;
    if (mUnk_6f18 != 0) {
        Vec3 v = func_02053e88(mUnk_6f18);
        mUnk_6f30 = func_02047f58_inline(this, &v);
        if (mUnk_6f30 != 0) {
            if (mUnk_6f30->vfunc_148() != 0) {
                Vec3 w = func_02053dd0(mUnk_6f18, mUnk_6f30);
                mUnk_6f30->vfunc_38(&w);
                mUnk_6f30->vfunc_1c(mUnk_6f18);
                mUnk_6f30->vfunc_14c();
            }
        }
    }
    if (mUnk_6f30 != 0) {
        UnkStruct_020f18c8 *g = data_020f18c8;
        func_0201ff7c(g, func_020510f8(mUnk_6f30));
    } else {
        func_0201ff7c(data_020f18c8, 0x7f);
    }
}

u8 *Unk02003260F::func_02047ee4(s32 a) {
    s32 i;
    for (i = 0; i < 5; i++) {
        s32 o = i * 0xbc;
        u8 *b = (u8 *) this + o;
        u8 *f = &b[0x6bcc];
        if (b[0x6bcc] == 0) {
            u8 *p = (u8 *) mUnk_6b6c + o;
            ((UnkStruct_02053f40 *) p)->func_02053a64(a, 0);
            *f = 1;
            return p;
        }
    }
    return 0;
}

void Unk02003260F::func_02047e84(u8 *a) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if ((u8 *) &mUnk_6b6c[i] == a) {
            mUnk_6b6c[i].mUnk_60 = 0;
            break;
        }
    }
    if (mUnk_6f18 == a) {
        mUnk_6f18 = 0;
    }
}

// non-matching: size, frame: the loop starts stored at [sp, #8] and [sp, #12] vs [sp, #12] and [sp, #16]; the sum of y
// and the halved z in a register (add fp, r9, r5 at +0x40) vs add r0, r5, r6 and str r0, [sp, #8] at +0x34; r5 and r4
// vs r7 and r6 for the halved values; 4 bytes smaller; 49 words differ (first +0x8)
Vec3 Unk02003260F::func_02047d24(Vec3 *a) {
    s32 x;
    s32 y;
    s32 i;
    s32 b = 0;
    s32 c = 0;
    Vec3 r;
    s32 w = a->x;
    s32 v1 = w >> 1;
    s32 v2 = a->z >> 1;
    for (y = 0; y < 0x200000; y += 0x20000) {
        s32 t = y + v2;
        for (x = b; x < 0x200000; x += 0x20000) {
            s32 u = x + v1;
            for (i = c; i < 4; i++) {
                if (mUnk_6f1c[i] != 0) {
                    Vec3 p = mUnk_6f1c[i]->mUnk_19ec;
                    Vec3 q = mUnk_6f1c[i]->mUnk_19f8;
                    s32 v3 = u - (p.x + (q.x >> 1));
                    s32 v4 = t - (p.z + (q.z >> 1));
                    if (v3 < 0) {
                        v3 = -v3;
                    }
                    if (v3 < (w + q.x) >> 1) {
                        if (v4 < 0) {
                            v4 = -v4;
                        }
                        if (v4 < (*(const s32 *) &a->z + q.z) >> 1) {
                            break;
                        }
                    }
                }
            }
            if (i == 4) {
                r.x = x;
                r.y = 0;
                r.z = y;
                return r;
            }
        }
    }
    r.x = 0;
    r.y = 0;
    r.z = 0;
    return r;
}

void func_02047ce8(void *a, s32 b, s32 c, Unk02040018E *d) {
    func_02017bac(&data_020f18ac->mUnk_60dc[b], c, d);
}

void func_02047c6c(void *a, s32 b, Unk02040018E *c, s32 d) {
    u32 i;
    if (d != 0) {
        func_02047ce8(a, b, 0, c);
    } else {
        s32 o = b * 0x1340;
        for (i = 0; i < ((Unk02017a30 *) ((u8 *) data_020f18ac->mUnk_60dc + o))->mUnk_20; i++) {
            func_02047ce8(a, b, i, c);
        }
    }
}
