#include "main/code_02047210.h"
#include "main/code_0204f568.h"
#include "main/code_02006e80.h"
#include "main/code_0204e000.h"
#include "main/code_02020000.h"
#include "main/code_02028000.h"
#include "main/code_02064000.h"
#include "main/code_02003260.h"
#include "main/code_02040018.h"
#include "main/code_0202d20c.h"
#include "main/code_020b20e8.h"
#include "main/code_02004000.h"
#include "main/code_02004768.h"
#include "main/code_02007bc4.h"
#include "main/code_02007818.h"
#include "main/code_02022808.h"
#include "main/code_020147d4.h"
#include "main/code_02028da8.h"
#include "main/code_02001afc.h"
#include "main/code_02027124.h"
#include "main/code_02088c34.h"
#include "main/code_0209aaf8.h"
#include "main/code_02098a3c.h"
#include "main/code_020b20b0.h"
#include "main/code_02019218.h"
#include "main/code_0201a3d8.h"
#include "main/code_02073eb8.h"
#include "registers.h"
#include "main/code_02097e70.h"
#include "main/code_02097f4c.h"
#include "main/code_0209abc0.h"
#include "main/code_020346f0.h"
#include "main/code_0202c6c8.h"
#include "main/code_02048acc.h"
#include "main/code_020b2bb8.h"
#include "code_020c1504.h"
#include "main/code_020426f4.h"
#include "main/code_02043e5c.h"
#include "main/code_0204307c.h"
#include "main/code_02070000.h"
#include "main/code_020707e8.h"
#include "main/code_0203336c.h"
#include "main/code_0204f000.h"
#include "main/code_02050400.h"
#include "main/code_02065784.h"
#include "main/code_020a5000.h"
#include "main/code_020a5c54.h"
#include "main/code_020201cc.h"
#include "main/code_020202dc.h"
#include "main/code_020b6508.h"
#include "main/code_0206facc.h"
#include "main/code_02092d04.h"
#include "main/code_0209b0fc.h"
#include "main/code_0207018c.h"
#include "main/code_020a2fb4.h"
#include "main/code_0201f8d4.h"
#include "main/code_020657c4.h"
#include "main/code_0201950c.h"
#include "main/code_0201a000.h"
#include "main/code_0201e000.h"
#include "main/code_02017000.h"
#include "main/code_02017b34.h"
#include "main/code_02019000.h"
#include "main/code_02042000.h"
#include "main/code_02043000.h"
#include "main/code_02048000.h"
#include "main/code_02049000.h"
#include "main/code_0204a000.h"
#include "main/code_0204c000.h"
#include "main/code_0204d000.h"
#include "main/code_02050000.h"
#include "main/code_02053000.h"
#include "main/code_0205f000.h"
#include "main/code_020201f0.h"
#include "main/code_0201a5c8.h"
#include "main/code_0201b854.h"
#include "main/code_0201a2f0.h"
#include "main/code_020701e4.h"
#include "main/code_020649b8.h"
#include "main/code_02028004.h"
#include "main/code_02066a68.h"
#include "main/code_02021cc0.h"
#include "main/code_02096248.h"
#include "itcm/code_01ffb4f0.h"
#include "main/code_02065244.h"
#include "main/code_0206bfb4.h"
#include "main/code_020904dc.h"
#include "main/code_02002e00.h"
#include "main/code_02002e6c.h"
#include "main/code_020b132c.h"
#include "main/code_02017b9c.h"
#include "main/code_020200e8.h"
#include "main/code_02053a20.h"
#include "main/code_02006f38.h"
#include "main/code_02007574.h"
#include "main/code_02002274.h"
#include "main/code_020b62ac.h"
#include "main/code_020b46d8.h"
#include "main/code_020b5148.h"
#include "main/code_020b4fb0.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_020878ac.h"
#include "main/code_0201dba4.h"
#include "main/code_0201f150.h"
#include "main/code_020b44a0.h"
#include "main/code_0201a654.h"
#include "main/code_02012ef4.h"
#include "main/code_0201c424.h"
#include "main/code_02003e88.h"
#include "main/code_0204fd08.h"
#include "main/code_02058ebc.h"
#include "main/code_0200db4c.h"
#include "main/code_02026f58.h"
#include "main/code_02059db8.h"
#include "main/code_02002970.h"

#pragma thumb off

MapSnatch::MapSnatch(Unk0204efa8A *a)
    : Map(a, 0, 0x2e, 14, a->mUnk_20 != 0 ? 0xfc00 : 0x1c800), mUnk_1aec(0), mUnk_1af2(0), mUnk_1af8(0),
      mUnk_1af9(a->mUnk_2c), mUnk_1afa(0), mUnk_1afc(0), mUnk_1afd(0), mUnk_1afe(0), mUnk_1aff(a->mUnk_21),
      mUnk_1b00(0), mUnk_1b01(1), mUnk_1b02(a->mUnk_22), mUnk_1b03(a->mUnk_23), mUnk_1b04(0), mUnk_1b05(0),
      mUnk_1b06(0), mUnk_1b07(a->mUnk_25 == 0), mUnk_1b08(a->mUnk_26 == 0), mUnk_1b09(a->mUnk_2a == 0),
      mUnk_1b0a(a->mUnk_2b), mUnk_1b0b(a->mUnk_2d), mUnk_1b0c(a->mUnk_29), mUnk_1b0d(0), mUnk_1b0e(0), mUnk_1b0f(0),
      mUnk_1b10(0), mUnk_1b11(0), mUnk_1b12(0), mUnk_1b13(0), mUnk_1b14(a->mUnk_1c), mUnk_1b18(a->mUnk_1c),
      mUnk_1b1c(0), mUnk_1b20(0), mUnk_1b22(0), mUnk_1b23(0), mUnk_1b24(0), mUnk_1b2c(0), mUnk_1b2d(0), mUnk_1b2e(0),
      mUnk_1b2f(0), mUnk_1b30(0), mUnk_1b34(0), mUnk_1b48(0), mUnk_1b4c(0), mUnk_1b50(0), mUnk_1b54(0), mUnk_1b58(0),
      mUnk_1b5c(0), mUnk_1b60(0), mUnk_1b64(0), mUnk_1b68(0), mUnk_1b6c(0), mUnk_1b74(0), mUnk_1b75(0), mUnk_1b76(0),
      mUnk_1b77(0), mUnk_1b78(0), mUnk_1b79(0), mUnk_1b98(0), mUnk_1b9c(a->mUnk_18), mUnk_1ba4(0), mUnk_1bac(0),
      mUnk_1bb4(0), mUnk_1bb8(0), mUnk_1bc0(0), mUnk_1bc4(0) {
    s32 d;
    s32 e;
    s32 f;
    Unk02049e1cC *q = mUnk_1bc8;
    do {
        q->mUnk_00.mUnk_00 = 0;
        q++;
    } while (q != &mUnk_1bc8[8]);
    Unk02049e1cD *q2 = mUnk_1c48;
    do {
        q2->mUnk_00.mUnk_00 = 0;
        q2++;
    } while (q2 != &mUnk_1c48[8]);
    mUnk_1ca8 = 0;
    mUnk_1cb0 = -1;
    mUnk_1cb4 = 0;
    mUnk_1fbc = 0;
    mUnk_2024 = 0;
    mUnk_1bbc = func_020200e8(data_020f18c8);
    if (mUnk_1b03 != 0) {
        mUnk_1b48 = new UnkStruct_02028da8;
    }
    vfunc_8();
    mUnk_1b88 = mUnk_1a04.x;
    mUnk_1b8c = mUnk_1a04.y;
    mUnk_1b90 = mUnk_1a04.z;
    mUnk_1af0 = a->mUnk_14;
    if (a->mUnk_28 != 0) {
        func_0204fb34(this, 1, 0, 0xffff);
    }
    if (a->mUnk_27 != 0) {
        func_0204fad4(this, 1, 0, 0xffff);
    }
    if (a->mUnk_2c == 0) {
        s32 h = *(u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[a->mUnk_14] * 0x9f0 + 0x60d4);
        mUnk_19e8 = func_0204ea54(this);
        mUnk_19e8->mUnk_1010 = h;
        mUnk_19e8->mUnk_4da8 = a->mUnk_24;
        for (d = 0; d < 8; d++) {
            func_02007830(&mUnk_1bc8[d].mUnk_00, 0);
            mUnk_1bc8[d].mUnk_08 = 0;
            mUnk_1bc8[d].mUnk_0a = 0;
            mUnk_1bc8[d].mUnk_0c = 0;
            mUnk_1bc8[d].mUnk_0d = 0;
            mUnk_1bc8[d].mUnk_0e = 0;
        }
        if (a->mUnk_2e != 0) {
            Vec3 v = mUnk_19ec;
            v.x += 0x11000;
            v.z += 0xc800;
            for (e = 0; e < a->mUnk_2e; e++) {
                Unk02040018S s;
                Unk02003260A *p;
                s.mUnk_00 = a->mUnk_34[e].mUnk_00;
                s.mUnk_04 = 2;
                s.mUnk_08 = a->mUnk_34[e].mUnk_04;
                s.mUnk_0c.x = v.x + a->mUnk_34[e].mUnk_08;
                s.mUnk_0c.y = v.y + a->mUnk_34[e].mUnk_0c;
                s.mUnk_0c.z = v.z + a->mUnk_34[e].mUnk_10;
                s.mUnk_18 = a->mUnk_34[e].mUnk_14;
                s.mUnk_24 = 0;
                s.mUnk_26 = -1;
                s.mUnk_28 = mUnk_1af0;
                s.mUnk_2c = 0;
                s.mUnk_2a = 0;
                p = func_020038b0(data_020f1884);
                if (p != 0) {
                    p = func_0202d20c(p, &s, (Unk02040018E *) this);
                }
                func_02004a24((UnkStruct_02007bc4 *) p);
                func_02007830(&mUnk_1bc8[e].mUnk_00, p);
                mUnk_1bc8[e].mUnk_08 = a->mUnk_34[e].mUnk_18;
                mUnk_1bc8[e].mUnk_0a = a->mUnk_34[e].mUnk_1a;
                mUnk_1bc8[e].mUnk_0c = a->mUnk_34[e].mUnk_1c;
                mUnk_1bc8[e].mUnk_0d = 0;
                mUnk_1bc8[e].mUnk_0e = 0;
            }
        }
        func_020648bc(mUnk_19b0.mUnk_0024.mUnk_04, "ef/dekai_kira_l.dat");
    }
    {
        Vec3 w;
        w.z = 0;
        w.y = 0;
        w.x = 0;
        mUnk_1cb8 = a->mUnk_30;
        for (f = 0; f < mUnk_1cb8; f++) {
            mUnk_1cbc[f].mUnk_00 = (UnkStruct_020346f0 *) func_0204e954(this, a->mUnk_134[f].mUnk_00, &w, 0);
            mUnk_1cbc[f].mUnk_04.x = w.x;
            mUnk_1cbc[f].mUnk_04.y = w.y;
            mUnk_1cbc[f].mUnk_04.z = w.z;
            mUnk_1cbc[f].mUnk_10 = a->mUnk_134[f].mUnk_06;
            mUnk_1cbc[f].mUnk_12 = a->mUnk_134[f].mUnk_04;
            mUnk_1cbc[f].mUnk_14 = a->mUnk_134[f].mUnk_00;
        }
    }
    func_0204e0a4(this);
}
#pragma thumb on

#pragma thumb off

Unk02003260A *func_0204e954(MapSnatch *a, s32 b, Vec3 *c, Unk02003260A *d) {
    Unk02040018S s;
    s.mUnk_00 = b;
    s.mUnk_04 = 3;
    s.mUnk_08 = 0;
    s.mUnk_0c = *c;
    s.mUnk_18 = 0x3244;
    s.mUnk_24 = 0;
    s.mUnk_26 = -1;
    s.mUnk_28 = a->mUnk_1af0;
    s.mUnk_2c = 0;
    s.mUnk_2a = 0;
    a->mUnk_1b2e = 1;
    if (d != 0) {
        if (d != 0) {
            d = func_0202d20c(d, &s, (Unk02040018E *) a);
        }
    } else {
        d = func_020038b0(data_020f1884);
        if (d != 0) {
            d = func_0202d20c(d, &s, (Unk02040018E *) a);
        }
    }
    a->mUnk_1b2e = 0;
    return d;
}

Unk020346f0C *MapSnatch::vfunc_10() {
    if (mUnk_1b2e != 0) {
        return (Unk020346f0C *) &mUnk_1b4c;
    }
    return (Unk020346f0C *) &mUnk_1924;
}

CaptureLine *func_0204ea54(MapSnatch *a) {
    return new CaptureLine;
}

void func_0204ea7c(MapSnatch *a) {
    a->mUnk_1cb0 = -1;
    a->mUnk_1cb4 = 0;
}

void func_0204ea98(MapSnatch *a, s32 b, s32 c) {
    a->mUnk_2021 = 1;
    a->mUnk_2022 = 1;
    a->mUnk_2024 = b;
    a->mUnk_2028 = c;
    a->mUnk_202c = 0;
    a->mUnk_2030 = 0;
}

void func_0204eac0(MapSnatch *a, s32 b, s32 c) {
    a->mUnk_2021 = 1;
    a->mUnk_2022 = 0;
    a->mUnk_2024 = b;
    a->mUnk_2028 = c;
    a->mUnk_202c = 0;
    a->mUnk_2030 = 0;
}

void func_0204eae8(MapSnatch *a, s32 b, s32 c, s32 d, s32 e) {
    a->mUnk_2021 = 3;
    a->mUnk_2022 = 1;
    a->mUnk_2024 = b;
    a->mUnk_2028 = c;
    a->mUnk_202c = d;
    a->mUnk_2030 = e;
}

void func_0204eb14(MapSnatch *a, s32 b, s32 c, s32 d, s32 e) {
    a->mUnk_2021 = 3;
    a->mUnk_2022 = 0;
    a->mUnk_2024 = b;
    a->mUnk_2028 = c;
    a->mUnk_202c = d;
    a->mUnk_2030 = e;
}

int func_0204eb40(MapSnatch *a) {
    if (a->mUnk_2024 > 0) {
        return 1;
    }
    return func_0209ac08(3);
}

void func_0204eb6c(MapSnatch *a) {
    func_0209abe0(3);
    a->mUnk_2024 = 0;
    a->mUnk_2020 = 4;
}

void func_0204eb94(MapSnatch *a) {
    u8 b = a->mUnk_2020;
    if (b != 0) {
        a->mUnk_2020 = b - 1;
    } else if (a->mUnk_2024 > 0) {
        if (func_0209abc0(3) != 0) {
            data_020f474c->mUnk_18 = a->mUnk_202c;
            data_020f474c->mUnk_1c = a->mUnk_2030;
            if (a->mUnk_2021 == 3) {
                if (a->mUnk_2022 != 0) {
                    MessageWindow *r = func_0209ac38(3, a->mUnk_2024, a->mUnk_2028, 0, 0, 0);
                    r->mUnk_f4 = 0;
                    r->mUnk_f6 = 0;
                } else {
                    func_0209ac38(3, a->mUnk_2024, a->mUnk_2028, 0, 0, 0);
                }
            } else if (a->mUnk_2021 == 1) {
                if (a->mUnk_2022 != 0) {
                    MessageWindow *r = func_0209ac38(3, a->mUnk_2024, a->mUnk_2028, 0, 0, 0);
                    r->func_02099b80(1, 0);
                    r->mUnk_f4 = 0;
                    r->mUnk_f6 = 0;
                } else {
                    (func_0209ac38(3, a->mUnk_2024, a->mUnk_2028, 0, 0, 0))->func_02099b80(1, 0);
                }
            }
        }
        a->mUnk_2024 = 0;
    }
}

MapSnatch::~MapSnatch() {
    reg_G2_BG3CNT &= ~0x40;
    Unk02001af4 *t = &data_020f1878->mUnk_54;
    t->mUnk_01 = t->mUnk_00 = 0;
    Unk02001af4 *u = &data_020f1878->mUnk_1c;
    u->mUnk_01 = u->mUnk_00 = 0;
    CaptureLine *p = mUnk_19e8;
    if (p != 0) {
        if (p != 0) {
            p->~CaptureLine();
            ::operator delete(p);
        }
    }
    UnkStruct_02028da8 *q = mUnk_1b48;
    if (q != 0) {
        if (q != 0) {
            q->~UnkStruct_02028da8();
            ::operator delete(q);
        }
    }
    if (mUnk_1b0b != 0) {
        UnkStruct_020346f0 *r = vfunc_10()->mUnk_00;
        while (r != 0) {
            func_0201a3d8(data_020f18b0, 0x11000006, r->mUnk_71c);
            r = r->mUnk_490;
        }
    }
    ((Unk020519ccK *) &mUnk_1b4c)->~Unk020519ccK();
}
#pragma thumb on

#pragma thumb off

int MapSnatch::func_0204e858() {
    UnkStruct_020346f0 *p = vfunc_10()->mUnk_00;
    while (p != NULL) {
        if (p->mUnk_4a0 != 3) {
            if (p->vfunc_36() == 0 || (p->mUnk_418 & 0x10) != 0) {
                return 0;
            }
        }
        p = p->mUnk_490;
    }
    return 1;
}

int MapSnatch::func_0204e8bc() {
    return func_0202c794((Unk020346f0C *) &mUnk_1924);
}

void MapSnatch::func_0204e8d4() {
    Map::vfunc_9();
}

void MapSnatch::func_0204e8e0() {
    mUnk_19f8.x = mUnk_0324 << 12;
    mUnk_19f8.y = 0;
    mUnk_19f8.z = 0x78000;
    mUnk_19ec = data_020f44bc->func_02047d24(&mUnk_19f8);
}
#pragma thumb on

#pragma thumb off

struct Unk0204e0a4C {
    Vec3 m;
};

void func_0204e0a4(MapSnatch *a) {
    Unk020b2bfc x;
    Vec3 d;
    Vec3 e;
    Unk0204e0a4A b[32];
    Unk0204e0a4B c[19];
    s32 i;
    s32 o;
    s32 j4;
    s32 m2;
    s32 j;
    s32 l;
    s32 m;
    s32 r;
    s32 n;
    s32 p;
    s32 s;
    s32 o1;
    s32 v9;
    s32 l0;
    s32 z;
    s32 t2;
    s32 j1;
    s32 m1;
    x.mUnk_00 = 1;
    x.mUnk_04 = 1;
    if (a->mUnk_1cb8 == 0) {
        return;
    }
    n = 0;
    r = -1;
    for (i = 0; i < a->mUnk_1cb8; i++) {
        if (a->mUnk_1cbc[i].mUnk_00 == 0) {
            continue;
        }
        if (a->mUnk_1cbc[i].mUnk_12 != 0) {
            r = i;
            continue;
        }
        for (j = 0; j < n; j++) {
            UnkStruct_020346f0 *v = b[j].mUnk_00;
            if (v->vfunc_33() > a->mUnk_1cbc[i].mUnk_00->vfunc_33()) {
                break;
            }
            if (v->vfunc_33() == a->mUnk_1cbc[i].mUnk_00->vfunc_33()) {
                if (v->vfunc_5() > a->mUnk_1cbc[i].mUnk_00->vfunc_5()) {
                    break;
                }
            }
        }
        for (l = n; l > j; l--) {
            b[l].mUnk_00 = b[l - 1].mUnk_00;
            b[l].mUnk_04 = b[l - 1].mUnk_04;
            b[l].mUnk_06 = b[l - 1].mUnk_06;
            b[l].mUnk_08 = b[l - 1].mUnk_08;
            b[l].mUnk_0a = b[l - 1].mUnk_0a;
        }
        b[j].mUnk_00 = a->mUnk_1cbc[i].mUnk_00;
        b[j].mUnk_06 = i;
        b[j].mUnk_04 = b[j].mUnk_00->mUnk_368 + 4;
        n++;
    }
    v9 = 0;
    if (n > 0) {
        c[0].mUnk_06 = 0;
        c[0].mUnk_00 = b[0].mUnk_00->vfunc_33();
        for (j = 1; j < n; j++) {
            UnkStruct_020346f0 *v = b[j].mUnk_00;
            if (c[v9].mUnk_00 != v->vfunc_33()) {
                c[v9].mUnk_07 = j - 1;
                v9++;
                c[v9].mUnk_06 = j;
                c[v9].mUnk_00 = v->vfunc_33();
            }
        }
        c[v9].mUnk_07 = n - 1;
        v9++;
    }
    for (j1 = 0; j1 < v9; j1++) {
        s32 q = c[j1].mUnk_07;
        q -= c[j1].mUnk_06;
        l0 = q + 1;
        if (l0 == 1) {
            Unk0204e0a4A *u = &b[c[j1].mUnk_06];
            u->mUnk_08 = u->mUnk_04;
            u->mUnk_0a = func_020b2bb8(&x, 18);
        } else {
            for (s32 m0 = 0; m0 < l0; m0++) {
                if (m0 & 1) {
                    b[m0 + c[j1].mUnk_06].mUnk_0a = 18;
                } else {
                    b[m0 + c[j1].mUnk_06].mUnk_0a = -18;
                }
            }
            b[c[j1].mUnk_06].mUnk_08 = ((Unk0204e0a4A *) b)[c[j1].mUnk_06].mUnk_04;
            for (s32 m0 = 1; m0 < l0; m0++) {
                Unk0204e0a4A *v;
                Unk0204e0a4A *u;
                u = &b[m0 + c[j1].mUnk_06];
                v = &b[m0 + c[j1].mUnk_06 - 1];
                s32 y = u->mUnk_04;
                z = v->mUnk_04;
                s32 w = z + y;
                s32 t;
                if (z < y) {
                    z = y;
                }
                if (w > 36) {
                    t = FX_Sqrt((w * w << 12) - 0x510000) >> 12;
                    if (t < z) {
                        t = z;
                    }
                } else {
                    t = z;
                }
                u->mUnk_08 = t + v->mUnk_08;
            }
        }
        c[j1].mUnk_04 = (b[c[j1].mUnk_07].mUnk_08 + b[c[j1].mUnk_07].mUnk_04) -
                        (b[c[j1].mUnk_06].mUnk_08 - b[c[j1].mUnk_06].mUnk_04);
    }
    s = 0;
    for (j = 0; j < v9; j++) {
        s += c[j].mUnk_04;
    }
    if (r != -1) {
        UnkStruct_020346f0 *v = a->mUnk_1cbc[r].mUnk_00;
        b[n].mUnk_00 = v;
        b[n].mUnk_06 = r;
        b[n].mUnk_04 = v->mUnk_368 + 4;
        b[n].mUnk_08 = b[n].mUnk_04;
        b[n].mUnk_0a = 0;
        p = s >> 1;
        o1 = 0;
        for (l = 0; l < v9; l++) {
            o1 += c[l].mUnk_04;
            if (o1 > p) {
                break;
            }
        }
        for (m = v9; m > l; m--) {
            c[m].mUnk_00 = c[m - 1].mUnk_00;
            c[m].mUnk_04 = c[m - 1].mUnk_04;
            c[m].mUnk_06 = c[m - 1].mUnk_06;
            c[m].mUnk_07 = c[m - 1].mUnk_07;
        }
        c[l].mUnk_00 = 0;
        c[l].mUnk_04 = b[n].mUnk_04 << 1;
        c[l].mUnk_06 = n;
        c[l].mUnk_07 = n;
        v9++;
    }
    s = 0;
    for (j = 0; j < v9; j++) {
        m1 = c[j].mUnk_06;
        s32 t = c[j].mUnk_07;
        for (; m1 <= t; m1++) {
            b[m1].mUnk_08 += 2;
        }
        c[j].mUnk_04 += 4;
        s += c[j].mUnk_04;
    }
    if (s > 224) {
        o = 0xe0000 / s;
        p = 0x2000;
    } else if (s >= 128) {
        p = ((256 - s) >> 1) << 9;
        o = 0x1000;
    } else {
        o = 0x80000 / s;
        p = 0x8000;
    }
    *(Unk0204e0a4C *) &d = *(Unk0204e0a4C *) &a->mUnk_19ec;
    d.x += 0x1000;
    d.z += 0x60800;
    d.x += p;
    d.z += 0xb400;
    for (j4 = 0; j4 < v9; j4++) {
        m2 = c[j4].mUnk_06;
        t2 = c[j4].mUnk_07;
        for (; m2 <= t2; m2++) {
            *(Unk0204e0a4C *) &e = *(Unk0204e0a4C *) &d;
            s32 g = b[m2].mUnk_08 << 9;
            e.x += MUL_FIXED12_ROUNDED(g, o);
            e.z -= b[m2].mUnk_0a << 9;
            s32 q = b[m2].mUnk_06;
            a->mUnk_1cbc[q].mUnk_00->vfunc_74(&e);
            Vec3 *w = &a->mUnk_1cbc[q].mUnk_04;
            *w = e;
        }
        s32 g = c[j4].mUnk_04 << 9;
        d.x += MUL_FIXED12_ROUNDED(g, o);
    }
}
#pragma thumb on

#pragma thumb off

s32 func_0204ccf4() {
    return -1;
}

int func_0204ccfc(MapSnatch *a) {
    s32 n = 0;
    s32 i;
    s32 c = a->mUnk_1cb8;
    for (i = 0; i < c; i++) {
        UnkStruct_020346f0 *p = a->mUnk_1cbc[i].mUnk_00;
        if (p != NULL) {
            if ((p->mUnk_418 & 0x3e0) != 0 || a->mUnk_1cbc[i].mUnk_14 == 0) {
                n++;
            }
        }
    }
    return n;
}

void func_0204cd5c(MapSnatch *a) {
    if (a->mUnk_1cb4 != 0) {
        UnkStruct_020346f0 *p = a->vfunc_10()->mUnk_00;
        while (p != NULL) {
            if (p->mUnk_4a0 != 3) {
                if ((p->mUnk_418 & 0x10) != 0) {
                    p->func_020429b8(a->mUnk_1cb4);
                }
            }
            p = p->mUnk_490;
        }
    }
}

void func_0204cdc8(MapSnatch *a) {
    s32 v = a->mUnk_1bc0;
    if (v <= 0) {
        v = a->mUnk_1bc4;
        if (v <= 0) {
            v = 0;
        }
    }
    reg_G2_BG3CNT |= 0x40;
    func_020b66c8(data_020f5008, 0x5d, v, v);
}

int func_0204ce20(MapSnatch *a) {
    return a->mUnk_1b30 != 0;
}

void func_0204ce38(MapSnatch *a) {
    if (func_0204ce20(a) == 0) {
        return;
    }
    if (a->mUnk_1b30 == 1) {
        func_020a5f58(data_020f4fb4, 0);
        func_020a5cac(data_020f4fb8, 0);
        data_020f1908 = 1;
        data_020f1904 = 0;
        func_020a5d28(data_020f4fb8, 0x204b);
        func_020201cc(data_020f18c8, 10);
        a->mUnk_1b30 = 2;
        a->mUnk_1b32 = 0;
    } else if (a->mUnk_1b30 == 2) {
        if (func_02020278(data_020f18c8) != 0) {
            if (a->mUnk_1b32 > 70) {
                func_020202dc(data_020f18c8, 20);
                a->mUnk_1b30 = 3;
            }
        }
    } else if (a->mUnk_1b30 == 3) {
        if (func_02020278(data_020f18c8) != 0) {
            data_020f1908 = 1;
            data_020f1904 = 1;
            a->mUnk_1b30 = 0;
        }
    }
    a->mUnk_1b32++;
}

void func_0204cf80(MapSnatch *a) {
    if (a->mUnk_1b23 != 0) {
        s32 d = a->mUnk_1b28 - a->mUnk_1b24;
        if (d > 0x1800) {
            a->mUnk_1b24 = a->mUnk_1b24 + 0x1800;
        } else if (d < -0x1800) {
            a->mUnk_1b24 = a->mUnk_1b24 - 0x1800;
        } else {
            a->mUnk_1b24 = a->mUnk_1b28;
            a->mUnk_1b23 = 0;
        }
        a->mUnk_1bc0 = a->mUnk_1b24 >> 12;
    } else {
        a->mUnk_1bc0 = 0;
    }
}

void func_0204cff8(MapSnatch *a) {
    a->mUnk_1b23 = 1;
    a->mUnk_1b28 = 0xf000;
}

void func_0204d010(MapSnatch *a) {
    a->mUnk_1b23 = 1;
    a->mUnk_1b28 = 0;
}

void MapSnatch::func_0204d028() {
    mUnk_1b10 = 0;
    func_0204d058(this);
}

void MapSnatch::func_0204d040() {
    mUnk_1b10 = 1;
    func_0204d058(this);
}

void func_0204d058(MapSnatch *a) {
    s32 c;
    s32 d;
    s32 e;
    s32 n;
    UnkStruct_020346f0 *p;
    s32 f = a->mUnk_1b10;
    e = a->mUnk_1b13;
    if (f != 0) {
        c = 1;
        d = c;
    } else {
        if (a->mUnk_1930 != 0) {
            c = 0;
        } else {
            c = 1;
        }
        d = 0;
        e = d;
    }
    n = 0;
    for (p = (UnkStruct_020346f0 *) a->mUnk_1924.mUnk_00; p != NULL; p = p->mUnk_490) {
        if ((p->mUnk_418 & 0x10) != 0) {
            if (p->mUnk_636 != 0 && p->func_02043f8c() != 0) {
                continue;
            }
            if (p->vfunc_36() != 0) {
                continue;
            }
            if (p->mUnk_660 != 0) {
                continue;
            }
            if (func_02040198(p) == 0) {
                n = 1;
                break;
            }
        }
    }
    if (n == 0) {
        c = 1;
        d = c;
    }
    if (a->mUnk_1b07 != 0) {
        c = 1;
    }
    if (a->mUnk_1b08 != 0) {
        d = 1;
    }
    if (a->mUnk_1b0e == 0) {
        c = 1;
    }
    if (a->mUnk_1b0d == 0) {
        d = 1;
    }
    if (a->mUnk_1b0f == 0) {
        e = 1;
    }
    if (a->mUnk_1afe != 0) {
        e = 1;
        d = e;
        c = e;
    }
    if (a->mUnk_1b06 != 0) {
        e = 1;
        d = e;
        c = e;
    }
    if (func_020490d8(a) != 0) {
        e = 1;
        d = e;
        c = e;
    }
    if (func_0209abc0(6) == 0) {
        d = 1;
    }
    if (a->vfunc_39() > 0 || c == 0) {
        if (data_020f4724->mUnk_09c != 0) {
            data_020f4724->mUnk_09c->vfunc_17(19, 0);
        }
    } else {
        if (data_020f4724->mUnk_09c != 0) {
            data_020f4724->mUnk_09c->vfunc_17(19, 1);
        }
    }
    if (a->mUnk_1b11 != c) {
        if (c != 0) {
            if (data_020f4724->mUnk_09c != 0) {
                data_020f4724->mUnk_09c->vfunc_13(18);
            }
        } else {
            if (data_020f4724->mUnk_09c != 0) {
                data_020f4724->mUnk_09c->vfunc_12(18);
            }
        }
        a->mUnk_1b11 = c;
    }
    if (a->mUnk_1b12 != d) {
        if (d != 0) {
            if (data_020f4724->mUnk_09c != 0) {
                data_020f4724->mUnk_09c->vfunc_13(19);
            }
        } else {
            if (data_020f4724->mUnk_09c != 0) {
                data_020f4724->mUnk_09c->vfunc_12(19);
            }
        }
        a->mUnk_1b12 = d;
    }
    if (a->mUnk_1b13 != e) {
        if (e != 0) {
            if (data_020f4724->mUnk_09c != 0) {
                data_020f4724->mUnk_09c->vfunc_11(12);
            }
        } else {
            if (data_020f4724->mUnk_09c != 0) {
                data_020f4724->mUnk_09c->vfunc_10(12);
            }
        }
        a->mUnk_1b13 = e;
    }
}

void func_0204d38c() {}

void func_0204d390() {}

void func_0204d394(MapSnatch *a) {
    s32 i;
    for (i = 0; i < a->mUnk_1cb8; i++) {
        UnkStruct_020346f0 *p = a->mUnk_1cbc[i].mUnk_00;
        if (p != NULL && a->mUnk_1cbc[i].mUnk_12 == 0) {
            if (p != NULL) {
                p->func_020433dc();
            }
        }
    }
}

void func_0204d3f4(MapSnatch *a) {
    s32 b[18];
    s32 f;
    s32 i;
    s32 j;
    s32 s;
    s32 m;
    s32 t;
    UnkStruct_020346f0 *p;
    if (a->mUnk_1cb0 != -1) {
        return;
    }
    if (a->mUnk_1b20 > 0) {
        a->mUnk_1b20--;
        return;
    }
    f = 0;
    for (j = 0; j < 18; j++) {
        b[j] = 0;
    }
    for (i = 0; i < a->mUnk_1cb8; i++) {
        if (a->mUnk_1cbc[i].mUnk_12 == 0) {
            if (a->mUnk_1cbc[i].mUnk_00 != NULL) {
                u32 k = a->mUnk_1cbc[i].mUnk_00->vfunc_33();
                if (b[k] == 0) {
                    if (a->mUnk_1cbc[i].mUnk_00->func_0204334c() != 0) {
                        f = 1;
                        b[k] = f;
                    } else {
                        b[k] = 2;
                    }
                }
            }
        }
    }
    t = a->mUnk_1b1c;
    s = t;
    if (f != 0) {
        for (m = 0; m < 18; m++) {
            s++;
            if (s == 18) {
                s = 0;
            }
            if (b[s] == 1) {
                break;
            }
        }
        if (s == t) {
            if (b[s] != 1) {
                f = 0;
            }
        }
    }
    if (f != 0) {
        a->mUnk_1b1c = s;
        a->mUnk_1b20 = 300;
        for (i = 0; i < a->mUnk_1cb8; i++) {
            if (a->mUnk_1cbc[i].mUnk_12 == 0) {
                p = a->mUnk_1cbc[i].mUnk_00;
                if (p != NULL) {
                    if (a->mUnk_1b1c == p->vfunc_33()) {
                        p->func_020433fc();
                    } else {
                        p->func_020433dc();
                    }
                }
            }
        }
    } else {
        func_0204d394(a);
    }
}

void func_0204d5e0(MapSnatch *a) {
    data_020f18c8->vfunc_92(0, 0);
    a->mUnk_1b79 = 0;
}

void func_0204d618(MapSnatch *a) {
    a->mUnk_1ba2 = 0;
    a->vfunc_79();
    data_020f1878->mUnk_54.mUnk_01 = 1;
    func_0204a894(a, 0);
    func_0204ff28(a, 0, 30);
    data_020f18c8->vfunc_92(a->mUnk_1b80, 0);
}

void func_0204d690(MapSnatch *a) {
    a->mUnk_1ba2 = 0;
    UnkStruct_020f1878 *g = data_020f1878;
    Unk02001af4 *q;
    g->mUnk_54.mUnk_00 = 0;
    q = &g->mUnk_54;
    q->mUnk_01 = q->mUnk_00;
    func_02065ac4(&a->mUnk_1948);
    a->mUnk_1b78 = 0;
}

void func_0204d6e0(MapSnatch *a) {
    s32 i;
    UnkStruct_020346f0 *p;
    for (i = 0; i < 8; i++) {
        if (func_02007818(&a->mUnk_1bc8[i])) {
            p = func_02007818(&a->mUnk_1bc8[i]) ? (UnkStruct_020346f0 *) a->mUnk_1bc8[i].mUnk_00.mUnk_00 : 0;
            if (p != NULL) {
                if ((p->mUnk_418 & 0x10) != 0) {
                    if (p->mUnk_636 == 0) {
                        if (p->vfunc_36() == 0) {
                            p->vfunc_29();
                        }
                    }
                }
            }
        }
    }
}

void func_0204d780(MapSnatch *a) {
    a->mUnk_1ba2 = 0;
    a->vfunc_79();
    data_020f1878->mUnk_54.mUnk_01 = 1;
    func_02065784(&a->mUnk_1948, 7);
}

void func_0204d7cc(MapSnatch *a) {
    Unk02040018S s;
    Vec3 v = a->mUnk_19ec;
    Unk02003260A *p;
    v.x -= 0x2000;
    v.z += 0xc000;
    s.mUnk_00 = a->mUnk_1cbc[a->mUnk_1cb0].mUnk_14;
    s.mUnk_04 = 3;
    s.mUnk_08 = 0;
    s.mUnk_0c.x = v.x;
    s.mUnk_0c.y = v.y;
    s.mUnk_0c.z = v.z;
    s.mUnk_18 = 0x3244;
    s.mUnk_24 = 0;
    s.mUnk_26 = -1;
    s.mUnk_28 = a->mUnk_1af0;
    s.mUnk_2c = 0;
    s.mUnk_2a = 0;
    p = func_020038b0(data_020f1884);
    if (p != 0) {
        p = func_0202d20c(p, &s, (Unk02040018E *) a);
    }
    a->mUnk_1b70 = (Unk02049e1cF *) p;
    ((UnkStruct_020346f0 *) a->mUnk_1b70)->func_02043444();
    a->vfunc_52(1);
    a->vfunc_54(1);
    func_020494e8(a, 0);
}

void func_0204d8e0(MapSnatch *a) {
    s32 i;
    for (i = 0; i < a->mUnk_1cb8; i++) {
        UnkStruct_020346f0 *p = a->mUnk_1cbc[i].mUnk_00;
        if (p != NULL) {
            if (a->mUnk_1cbc[i].mUnk_12 != 0) {
                if (data_020f4724->mUnk_0b4.mUnk_10a > 0) {
                    p->func_020433fc();
                } else {
                    p->func_020433dc();
                }
            } else {
                p->func_020433dc();
            }
        }
    }
    a->mUnk_1b20 = 0;
}

void func_0204d968(MapSnatch *a) {
    Unk02040018S s;
    Vec3 v = a->mUnk_19ec;
    Unk02003260A *p;
    v.x -= 0x2000;
    v.z += 0xc000;
    s.mUnk_00 = a->mUnk_1cbc[a->mUnk_1cb0].mUnk_14;
    s.mUnk_04 = 3;
    s.mUnk_08 = 0;
    s.mUnk_0c.x = v.x;
    s.mUnk_0c.y = v.y;
    s.mUnk_0c.z = v.z;
    s.mUnk_18 = 0x3244;
    s.mUnk_24 = 0;
    s.mUnk_26 = -1;
    s.mUnk_28 = a->mUnk_1af0;
    s.mUnk_2c = 0;
    s.mUnk_2a = 0;
    p = func_020038b0(data_020f1884);
    if (p != 0) {
        p = func_0202d20c(p, &s, (Unk02040018E *) a);
    }
    a->mUnk_1b70 = (Unk02049e1cF *) p;
    ((UnkStruct_020346f0 *) a->mUnk_1b70)->func_02043474();
    a->mUnk_1b82 = data_020f4724->mUnk_204;
    a->mUnk_1b84 = ((UnkStruct_020346f0 *) a->mUnk_1b70)->func_020342c8();
    func_020707e8((Unk020707e8 *) data_020f4724);
    a->vfunc_52(1);
    a->vfunc_54(1);
    func_020494e8(a, 1);
}

void func_0204dab4(MapSnatch *a) {
    Unk02040018S s;
    Vec3 v = a->mUnk_19ec;
    Unk02003260A *p;
    v.x -= 0x2000;
    v.z += 0xc000;
    s.mUnk_00 = a->mUnk_1cbc[a->mUnk_1cb0].mUnk_14;
    s.mUnk_04 = 3;
    s.mUnk_08 = 0;
    s.mUnk_0c.x = v.x;
    s.mUnk_0c.y = v.y;
    s.mUnk_0c.z = v.z;
    s.mUnk_18 = 0x3244;
    s.mUnk_24 = 0;
    s.mUnk_26 = -1;
    s.mUnk_28 = a->mUnk_1af0;
    s.mUnk_2c = 0;
    s.mUnk_2a = 0;
    p = func_020038b0(data_020f1884);
    if (p != 0) {
        p = func_0202d20c(p, &s, (Unk02040018E *) a);
    }
    a->mUnk_1b70 = (Unk02049e1cF *) p;
    ((UnkStruct_020346f0 *) a->mUnk_1b70)->func_020434a4();
    func_020707e8((Unk020707e8 *) data_020f4724);
    a->vfunc_52(1);
    a->vfunc_54(1);
    func_020494e8(a, 1);
}

void func_0204dbd8(MapSnatch *a) {
    Unk02040018S s;
    Vec3 v = a->mUnk_19ec;
    Unk02003260A *p;
    v.x -= 0x2000;
    v.z += 0xc000;
    s.mUnk_00 = a->mUnk_1cbc[a->mUnk_1cb0].mUnk_14;
    s.mUnk_04 = 3;
    s.mUnk_08 = 0;
    s.mUnk_0c.x = v.x;
    s.mUnk_0c.y = v.y;
    s.mUnk_0c.z = v.z;
    s.mUnk_18 = 0x3244;
    s.mUnk_24 = 0;
    s.mUnk_26 = -1;
    s.mUnk_28 = a->mUnk_1af0;
    s.mUnk_2c = 0;
    s.mUnk_2a = 0;
    p = func_020038b0(data_020f1884);
    if (p != 0) {
        p = func_0202d20c(p, &s, (Unk02040018E *) a);
    }
    a->mUnk_1b70 = (Unk02049e1cF *) p;
    ((UnkStruct_020346f0 *) a->mUnk_1b70)->func_0204350c(data_020f4724->mUnk_0b4.mUnk_10a);
    func_0207082c(data_020f4724, 0);
    func_02070820(data_020f4724, 0);
    a->vfunc_52(1);
    a->vfunc_54(1);
    func_020494e8(a, 0);
}

void func_0204dd20(MapSnatch *a) {
    s32 i;
    for (i = 0; i < a->mUnk_1cb8; i++) {
        if (a->mUnk_1cbc[i].mUnk_12 != 0) {
            Unk02049e1cB *e = &a->mUnk_1cbc[i];
            if (a->mUnk_1cbc[i].mUnk_00 != NULL) {
                a->mUnk_1cbc[i].mUnk_00->mUnk_418 |= 4;
            }
            e->mUnk_00 = (UnkStruct_020346f0 *) func_0204e954(a, a->mUnk_1cbc[i].mUnk_14, &a->mUnk_1cbc[i].mUnk_04,
                                                              (Unk02003260A *) 0);
            return;
        }
    }
}

void func_0204dda8(MapSnatch *a) {
    s32 i;
    Unk0204efa8A s;
    for (i = 0; i < 8; i++) {
        if (func_02007818(&a->mUnk_1bc8[i])) {
            if (a->mUnk_1bc8[i].mUnk_0e == 0) {
                UnkStruct_020346f0 *p =
                    func_02007818(&a->mUnk_1bc8[i]) ? (UnkStruct_020346f0 *) a->mUnk_1bc8[i].mUnk_00.mUnk_00 : 0;
                if (p->vfunc_36() != 0) {
                    if ((p->mUnk_418 & 0x10) == 0) {
                        if (a->mUnk_1bc8[i].mUnk_0c == 0) {
                            if (a->mUnk_1bc8[i].mUnk_0d != 0) {
                                a->mUnk_1bc8[i].mUnk_0e = 1;
                                if (a->mUnk_1b0c != 0) {
                                    if (p->vfunc_33() != 0) {
                                        s.mUnk_2e = 0;
                                        s.mUnk_28 = 0;
                                        s.mUnk_27 = 0;
                                        s.mUnk_29 = 0;
                                        s.mUnk_30 = 1;
                                        s.mUnk_134[0].mUnk_00 = p->vfunc_5();
                                        a->vfunc_43(&s);
                                        return;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void func_0204dee8(MapSnatch *a) {
    if (a->vfunc_77() != 0) {
        if (a->mUnk_1aff != 0) {
            if (a->mUnk_1b18 < 0x014996ff) {
                a->mUnk_1b18 = a->mUnk_1b18 + 1;
            }
        } else {
            if (a->mUnk_1b18 != 0) {
                a->mUnk_1b18 = a->mUnk_1b18 - 1;
            }
        }
    }
}

int MapSnatch::func_0204df44() {
    return mUnk_1aec == 2;
}

int MapSnatch::func_0204df5c() {
    if (mUnk_1b00 != 0) {
        if (mUnk_1b01 != 0) {
            return 1;
        }
    }
    return 0;
}

int MapSnatch::func_0204df84() {
    if (mUnk_1b00 != 0) {
        if (mUnk_1b01 != 0) {
            return 1;
        }
    }
    return 0;
}

int MapSnatch::func_0204dfac() {
    s32 n = 0;
    s32 i = 0;
    for (; i < 8; i++) {
        if (func_02007818(&mUnk_1c48[i])) {
            n++;
        }
    }
    return n;
}

int MapSnatch::func_0204dff4() {
    s32 n = 0;
    s32 i = 0;
    for (; i < 8; i++) {
        if (func_02007818(&mUnk_1bc8[i])) {
            if (mUnk_1bc8[i].mUnk_0e == 0) {
                n++;
            }
        }
    }
    return n;
}

int MapSnatch::func_0204e050() {
    s32 n = 0;
    s32 i;
    s32 c = mUnk_1cb8;
    for (i = 0; i < c; i++) {
        if (mUnk_1cbc[i].mUnk_00 != NULL || mUnk_1cbc[i].mUnk_12 != 0) {
            n++;
        }
    }
    return n;
}
#pragma thumb on

#pragma thumb off

static inline Unk020194b0 *func_0204ac68_inline(s16 a) {
    return data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a];
}

int MapSnatch::func_0204ac68() {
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
    Map::vfunc_2();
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
            if (func_02020278((MenuClearChecker *) data_020f18c8) != 0) {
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
                ((Unk02049e1cE *) &mUnk_1b38)->vfunc_2(29);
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
            if (func_02020278((MenuClearChecker *) data_020f18c8) != 0) {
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
                ((Unk02049e1cE *) &mUnk_1b38)->vfunc_2(31);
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
            if (p == 0 || p->func_02042ea4() != 0) {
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
                q->func_02042eb8();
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
                    func_020273bc((CaptureLine *) mUnk_19e8, mUnk_1cb4, c, d);
                    mUnk_1b76 = 1;
                } else {
                    c = q->vfunc_34();
                    d = q->vfunc_35();
                    func_020273bc((CaptureLine *) mUnk_19e8, mUnk_1cb4, c, d);
                }
                mUnk_1ba2 = 40;
                mUnk_1aec = 7;
            }
            break;
        case 15:
            mUnk_1b01 = 0;
            if (((UnkStruct_020346f0 *) mUnk_1b70)->func_020434f8() != 0) {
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
            if (((UnkStruct_020346f0 *) mUnk_1b70)->func_02043490() != 0) {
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
            if (((UnkStruct_020346f0 *) mUnk_1b70)->func_02043460() != 0) {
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
            if (((UnkStruct_020346f0 *) mUnk_1b70)->func_02043430() != 0) {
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
                        } else if (mUnk_1b98 == 0 || func_0201979c(func_0204ac68_inline(mUnk_1af0)) == 0) {
                            func_0204eb14(this, 0x12e0014, 0, mUnk_1b98, 0);
                        } else {
                            func_0204eb14(this, 0x12e000a, 0, mUnk_1b98, 0);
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
                s32 n = func_0204f568(mUnk_1af0);
                s32 i = mUnk_1cb8 - 1;
                while (n > 0) {
                    if (mUnk_1cbc[i].mUnk_00 != 0) {
                        if (func_020177fc(&data_020f18ac->mUnk_60dc[mUnk_1af0], mUnk_1cbc[i].mUnk_10) != 0) {
                            n = n - 1;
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
                UnkStruct_020346f0 *n = 0;
                for (s32 i = 0; i < mUnk_1cb8; i++) {
                    p = mUnk_1cbc[i].mUnk_00;
                    if (p != 0) {
                        if ((p->mUnk_418 & 0x3e0) != 0) {
                            if (n == 0) {
                                n = p;
                            } else {
                                n = 0;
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
                if (n != 0) {
                    func_0204ea98(this, 0x12e0006, n->vfunc_12());
                } else {
                    func_0204ea98(this, 0x12e0007, 0);
                }
                mUnk_1aec = 28;
            }
            break;
        case 28: {
            s32 n = 0;
            for (s32 i = 0; i < mUnk_1cb8; i++) {
                if (mUnk_1cbc[i].mUnk_00 != 0) {
                    if (mUnk_1cbc[i].mUnk_14 == 0) {
                        if (mUnk_1cbc[i].mUnk_00->vfunc_30() == 0) {
                            n = 1;
                            break;
                        }
                    }
                }
            }
            if (n == 0) {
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
        }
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
        ((ZSortCamera *) data_020f44bc->mUnk_6f18)->func_02053adc(&v, 0);
    }
    if (mUnk_1aec == 2 || mUnk_1aec == 8 || mUnk_1aec == 19 || mUnk_1aec == 21 || mUnk_1aec == 22 || mUnk_1aec == 29) {
        func_0205f42c(&mUnk_0374);
    }
    func_0204cf80(this);
    func_0204ce38(this);
    func_0204dee8(this);
    for (s32 i = 0; i < 8; i++) {
        if (func_02007818(&mUnk_1c48[i]) != 0) {
            UnkStruct_020346f0 *r2 =
                func_02007818(&mUnk_1c48[i]) ? (UnkStruct_020346f0 *) mUnk_1c48[i].mUnk_00.mUnk_00 : 0;
            if (r2->mUnk_660 != 0) {
                if (mUnk_1b03 != 0) {
                    s32 j2 = mUnk_1c48[i].mUnk_08;
                    s32 k2 = mUnk_1c48[i].mUnk_0a;
                    s32 c2 = r2->mUnk_728 - 1;
                    s32 d2 = r2->mUnk_72c;
                    if (c2 < 0) {
                        c2 = 0;
                    } else if (c2 > 10) {
                        c2 = 10;
                    }
                    e = c2 * 60 + k2;
                    e = mUnk_1b18 + e;
                    if ((u32) e < 0x14996ff) {
                        mUnk_1b18 = e;
                    } else {
                        mUnk_1b18 = 0x14996ff;
                    }
                    if (d2 > 1) {
                        mUnk_1b48->func_02028da8(r2->vfunc_76(), d2);
                        j2 = j2 * d2;
                    }
                    if (j2 > 0) {
                        data_020f18c8->vfunc_26(mUnk_1af0, j2);
                    }
                }
                func_02007830(&mUnk_1c48[i].mUnk_00, 0);
            }
        }
    }
    return 0;
}
#pragma thumb on

#pragma thumb off

int func_0204ac28(MapSnatch *a) {
    if (a->mUnk_1afc != 0) {
        if (a->mUnk_1ba0 % 5 > 0) {
            return 1;
        }
    }
    return 0;
}
#pragma thumb on

#pragma thumb off

s32 MapSnatch::vfunc_3() {
    s32 r;
    s32 b;
    func_0204eb94(this);
    r = vfunc_2();
    func_0204a874(this);
    if (func_0204ac28(this) != 0) {
        return r;
    }
    if (func_0204ce20(this) != 0) {
        return r;
    }
    if (func_020490d8(this) != 0) {
        if (mUnk_1afd != 0) {
            if (func_0204a85c(this) == 0) {
                func_02022078(mUnk_19e8);
            }
        }
        return r;
    }
    if (mUnk_1a31 != 0) {
        func_0206c054(&mUnk_19b0);
    } else {
        func_02054598(mUnk_19dc);
        if (mUnk_19e0 != 0) {
            func_02054598(mUnk_19e0);
        }
        if (mUnk_1b2f != 0) {
            func_0202c984((Unk020346f0C *) &mUnk_1b4c);
            func_0202c90c((Unk020346f0C *) &mUnk_1b4c);
            func_0202c8e0((Unk020346f0C *) &mUnk_1b4c);
        } else {
            b = 1;
            if (mUnk_1aec == 19) {
                b = 0;
            }
            if (b != 0) {
                func_0202c984((Unk020346f0C *) &mUnk_1924);
            }
            if (b != 0) {
                func_0202c984((Unk020346f0C *) &mUnk_1b4c);
            }
            func_0206c054(&mUnk_19b0);
            func_020649c4(&data_020f44b8);
            func_02065244(&mUnk_0798);
            func_020657c4(&mUnk_1948);
            if (b != 0) {
                func_0202c90c((Unk020346f0C *) &mUnk_1924);
            }
            if (b != 0) {
                func_0202c90c((Unk020346f0C *) &mUnk_1b4c);
            }
            if (b != 0) {
                func_0202c8e0((Unk020346f0C *) &mUnk_1924);
            }
            if (b != 0) {
                func_0202c8e0((Unk020346f0C *) &mUnk_1b4c);
            }
            if (mUnk_1aec == 2 || mUnk_1aec == 8 || mUnk_1aec == 19 || mUnk_1aec == 21 || mUnk_1aec == 22 ||
                mUnk_1aec == 29) {
                if (mUnk_1afd != 0) {
                    if (func_0204a85c(this) == 0) {
                        func_02022078(mUnk_19e8);
                    }
                }
            }
        }
        func_02048fa8(this);
    }
    return r;
}

void MapSnatch::vfunc_6() {
    CaptureLine *p;
    func_0204d058(this);
    if (func_0204ac28(this) != 0) {
        return;
    }
    if (func_0204ce20(this) != 0) {
        return;
    }
    if (func_020490d8(this) != 0) {
        return;
    }
    if (mUnk_1b2f != 0) {
        func_0202c938((Unk020346f0C *) &mUnk_1b4c);
    } else {
        func_0202c938((Unk020346f0C *) &mUnk_1924);
        func_0206c018(&mUnk_19b0);
    }
    func_0205f37c(&mUnk_0374);
    if (mUnk_1b48 != 0) {
        func_02028d8c((Unk02028d70 *) mUnk_1b48);
    }
    if (mUnk_1aec == 2 || mUnk_1aec == 8 || mUnk_1aec == 19 || mUnk_1aec == 21 || mUnk_1aec == 22 || mUnk_1aec == 29) {
        if (mUnk_1afd != 0) {
            p = mUnk_19e8;
            func_02028320(&p->mUnk_5b48);
            func_02066a68(&p->mUnk_55cc);
            func_02066a68(&p->mUnk_5888);
        }
    }
}

void func_0204a894(MapSnatch *a, s32 b) {
    if (b != 0) {
        if (a->mUnk_1af2 == 0) {
            a->mUnk_1af2 = 1;
        }
    } else {
        a->mUnk_1af2 = 0;
    }
}

void func_0204a874(MapSnatch *a) {
    if (a->mUnk_1af2 != 0) {
        if (a->mUnk_1af2 < 20) {
            a->mUnk_1af2++;
        }
    }
}

s32 func_0204a85c(MapSnatch *a) {
    return a->mUnk_1af2 == 20;
}

s32 func_0204a7fc(MapSnatch *a) {
    if (a->mUnk_1aec == 2 || a->mUnk_1aec == 8 || a->mUnk_1aec == 9 || a->mUnk_1aec == 10 || a->mUnk_1aec == 11 ||
        a->mUnk_1aec == 12 || a->mUnk_1aec == 13 || a->mUnk_1aec == 14 || a->mUnk_1aec == 29) {
        return 1;
    }
    return 0;
}

void MapSnatch::vfunc_7(ZSortCamera *a) {
    s32 x = mUnk_1a10.x >> 9;
    s32 z = mUnk_1a10.z >> 9;
    func_0204cdc8(this);
    func_0205094c(x, z);
    func_0205088c(x, z);
    func_01ffb8b4(mUnk_19dc);
    if (mUnk_19e0 != 0) {
        func_01ffb8b4(mUnk_19e0);
    }
    if (mUnk_1a28 == 0) {
        if (a->func_02053b5c(this) != 0) {
            func_020904dc(data_020f4730);
            func_0202c7cc((Unk020346f0C *) &mUnk_1924);
            func_0202c7cc((Unk020346f0C *) &mUnk_1b4c);
            func_020908d0(data_020f4730);
            a->func_02053b44();
        }
        if (a->func_02053b5c(this) != 0) {
            func_0202c880((Unk020346f0C *) &mUnk_1924);
            func_0202c880((Unk020346f0C *) &mUnk_1b4c);
            func_0206bfcc(&mUnk_19b0, 0x7fff);
            a->func_02053b44();
        }
        if (a->func_02053b5c(this) != 0) {
            func_0202c7f0((Unk020346f0C *) &mUnk_1924);
            func_0202c7f0((Unk020346f0C *) &mUnk_1b4c);
            a->func_02053b44();
        }
        if (mUnk_1aec != 1 && mUnk_1aec != 4 && mUnk_1aec != 5 && mUnk_1aec != 6 && mUnk_1aec != 7 && mUnk_1aec != 23 &&
            mUnk_1aec != 24 && mUnk_1aec != 25 && mUnk_1aec != 26 && mUnk_1aec != 27 && mUnk_1aec != 28) {
            func_0205f2cc(&mUnk_0374);
        }
        if (func_0204a7fc(this) != 0) {
            if (mUnk_1afd != 0) {
                ((Unk02022808F *) mUnk_19e8)->vfunc_04();
            }
        }
        if (func_0204a7fc(this) != 0) {
            func_02048e28(this);
            if (mUnk_1afd != 0) {
                ((Unk02022808F *) mUnk_19e8)->vfunc_00();
            }
        }
        if (a->func_02053b5c(this) != 0) {
            if (mUnk_1b48 != 0) {
                func_02028d70((Unk02028d70 *) mUnk_1b48);
            }
            a->func_02053b44();
        }
        func_02050970();
    }
}

int func_0204a378(MapSnatch *a, s32 b) {
    s32 r8;
    UnkStruct_020346f0 *p;
    s32 r6;
    s32 r5;
    s32 r4;
    s32 v;
    r8 = 1;
    if (a->mUnk_1cb0 != -1) {
        p = a->mUnk_1cbc[a->mUnk_1cb0].mUnk_00;
        r6 = 0;
        r5 = 0;
        r4 = 0xd60000;
        v = p->vfunc_33();
        if (a->mUnk_1cbc[a->mUnk_1cb0].mUnk_12 != 0) {
            v = p->vfunc_4();
            if (data_020f4724->mUnk_0b4.mUnk_10a < 1) {
                if (v == 191) {
                    r4 = 0xd6001e;
                } else if (v == 193) {
                    r4 = 0xd60020;
                }
                r8 = 0;
            } else if (v == 191) {
                r4 = 0xd6001d;
            } else if (v == 193) {
                r4 = 0xd6001f;
            }
        } else if (v == 16) {
            v = p->func_020342c8();
            if (v == 0) {
                r4 = 0xd60015;
                r8 = r6;
            } else {
                r5 = v;
                r4 = 0xd60012;
                r6 = data_020f4724->mUnk_204;
            }
        } else if (v == 9) {
            r4 = 0xd60001;
        } else if (v == 12) {
            r4 = 0xd60002;
        } else if (v == 2) {
            r4 = 0xd60003;
        } else if (v == 10) {
            r4 = 0xd60004;
        } else if (v == 4) {
            r4 = 0xd60005;
        } else if (v == 7) {
            r4 = 0xd60006;
        } else if (v == 13) {
            r4 = 0xd60007;
        } else if (v == 11) {
            r4 = 0xd6001b;
        } else if (v == 14) {
            r4 = 0xd60008;
        } else if (v == 5) {
            r4 = 0xd60021;
        } else if (v == 3) {
            r4 = 0xd60022;
        } else if (v == 6) {
            r4 = 0xd60023;
        } else if (v == 1) {
            r4 = 0xd60024;
        }
        if (b == 0) {
            func_0204eb6c(a);
            func_0204eae8(a, r4, 0, r6, r5);
        }
    }
    return r8;
}
#pragma thumb on

#pragma thumb off

int MapSnatch::func_02049e1c(UnkStruct_020346f0 *a) {
    s32 j;
    s32 i;
    s32 n;
    s32 k;
    s32 l;
    s32 m;
    s32 f;
    s32 x;
    s32 y;
    if (func_02020414(data_020f18c8) == 0) {
        return 0;
    }
    if (mUnk_1afe == 0 && mUnk_1b04 == 0 && mUnk_1b05 == 0 && mUnk_1b06 == 0) {
        if (a == 0) {
            if (mUnk_1aec == 5) {
                if (data_020f4724->mUnk_09c != 0) {
                    data_020f4724->mUnk_09c->vfunc_11(0x12);
                }
                vfunc_56(0);
                if (mUnk_1cb0 != -1) {
                    if (mUnk_1cbc[mUnk_1cb0].mUnk_00 != 0) {
                        mUnk_1cbc[mUnk_1cb0].mUnk_00->mUnk_418 &= ~0x200;
                    }
                }
                func_0204eb6c(this);
                func_0204ea7c(this);
                mUnk_1aec = 4;
            } else if (mUnk_1aec == 4) {
                if (mUnk_1cb0 != -1) {
                    if (mUnk_1cbc[mUnk_1cb0].mUnk_00 != 0) {
                        mUnk_1cbc[mUnk_1cb0].mUnk_00->mUnk_418 &= ~0x200;
                    }
                }
                func_0204eb6c(this);
                func_0204ea7c(this);
            }
            return 0;
        }
        if ((u32) (mUnk_1aec - 4) <= 1) {
            for (i = 0; i < mUnk_1cb8; i++) {
                if (mUnk_1cbc[i].mUnk_00 == a) {
                    if (mUnk_1cb0 == i) {
                        f = 1;
                    } else {
                        f = 0;
                    }
                    if (f == 0) {
                        if (mUnk_1cb0 != -1) {
                            if (mUnk_1cbc[mUnk_1cb0].mUnk_00 != 0) {
                                mUnk_1cbc[mUnk_1cb0].mUnk_00->mUnk_418 &= ~0x200;
                            }
                        }
                        a->mUnk_418 |= 0x200;
                        mUnk_1cb0 = i;
                        UnkStruct_020f18c8 *o = data_020f18c8;
                        x = a->vfunc_4();
                        y = a->vfunc_7();
                        o->vfunc_113(2, x, y, 0);
                    }
                    n = func_0204a378(this, f);
                    if (mUnk_1aec == 4) {
                        if (n != 0) {
                            func_02070aac(data_020f4724, 9, 0x80, 0x60, 0);
                            vfunc_56(1);
                            mUnk_1aec = 5;
                            if (mUnk_1cbc[i].mUnk_10 != -1) {
                                return 1;
                            }
                            return 2;
                        }
                        return 0;
                    } else if (mUnk_1aec == 5) {
                        if (n != 0) {
                            if (mUnk_1cbc[i].mUnk_10 != -1) {
                                return 1;
                            }
                            return 2;
                        }
                        if (data_020f4724->mUnk_09c != 0) {
                            data_020f4724->mUnk_09c->vfunc_11(0x12);
                        }
                        vfunc_56(0);
                        mUnk_1aec = 4;
                        return 0;
                    }
                }
            }
        } else if (mUnk_1aec == 25) {
            n = mUnk_1cb8;
            j = -1;
            for (i = 0; i < n; i++) {
                if (mUnk_1cbc[i].mUnk_00 == a) {
                    j = mUnk_1cbc[i].mUnk_10;
                    break;
                }
            }
            if (j != -1) {
                k = mUnk_1cb0;
                mUnk_1cb0 = j;
                if (func_020177fc(&data_020f18ac->mUnk_60dc[mUnk_1af0], j) == 0) {
                    a->mUnk_418 &= ~0x200;
                    mUnk_1af8 = 200;
                    mUnk_1af4 = a->vfunc_12();
                    if (mUnk_1cb0 != k) {
                        UnkStruct_020f18c8 *o = data_020f18c8;
                        l = a->vfunc_4();
                        m = a->vfunc_7();
                        o->vfunc_113(2, l, m, 0);
                    }
                    return 5;
                }
                if ((*(s32 *) &a->mUnk_418 & 0x3e0) == 0) {
                    a->mUnk_418 |= 0x200;
                    if (mUnk_1cb0 != k) {
                        UnkStruct_020f18c8 *o = data_020f18c8;
                        l = a->vfunc_4();
                        m = a->vfunc_7();
                        o->vfunc_113(2, l, m, 0);
                    }
                    return 3;
                }
                a->mUnk_418 &= ~0x200;
                data_020f18c8->vfunc_113(2, 0, 0, 0);
                func_0204ea7c(this);
                return 4;
            }
        }
    }
    return 0;
}
#pragma thumb on

#pragma thumb off

void Unk020f4724B::vfunc_17(s32 a, s32 b) {}

void MapSnatch::vfunc_33() {
    mUnk_1a31 = 0;
    vfunc_34(1);
    if (mUnk_1aec != 0) {
        return;
    }
    mUnk_1b11 = 0;
    mUnk_1b12 = 0;
    mUnk_1b13 = 1;
    if (vfunc_39() > 0 && mUnk_1b08 == 0) {
        vfunc_52(0);
    }
    if (mUnk_1b08 != 0 && data_020f4724->mUnk_09c != 0) {
        data_020f4724->mUnk_09c->vfunc_17(19, 1);
    }
    if (mUnk_1b07 == 0) {
        vfunc_54(0);
    }
    vfunc_38();
    mUnk_1aec = 2;
}

void MapSnatch::vfunc_35() {
    mUnk_1afe = 1;
    vfunc_79();
    data_020f1878->mUnk_54.mUnk_01 = 1;
    if (data_020f18c8->vfunc_65(mUnk_1af0) == 0) {
        func_0204a894(this, 1);
    }
}

s32 MapSnatch::vfunc_36() {
    return mUnk_1aec == 29;
}

void MapSnatch::vfunc_52(s32 a) {
    mUnk_1b0d = a == 0;
}

void MapSnatch::vfunc_54(s32 a) {
    if (a == 0 && mUnk_1b07 != 0) {
        return;
    }
    mUnk_1b0e = a == 0;
}

void MapSnatch::vfunc_56(s32 a) {
    mUnk_1b0f = a == 0;
}

void func_02049bf4(MapSnatch *a) {
    data_020f18c8->vfunc_45(a->mUnk_1af0, 1);
    a->mUnk_1b13 = 0;
}

void func_02049ba0(MapSnatch *a) {
    data_020f18c8->vfunc_45(a->mUnk_1af0, 0);
    a->mUnk_1b12 = 0;
    a->mUnk_1b13 = 1;
    a->vfunc_56(1);
}

void MapSnatch::vfunc_43(Unk0204efa8A *a) {
    s32 e;
    s32 j;
    s32 n;
    s32 k;
    if (a->mUnk_2e != 0) {
        Vec3 v = *(Vec3 *) &mUnk_1b88;
        for (e = 0; e < a->mUnk_2e; e++) {
            Unk02040018S s;
            Unk02003260A *p;
            s.mUnk_00 = a->mUnk_34[e].mUnk_00;
            s.mUnk_04 = 2;
            s.mUnk_08 = a->mUnk_34[e].mUnk_04;
            s.mUnk_0c.x = v.x + a->mUnk_34[e].mUnk_08;
            s.mUnk_0c.y = 0x19000;
            s.mUnk_0c.z = v.z + a->mUnk_34[e].mUnk_10;
            s.mUnk_18 = 0x3244;
            s.mUnk_24 = 0;
            s.mUnk_26 = -1;
            s.mUnk_28 = mUnk_1af0;
            s.mUnk_2c = 0;
            s.mUnk_2a = 0;
            p = func_020038b0(data_020f1884);
            if (p != 0) {
                p = func_0202d20c(p, &s, (Unk02040018E *) this);
            }
            ((UnkStruct_020346f0 *) p)->func_02043708();
            for (j = 0; j < 8; j++) {
                if (func_02007818(&mUnk_1bc8[j]) == 0) {
                    func_02007830(&mUnk_1bc8[j].mUnk_00, p);
                    mUnk_1bc8[j].mUnk_08 = a->mUnk_34[e].mUnk_18;
                    mUnk_1bc8[j].mUnk_0a = a->mUnk_34[e].mUnk_1a;
                    mUnk_1bc8[j].mUnk_0c = a->mUnk_34[e].mUnk_1c;
                    mUnk_1bc8[j].mUnk_0d = 0;
                    break;
                }
            }
        }
    }
    if (a->mUnk_30 != 0) {
        n = mUnk_1cb8;
        for (k = 0; k < a->mUnk_30; k++) {
            if (n < 32) {
                Vec3 w;
                func_020b1468(&w, 0, 0, 0);
                mUnk_1cbc[n].mUnk_00 =
                    (UnkStruct_020346f0 *) func_0204e954(this, a->mUnk_134[k].mUnk_00, &w, (Unk02003260A *) 0);
                mUnk_1cbc[n].mUnk_14 = a->mUnk_134[k].mUnk_00;
                mUnk_1cbc[n].mUnk_10 = -1;
                mUnk_1cbc[n].mUnk_12 = 0;
                n++;
            }
        }
        mUnk_1cb8 = n;
        func_0204e0a4(this);
    }
}

void MapSnatch::vfunc_44() {
    data_020f18c8->vfunc_85(0);
    mUnk_1a1c = 2;
    mUnk_1a20 = 0;
    mUnk_1afc = 1;
    mUnk_1ba0 = 0;
}

void MapSnatch::vfunc_18(u8 a) {
    func_0204fef8(this, a);
}

void MapSnatch::vfunc_19(s32 a) {
    s32 i;
    UnkStruct_020346f0 *p;
    for (i = 0; i < 8; i++) {
        if (func_02007818(&mUnk_1bc8[i])) {
            p = func_02007818(&mUnk_1bc8[i]) ? (UnkStruct_020346f0 *) mUnk_1bc8[i].mUnk_00.mUnk_00 : 0;
            if (a == p->vfunc_5()) {
                if ((p->mUnk_418 & 0x10) != 0) {
                    if (p->vfunc_36() == 0) {
                        if (p != 0) {
                            p->vfunc_1();
                        }
                        func_02007830(&mUnk_1bc8[i].mUnk_00, 0);
                    }
                }
            }
        }
    }
}

void MapSnatch::vfunc_20() {
    s32 i;
    UnkStruct_020346f0 *p;
    for (i = 0; i < 8; i++) {
        if (func_02007818(&mUnk_1bc8[i])) {
            p = func_02007818(&mUnk_1bc8[i]) ? (UnkStruct_020346f0 *) mUnk_1bc8[i].mUnk_00.mUnk_00 : 0;
            if (p != 0) {
                p->vfunc_1();
            }
            func_02007830(&mUnk_1bc8[i].mUnk_00, 0);
        }
    }
}

void MapSnatch::vfunc_46(s32 a) {
    mUnk_19e8->mUnk_1010 = a;
}

void MapSnatch::vfunc_60() {
    if (mUnk_1b02 != 0) {
        if (mUnk_1b18 > 600) {
            mUnk_1b18 -= 600;
        } else {
            mUnk_1b18 = 0;
        }
    }
}

void MapSnatch::vfunc_61() {
    if (mUnk_1b02 != 0) {
        if (mUnk_1b18 > 600) {
            mUnk_1b18 -= 600;
        } else {
            mUnk_1b18 = 0;
        }
    } else if (data_020f4724->mUnk_204 > 0) {
        func_0207085c(data_020f4724);
        func_0201a3d8(data_020f18b0, 0x11000009, 1);
    }
}

s32 MapSnatch::vfunc_58() {
    return mUnk_19e8->mUnk_4dac;
}

void MapSnatch::vfunc_49(u8 a) {
    mUnk_19e8->mUnk_4da8 = a;
}

void MapSnatch::vfunc_50(Unk02003260A *a) {
    s16 x;
    s16 y;
    s32 k;
    s32 i;
    s32 j;
    k = -1;
    for (i = 0; i < 8; i++) {
        if ((func_02007818(&mUnk_1bc8[i]) ? mUnk_1bc8[i].mUnk_00.mUnk_00 : 0) == a) {
            k = i;
            break;
        }
    }
    mUnk_1b34++;
    if (mUnk_1b03 != 0 && mUnk_1afe == 0) {
        if (k != -1) {
            x = mUnk_1bc8[k].mUnk_08;
            y = mUnk_1bc8[k].mUnk_0a;
        } else {
            x = 0;
            y = 0;
        }
        for (j = 0; j < 8; j++) {
            if (func_02007818(&mUnk_1c48[j]) == 0) {
                func_02007830(&mUnk_1c48[j].mUnk_00, a);
                mUnk_1c48[j].mUnk_08 = x;
                mUnk_1c48[j].mUnk_0a = y;
                break;
            }
        }
    }
}

void MapSnatch::vfunc_62(UnkStruct_020346f0 *a) {
    UnkStruct_020346f0 *p;
    func_0204ff28(this, 0x294a, 40);
    for (p = (UnkStruct_020346f0 *) mUnk_1924.mUnk_00; p != 0; p = p->mUnk_490) {
        if (p != a) {
            func_02002e00(data_020f1884, (Unk02003260A *) p);
        }
    }
}

void MapSnatch::vfunc_63() {
    UnkStruct_020346f0 *p;
    func_0204ff28(this, 0x5294, 40);
    for (p = (UnkStruct_020346f0 *) mUnk_1924.mUnk_00; p != 0; p = p->mUnk_490) {
        func_02002e6c(data_020f1884, (Unk02003260A *) p);
    }
}

void func_020494e8(MapSnatch *a, s32 b) {
    UnkStruct_020346f0 *p;
    func_0204ff28(a, 0x5294, 20);
    for (p = (UnkStruct_020346f0 *) a->mUnk_1924.mUnk_00; p != 0; p = p->mUnk_490) {
        if (b == 0 || p == (UnkStruct_020346f0 *) a->mUnk_1b70) {
            p->mUnk_418 |= 0x20000;
        } else {
            p->mUnk_418 &= ~0x20000;
        }
    }
}

void func_020494d0(MapSnatch *a) {
    func_0204ff28(a, 0x7fff, 20);
}

void MapSnatch::vfunc_64() {
    mUnk_1b30 = 1;
}

void MapSnatch::vfunc_65() {
    mUnk_1b78 = 1;
}

s32 MapSnatch::vfunc_66() {
    if (mUnk_1b78 != 0) {
        return 1;
    }
    return mUnk_1aec == 21;
}

void MapSnatch::vfunc_67(s16 a) {
    mUnk_1b79 = 1;
    mUnk_1b80 = a;
}

s32 MapSnatch::vfunc_68() {
    if (mUnk_1b79 != 0) {
        return 1;
    }
    return mUnk_1aec == 22;
}

void MapSnatch::vfunc_51() {
    mUnk_1b06 = 1;
}

s32 MapSnatch::vfunc_80(void **a) {
    *a = mUnk_1fc0;
    return mUnk_1fbc;
}

s32 MapSnatch::vfunc_81(UnkStruct_020346f0 *a) {
    s32 r;
    s32 j;
    s32 i;
    r = 0;
    j = -1;
    for (i = 0; i < 8; i++) {
        if (func_02007818(&mUnk_1bc8[i])) {
            if ((func_02007818(&mUnk_1bc8[i]) ? (UnkStruct_020346f0 *) mUnk_1bc8[i].mUnk_00.mUnk_00 : 0) == a) {
                j = i;
                break;
            }
        }
    }
    if (j != -1) {
        if (mUnk_1bc8[j].mUnk_0d != 0) {
            return 0;
        }
    }
    if (j != -1) {
        mUnk_1bc8[j].mUnk_0d = 1;
        if (mUnk_1fbc < 8) {
            mUnk_1fc0[mUnk_1fbc].mUnk_00 = a;
            mUnk_1fc0[mUnk_1fbc].mUnk_04 = j;
            mUnk_1fc0[mUnk_1fbc].mUnk_08 = a->vfunc_4();
            mUnk_1fbc++;
        }
    } else {
        a->mUnk_418 |= 4;
        if (mUnk_1fbc < 8) {
            mUnk_1fc0[mUnk_1fbc].mUnk_00 = 0;
            mUnk_1fc0[mUnk_1fbc].mUnk_04 = -1;
            mUnk_1fc0[mUnk_1fbc].mUnk_08 = a->vfunc_4();
            mUnk_1fbc++;
        }
    }
    if (mUnk_1b09 == 0) {
        s32 t = a->func_02043c60();
        Unk020194b0 *q;
        u32 c;
        func_020196dc(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[mUnk_1af0]], t);
        mUnk_1b98 += t;
        q = &data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[mUnk_1af0]];
        {
            u16 h = q->mUnk_9da;
            if (h == func_020197e8(q)) {
                return 0;
            }
        }
        c = func_0201979c(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[mUnk_1af0]]);
        if (c == 0) {
            return 0;
        }
        if (data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[mUnk_1af0]].mUnk_9d4 >= c) {
            r = 1;
        }
    }
    return r;
}
#pragma thumb on

#pragma thumb off

inline MapBase::~MapBase() {}

static inline u32 func_020486f4_inline(FSFile *f, s32 n) {
    return func_020b4554(f) * n;
}

static inline s32 func_020486f4_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

int func_020490f4(MapSnatch *a) {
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

int func_020490d8(MapSnatch *a) {
    return (u32) (a->mUnk_1aec - 9) <= 5 ? 1 : 0;
}

int func_02049090(MapSnatch *a) {
    if (a->mUnk_1b0a != 0) {
        return 0;
    }
    if (a->vfunc_24() != 0) {
        return 1;
    }
    return a->vfunc_23();
}

void MapSnatch::vfunc_70(s32 a) {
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

void func_02048fa8(MapSnatch *a) {
    if (a->mUnk_1bb8 != 0) {
        a->mUnk_1bb8--;
    }
    a->mUnk_1bc4 = (u32) a->mUnk_1bb8 >> 2;
}

void func_02048e28(MapSnatch *a) {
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

void MapSnatch::vfunc_72(s32 a) {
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

void func_02048d0c(MapSnatch *a) {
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

void func_02048ca8(MapSnatch *a) {
    data_020f18c8->vfunc_113(2, 0, 0, 0);
    if (data_020f4724->mUnk_09c != 0) {
        data_020f4724->mUnk_09c->vfunc_10(12);
    }
}

void MapSnatch::vfunc_73() {
    mUnk_1afb = func_0204f568(mUnk_1af0) > 0;
    if (mUnk_1afb != 0) {
        mUnk_1aec = 0x18;
    } else {
        mUnk_1aec = 0x1a;
    }
}

s32 MapSnatch::vfunc_74() {
    return mUnk_1aec == 0x1d;
}

s32 MapSnatch::vfunc_75() {
    s32 r = 0;
    if (mUnk_1af9 != 0) {
        r = func_0204ccfc(this);
    }
    return r;
}

MapMgr::MapMgr() : mUnk_56b8(0x5c) {
    data_020f44bc = this;
    func_020486f4();
}

Billboard::Billboard() {
    func_020b6494((Unk020b6494 *) &mUnk_3c);
    func_02007574((Unk020b6494 *) &mUnk_8c);
    func_02002274(&mUnk_2a0);
    func_02006f38(this);
}

void MapMgr::func_020486f4() {
    FSFile f;
    Unk020b4f84 d;
    func_020b46d8(&f, "map/map_csv");
    mUnk_6f34 = func_020b20e8(func_020486f4_inline(&f, 1));
    func_020b44a0(&f, mUnk_6f34, 0);
    DC_FlushRange(mUnk_6f34, func_020b4554(&f));
    {
        u32 s = func_020b4554(&f);
        u8 *t = (u8 *) mUnk_6f34;
        func_020b5124(&d);
        func_020b5148(&d, t, s);
    }
    mUnk_6f38 = (Unk02003260P *) func_020b4fb0(&d, "mapparam");
    Unk02003260X *q = (Unk02003260X *) func_020b4fb0(&d, "attrparam");
    Unk02003260X *e = (Unk02003260X *) func_020b4fb0(&d, "attrparamend");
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
    u8 *a = func_020b4fb0(&d, "mapeventlist");
    u8 *b = func_020b4fb0(&d, "mapeventlistend");
    if (a != 0 && b != 0) {
        mUnk_73c4 = (Unk02003260Q *) a;
        mUnk_73c0 = (b - a) / 0x58;
    } else {
        mUnk_73c4 = 0;
        mUnk_73c0 = 0;
    }
    a = func_020b4fb0(&d, "yakumsg");
    b = func_020b4fb0(&d, "yakumsgend");
    if (a != 0 && b != 0) {
        mUnk_73cc = (Unk02003260R *) a;
        mUnk_73c8 = (b - a) / 0x3c;
    } else {
        mUnk_73cc = 0;
        mUnk_73c8 = 0;
    }
    mUnk_73bc = (Unk02048accN *) func_020b4fb0(&d, "mapenv");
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

MapMgr::~MapMgr() {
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

void MapMgr::func_020480ec(s32 a) {
    u8 f[4];
    s32 z = 0;
    s32 i;
    s32 j;
    s32 b;
    for (i = 0; i < 4; i++) {
        if (mUnk_6f1c[i] != 0) {
            f[i] = z;
            for (j = 0; j < 5; j++) {
                if (mUnk_6b6c[j].mUnk_60 != 0) {
                    Vec3 v = *(Vec3 *) &(const Vec3 &) func_02053e88((u8 *) &mUnk_6b6c[j]);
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
            for (b = 0; b < 4; b++) {
                if (mUnk_6f1c[b] != 0) {
                    if (f[b] != 0) {
                        mUnk_6f1c[b]->vfunc_38((Vec3 *) &(const Vec3 &) func_02053dd0(mUnk_6f18, mUnk_6f1c[b]));
                    } else {
                        mUnk_6f1c[b]->vfunc_38((Vec3 *) &(const Vec3 &) func_02053e88(mUnk_6f18));
                    }
                    if (f[b] != 0 || mUnk_6f1c[b]->mUnk_1a64 != 2) {
                        mUnk_6f2c = (UnkStruct_020f44bc_2 *) mUnk_6f1c[b];
                        if (mUnk_6f2c->vfunc_82() != 0) {
                            mUnk_6f2c->vfunc_3();
                            mUnk_6f2c->vfunc_83();
                        }
                        mUnk_6f2c = 0;
                    }
                }
            }
        }
        for (b = 0; b < 5; b++) {
            if (mUnk_6b6c[b].mUnk_60 != 0) {
                mUnk_6b6c[b].func_02053c00();
            }
        }
        if (((ModeMgr *) data_020f18c8)->mUnk_14606 == 0 && (a & 2) != 0) {
            for (b = 0; b < 4; b++) {
                if (mUnk_6f1c[b] != 0) {
                    if (f[b] != 0 || mUnk_6f1c[b]->mUnk_1a64 != 2) {
                        mUnk_6f2c = (UnkStruct_020f44bc_2 *) mUnk_6f1c[b];
                        if (mUnk_6f2c->vfunc_82() != 0) {
                            mUnk_6f2c->vfunc_6();
                            mUnk_6f2c->vfunc_83();
                        }
                        mUnk_6f2c = 0;
                    }
                }
            }
        }
        for (b = 0; b < 4; b++) {
            if (mUnk_6f1c[b] != 0) {
                mUnk_6f2c = (UnkStruct_020f44bc_2 *) mUnk_6f1c[b];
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

void MapMgr::func_020480dc() {
    func_020480ec(3);
}

void MapMgr::func_020480cc() {
    func_020480ec(2);
}

void MapMgr::func_020480bc() {
    func_020480ec(0);
}

static inline Unk02003260C *func_02047f58_inline(MapMgr *p, Vec3 *v) {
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

void MapMgr::func_02047f58() {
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

u8 *MapMgr::func_02047ee4(s32 a) {
    s32 i;
    for (i = 0; i < 5; i++) {
        s32 o = i * 0xbc;
        u8 *b = (u8 *) this + o;
        u8 *f = &b[0x6bcc];
        if (b[0x6bcc] == 0) {
            u8 *p = (u8 *) mUnk_6b6c + o;
            ((ZSortCamera *) p)->func_02053a64(a, 0);
            *f = 1;
            return p;
        }
    }
    return 0;
}

void MapMgr::func_02047e84(u8 *a) {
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

Vec3 MapMgr::func_02047d24(Vec3 *a) {
    s32 b = 0;
    s32 c = 0;
    Vec3 r;
    s32 v1 = a->x >> 1;
    s32 v2 = a->z >> 1;
    for (s32 y = 0; y < 0x200000; y += 0x20000) {
        s32 x;
        for (x = b; x < 0x200000; x += 0x20000) {
            s32 u = x + v1;
            s32 i;
            for (i = c; i < 4; i++) {
                if (mUnk_6f1c[i] != 0) {
                    Vec3 p = mUnk_6f1c[i]->mUnk_19ec;
                    Vec3 q = mUnk_6f1c[i]->mUnk_19f8;
                    s32 v4;
                    s32 v3;
                    s32 v5 = (a->x + q.x) >> 1;
                    v3 = u - (p.x + (q.x >> 1));
                    v4 = y + v2 - (p.z + (q.z >> 1));
                    s32 v6 = (*(const s32 *) &a->z + q.z) >> 1;
                    if (v3 < 0) {
                        v3 = -v3;
                    }
                    if (v3 < v5) {
                        if (v4 < 0) {
                            v4 = -v4;
                        }
                        if (v4 < v6) {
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
    r.z = 0;
    r.y = 0;
    r.x = 0;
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
#pragma thumb on

#pragma thumb off

void func_02047c34(void *a, s32 b, u32 c) {
    func_02017b9c(&data_020f18ac->mUnk_60dc[b], c);
}

void func_02047be0(void *a, s32 b) {
    u32 i;
    s32 o = b * 0x1340;
    for (i = 0; i < ((Unk02017a30 *) ((u8 *) data_020f18ac->mUnk_60dc + o))->mUnk_20; i++) {
        func_02047c34(a, b, i);
    }
}
#pragma thumb on

#pragma thumb off

Vec3 func_02047acc(int a, u32 b) {
    Vec3 v;
    func_020b1468(&v, 0, 0, 0);
    Unk020f18b4B *p = data_020f18b4->mUnk_134;
    Unk020f18b4C *t = p ? p->mUnk_14 : 0;
    if (t) {
        Unk02003260C *c;
        MapMgr *g = data_020f44bc;
        s32 k = t[b].mUnk_00;
        int i;
        for (i = 0; i < 4; i++) {
            c = g->mUnk_6f1c[i];
            if (c && k == c->mUnk_08) {
                goto found;
            }
        }
        c = 0;
    found:
        if (c) {
            Vec3 u;
            Vec3 w = c->mUnk_19ec;
            u.x = w.x;
            u.y = w.y;
            u.z = w.z;
            func_020b144c(&v, &u);
            v.x += t[b].mUnk_04 << 9;
            v.z += t[b].mUnk_08 << 9;
        }
    }
    return v;
}
#pragma thumb on

#pragma thumb off

Unk0204efa8A func_020479ac(s16 a, Map *b, Vec3 *c) {
    Unk0204efa8A r;
    r.mUnk_00 = 2;
    if (c != 0) {
        r.mUnk_00 = func_0204fd08(b, func_02057c68(c));
    }
    s32 t = 1;
    s32 u = 0;
    r.mUnk_08 = 1;
    r.mUnk_0c = 0;
    r.mUnk_0d = 0;
    u8 g = b->mUnk_1a2b;
    r.mUnk_0f = g;
    r.mUnk_20 = 1;
    r.mUnk_1c = 0;
    r.mUnk_21 = 0;
    r.mUnk_22 = 0;
    r.mUnk_23 = 0;
    r.mUnk_24 = 0;
    r.mUnk_28 = b->mUnk_1a2d;
    r.mUnk_27 = b->mUnk_1a2e;
    if (g != 0) {
        t = 0;
    }
    if (t != 0) {
        s32 v;
        if (b->mUnk_1a68 != 0) {
            v = b->mUnk_1a68->mUnk_16 != 0;
        } else {
            v = 0;
        }
        if (v == 0) {
            u = 1;
        }
    }
    r.mUnk_29 = u;
    r.mUnk_2e = 0;
    r.mUnk_30 = 0;
    r.mUnk_14 = a;
    r.mUnk_25 = 1;
    r.mUnk_26 = t;
    r.mUnk_2a = 1;
    r.mUnk_2b = 0;
    r.mUnk_18 = 0;
    r.mUnk_2c = 0;
    r.mUnk_2d = 1;
    return r;
}

void func_02047960(MapMgr *a) {
    s32 i;
    for (i = 0; i < 4; i++) {
        Map *p = (Map *) a->mUnk_6f1c[i];
        if (p != 0 && p->mUnk_19e4 != 0) {
            func_02058ebc(p->mUnk_19e4, (Unk02040018E *) p, 1);
        }
    }
}

s32 func_0204790c(MapMgr *a, s32 b, s32 c) {
    if ((u32) (*(s32 *) data_020f18b8 - 0x101f) <= 7) {
        return 1;
    }
    return a->mUnk_6f38[b].mUnk_1e == a->mUnk_6f38[c].mUnk_1e;
}

void func_02047900(MapMgr *a, u8 *b) {
    *(u32 *) (b + 0xcb8) = a->mUnk_04.mUnk_04;
}

Unk02003260C *func_02047814(MapMgr *a, Unk0204efa8A *b, Unk020519ccB *c) {
    s32 i;
    if (b->mUnk_0c != 0) {
        for (i = 0; i < 4; i++) {
            Unk02003260C *p = a->mUnk_6f1c[i];
            if (p != 0) {
                enum Unk02047814A { Unk02047814A_0 };
                Unk02047814A g = (Unk02047814A) p->mUnk_08;
                if (b->mUnk_00 == g) {
                    p->mUnk_1a32++;
                    return a->mUnk_6f1c[i];
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (a->mUnk_6f1c[i] == 0) {
            a->mUnk_6f1c[i] = (Unk02003260C *) new Map(b, c, 0x1c, 10, 0x7000);
            return a->mUnk_6f1c[i];
        }
    }
    return 0;
}

Unk02003260C *func_0204774c(MapMgr *a, Unk0204efa8A *b) {
    s32 i;
    if (b->mUnk_0c != 0) {
        for (i = 0; i < 4; i++) {
            Unk02003260C *p = a->mUnk_6f1c[i];
            if (p != 0) {
                enum Unk0204774cA { Unk0204774cA_0 };
                Unk0204774cA g = (Unk0204774cA) p->mUnk_08;
                if (b->mUnk_00 == g) {
                    p->mUnk_1a32++;
                    return a->mUnk_6f1c[i];
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (a->mUnk_6f1c[i] == 0) {
            a->mUnk_6f1c[i] = (Unk02003260C *) new MapSnatch(b);
            return a->mUnk_6f1c[i];
        }
    }
    return 0;
}

void func_020476d4(MapMgr *a, Unk02003260C *b) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (a->mUnk_6f1c[i] == b) {
            Unk02003260C *p = a->mUnk_6f1c[i];
            p->mUnk_1a32--;
            if (p->mUnk_1a32 == 0) {
                a->mUnk_6f1c[i] = 0;
                if (b != 0) {
                    b->vfunc_04();
                }
            }
            break;
        }
    }
}

s32 func_0204769c(MapMgr *a, s32 b, Map *c) {
    if (c != 0 && c->mUnk_1a2b != 0) {
        return 0xe100d;
    }
    return *(s32 *) ((u8 *) a->mUnk_6f38 + b * 0x5c + 0x2c);
}

void Map::func_02047644(Vec3 *a) {
    mUnk_1a10 = *a;
    VEC_Add(&mUnk_1a10, &mUnk_19ec, &mUnk_1a04);
}

Vec3 *Map::func_02047634() {
    return &mUnk_1a04;
}

void Map::func_020475dc(Vec3 *a) {
    mUnk_1a04 = *a;
    VEC_Subtract(&mUnk_1a04, &mUnk_19ec, &mUnk_1a10);
}

s32 Map::func_020475d4() {
    return 0;
}

s32 Map::func_020475a4(ZSortCamera *a, s32 b) {
    if (mUnk_1ae0 == 0) {
        return 0;
    }
    return mUnk_1ae0->func_v9(a, b);
}

s32 MapSnatch::func_0204758c() {
    return mUnk_1b0f == 0;
}

s32 MapSnatch::func_02047574() {
    return mUnk_1b0e == 0;
}

s32 MapSnatch::func_0204755c() {
    return mUnk_1b0d == 0;
}

void MapSnatch::func_02047548() {
    func_02026f78(mUnk_19e8);
}

void MapSnatch::func_02047534(u8 a) {
    mUnk_19e8->mUnk_e2ac = a;
}

Unk02003260A *MapSnatch::func_020474f4(s32 a) {
    if (func_02007818(&mUnk_1bc8[a])) {
        return mUnk_1bc8[a].mUnk_00.mUnk_00;
    }
    return 0;
}

s32 *MapSnatch::func_020474e4() {
    return &mUnk_1b4c;
}

s64 MapSnatch::func_020474cc() {
    return mUnk_19e8->mUnk_4db4;
}

void MapSnatch::func_020474c0(u8 a) {
    mUnk_1b03 = a;
}

void MapSnatch::func_020474b4(u8 a) {
    mUnk_1b02 = a;
}

u16 MapSnatch::func_020474a8() {
    return mUnk_1b34;
}

void MapSnatch::func_02047490(s32 a) {
    mUnk_1b07 = a == 0;
}

void MapSnatch::func_02047480() {
    mUnk_1b04 = 1;
}

void MapSnatch::func_02047474(u8 a) {
    mUnk_1afd = a;
}

s32 MapSnatch::func_02047434() {
    if (vfunc_25()) {
        if (vfunc_30() == 0) {
            return 1;
        }
    }
    return 0;
}

void MapSnatch::func_02047420(s32 a) {
    mUnk_1b18 = a;
    mUnk_1b14 = mUnk_1b18;
}

s32 MapSnatch::func_020473e4() {
    if (vfunc_25()) {
        if (mUnk_1aff == 0) {
            return mUnk_1b18;
        }
    }
    return 0x14996ff;
}

s32 MapSnatch::func_020473d8() {
    return mUnk_1b18;
}

s32 MapSnatch::func_020473b0() {
    if (vfunc_25()) {
        return mUnk_1b14;
    }
    return 0;
}

void MapSnatch::func_020473a4(u8 a) {
    mUnk_1aff = a;
}

void MapSnatch::func_02047398(u8 a) {
    mUnk_1b00 = a;
}

s32 MapSnatch::func_0204737c() {
    return mUnk_1b14 != -1;
}

s32 *MapSnatch::func_0204736c() {
    return &mUnk_1b88;
}

s32 Map::func_02047364() {
    return 0;
}
s32 Map::func_0204735c() {
    return 0;
}
void Map::func_02047358() {}
s32 Map::func_02047350() {
    return 0;
}
s32 Map::func_02047348() {
    return 0;
}
void Map::func_02047344() {}
s32 Map::func_0204733c() {
    return 0;
}
s32 Map::func_02047334() {
    return 1;
}
void Map::func_02047330() {}
void Map::func_0204732c() {}
s32 Map::func_02047324() {
    return 0;
}
s64 Map::func_02047318() {
    return 0;
}
s32 Map::func_02047310() {
    return 0;
}
void Map::func_0204730c() {}
s32 Map::func_02047304() {
    return 0;
}
void Map::func_02047300() {}
s32 Map::func_020472f8() {
    return 0;
}
s32 Map::func_020472f0() {
    return 0;
}
s32 Map::func_020472e8() {
    return 0;
}
void Map::func_020472e4() {}
s32 Map::func_020472dc() {
    return 0;
}
void Map::func_020472d8() {}
s32 Map::func_020472d0() {
    return 0;
}
void Map::func_020472cc() {}
void Map::func_020472c8() {}
void Map::func_020472c4() {}
void Map::func_020472c0() {}
void Map::func_020472bc() {}
void Map::func_020472b8() {}
void Map::func_020472b4() {}
void Map::func_020472b0() {}
s32 Map::func_020472a8() {
    return 0;
}
s32 Map::func_020472a0() {
    return 0;
}
s32 Map::func_02047298() {
    return 0;
}
s32 Map::func_02047290() {
    return 0;
}
void Map::func_0204728c() {}
void Map::func_02047288() {}
void Map::func_02047284() {}
s32 Map::func_0204727c() {
    return 0;
}
void Map::func_02047278() {}
s32 Map::func_02047270() {
    return 0;
}
s32 Map::func_02047268() {
    return 0;
}
void Map::func_02047264() {}
void Map::func_02047260() {}
s32 Map::func_02047258() {
    return 0;
}
s32 Map::func_02047250() {
    return 0;
}
s32 Map::func_02047248() {
    return 0;
}
void Map::func_02047244() {}
s32 Map::func_0204723c() {
    return 0;
}
void Map::func_02047238() {}
void Map::func_02047234() {}

Vec3 *Map::func_02047218() {
    return vfunc_15();
}

s32 Map::func_02047210() {
    return 0;
}
#pragma thumb on
