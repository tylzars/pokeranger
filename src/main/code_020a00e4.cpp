#include "main/code_020a00e4.h"
#include "main/code_0209b000.h"
#include "main/code_0209cb24.h"
#include "main/code_0209cfd4.h"
#include "main/code_02003260.h"
#include "main/code_02002e90.h"
#include "main/code_02002e00.h"
#include "main/code_020194b0.h"
#include "main/code_0201950c.h"
#include "main/code_02015cb4.h"
#include "main/code_02017b34.h"
#include "main/code_02070808.h"
#include "main/code_020b2bd4.h"
#include "main/code_020346f0.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_02092d04.h"
#include "main/code_020147d4.h"
#include "main/code_0207018c.h"
#include "main/code_02007bc4.h"
#include "main/code_0201dba4.h"
#include "main/code_0201f150.h"
#include "main/code_02001afc.h"
#include "main/code_02002708.h"

#pragma thumb on

s32 func_020a00e4(UnkStruct_020a2fb4 *a) {
    s32 r4 = a->mUnk_34[a->mUnk_28--];
    s32 r2 = a->mUnk_34[a->mUnk_28--];
    s32 v1 = a->mUnk_34[a->mUnk_28--];
    s32 x;
    s32 y;
    s32 z;
    switch (v1) {
        case 1: {
            Unk02003260A *p = func_02003758(data_020f1884, r2);
            if (p != 0) {
                Vec3 *v = p->vfunc_130();
                x = v->x;
                y = v->y;
                z = v->z;
            } else {
                a->mUnk_34[++a->mUnk_28] = 0;
                return 3;
            }
            break;
        }
        case 3: {
            Vec3 t;
            t = func_0209b054(data_020f475c, r2);
            x = t.x;
            y = t.y;
            z = t.z;
            break;
        }
        default:
            ++a->mUnk_28;
            a->mUnk_34[a->mUnk_28] = 0;
            return 3;
    }
    if (r4 == 100) {
        a->mUnk_34[++a->mUnk_28] = x >> 9;
    } else if (r4 == 101) {
        a->mUnk_34[++a->mUnk_28] = z >> 9;
    } else if (r4 == 102) {
        a->mUnk_34[++a->mUnk_28] = y >> 9;
    } else {
        a->mUnk_34[++a->mUnk_28] = 0;
    }
    return 3;
}

s32 func_020a01d8(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    Unk02003260A *p = x < 0x5000 ? 0 : func_02003758(data_020f1884, x);
    if (p != 0) {
        a->mUnk_34[++a->mUnk_28] = func_02003810(data_020f1884, (s32) p);
    } else {
        a->mUnk_34[++a->mUnk_28] = -1;
    }
    return 3;
}

s32 func_020a0238(UnkStruct_020a2fb4 *a) {
    s32 v = func_02007818(&a->mUnk_34[72]) ? a->mUnk_34[72] : 0;
    if (v != 0) {
        s32 w = func_02007818(&a->mUnk_34[72]) ? a->mUnk_34[72] : 0;
        a->mUnk_34[++a->mUnk_28] = func_02003810(data_020f1884, w);
    } else {
        a->mUnk_34[++a->mUnk_28] = -1;
    }
    return 3;
}

s32 func_020a02a0(UnkStruct_020a2fb4 *a) {
    Unk020f18ac *g = data_020f18ac;
    a->mUnk_34[++a->mUnk_28] = func_020194f4(g->mUnk_56ec + g->mUnk_56e6[a->mUnk_160]);
    return 3;
}

s32 func_020a02e8(UnkStruct_020a2fb4 *a) {
    s64 r6 = a->mUnk_34[a->mUnk_28--];
    s32 r2 = a->mUnk_34[a->mUnk_28--];
    s32 c = a->mUnk_34[a->mUnk_28--];
    Vec3 t = func_0209b054(data_020f475c, r2);
    s32 r4 = func_0200305c(data_020f1884, c, &t);
    Unk02003260A *p = func_02003758(data_020f1884, r4);
    if (p != 0) {
        p->mUnk_478 = r6;
        func_02002e00(data_020f1884, p);
    }
    a->mUnk_34[++a->mUnk_28] = r4;
    return 3;
}

s32 func_020a0374(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    a->mUnk_34[++a->mUnk_28] = func_020b2bd4(&data_020f44bc->mUnk_04, x);
    return 3;
}

s32 func_020a03a4(UnkStruct_020a2fb4 *a) {
    s32 r4 = a->mUnk_34[a->mUnk_28--];
    Unk02003260A *p = func_02003758(data_020f1884, a->mUnk_34[a->mUnk_28--]);
    if (p != 0) {
        p->mUnk_478 = r4;
    }
    return 3;
}

s32 func_020a03dc(UnkStruct_020a2fb4 *a) {
    s32 r4 = a->mUnk_34[a->mUnk_28--];
    Unk02003260A *p = func_02003758(data_020f1884, r4);
    if (p != 0) {
        if (r4 < 0x5000) {
            s32 v = p->mUnk_478;
            a->mUnk_34[++a->mUnk_28] = v;
        } else {
            a->mUnk_34[++a->mUnk_28] = func_02003810(data_020f1884, (s32) p);
        }
    } else {
        a->mUnk_34[++a->mUnk_28] = 0;
    }
    return 3;
}

s32 func_020a0454(UnkStruct_020a2fb4 *a) {
    s32 r0 = a->mUnk_34[a->mUnk_28--];
    s32 r1 = a->mUnk_34[a->mUnk_28--];
    switch (r0) {
        case 0:
        case 2:
        case 3:
        case 5:
            break;
        case 1: {
            if (r1 == -1) {
                Unk020f18ac *g = data_020f18ac;
                Unk020194b0 *e = g->mUnk_56ec + g->mUnk_56e6[a->mUnk_160];
                func_02019920(e, e->mUnk_9ec);
            } else {
                Unk020f18ac *g = data_020f18ac;
                func_02019920(g->mUnk_56ec + g->mUnk_56e6[a->mUnk_160], r1);
            }
            Unk020f18ac *g = data_020f18ac;
            func_02070884(data_020f4724, (g->mUnk_56ec + g->mUnk_56e6[a->mUnk_160])->mUnk_9e4);
            g = data_020f18ac;
            func_02070878(data_020f4724, (g->mUnk_56ec + g->mUnk_56e6[a->mUnk_160])->mUnk_9ec);
            break;
        }
        case 4: {
            if (r1 == -1) {
                Unk020f18ac *g = data_020f18ac;
                Unk020194b0 *e = g->mUnk_56ec + g->mUnk_56e6[a->mUnk_160];
                func_02019940(e, e->mUnk_9ea);
            } else {
                Unk020f18ac *g = data_020f18ac;
                func_02019940(g->mUnk_56ec + g->mUnk_56e6[a->mUnk_160], r1);
            }
            break;
        }
    }
    return 3;
}

s32 func_020a0594(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    s32 v = 0;
    switch (x) {
        case 0:
            break;
        case 1:
            v = (data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160])->mUnk_9e4;
            break;
        case 2:
            v = (data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160])->mUnk_9ec;
            break;
        case 3: {
            Unk020194b0 *e = data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160];
            v = e->mUnk_9ec - e->mUnk_9e4;
            break;
        }
        case 4:
            v = (data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160])->mUnk_9e2;
            break;
        case 5:
            v = (data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160])->mUnk_9ea;
            break;
        case 6: {
            Unk020194b0 *e = data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160];
            v = e->mUnk_9ea - e->mUnk_9e2;
            break;
        }
    }
    a->mUnk_34[++a->mUnk_28] = v;
    return 3;
}

s32 func_020a06c0(UnkStruct_020a2fb4 *a) {
    func_0201665c(&data_020f18ac->mUnk_60dc[a->mUnk_160]);
    return 3;
}

s32 func_020a06f0(UnkStruct_020a2fb4 *a) {
    Vec3 t = func_0209b054(data_020f475c, a->mUnk_34[a->mUnk_28--]);
    Vec3 u = func_02017b74(&data_020f18ac->mUnk_60dc[a->mUnk_160], 0)->mUnk_2f8->mUnk_19ec;
    a->mUnk_34[++a->mUnk_28] = (t.y - u.y) >> 9;
    return 3;
}

s32 func_020a077c(UnkStruct_020a2fb4 *a) {
    Vec3 t = func_0209b054(data_020f475c, a->mUnk_34[a->mUnk_28--]);
    Vec3 u = func_02017b74(&data_020f18ac->mUnk_60dc[a->mUnk_160], 0)->mUnk_2f8->mUnk_19ec;
    a->mUnk_34[++a->mUnk_28] = (t.x - u.x) >> 9;
    return 3;
}

s32 func_020a0808(UnkStruct_020a2fb4 *a) {
    s32 r4 = a->mUnk_34[a->mUnk_28--];
    s32 r7 = a->mUnk_34[a->mUnk_28--];
    Unk02003260A *p = func_02003758(data_020f1884, a->mUnk_34[a->mUnk_28--]);
    if (p != 0) {
        Vec3 v = *p->vfunc_130();
        if (p->mUnk_2f8 != 0) {
            a->mUnk_34[++a->mUnk_28] = func_0209af74(data_020f475c, v, r7, r4, p->mUnk_2f8->mUnk_08, a->mUnk_34[74]);
        } else {
            a->mUnk_34[++a->mUnk_28] = 0;
        }
    } else {
        a->mUnk_34[++a->mUnk_28] = 0;
    }
    return 3;
}

s32 func_020a08c4(UnkStruct_020a2fb4 *a) {
    s32 r4 = a->mUnk_34[a->mUnk_28--];
    s32 r6 = a->mUnk_34[a->mUnk_28--];
    Vec3 v = func_0209b054(data_020f475c, a->mUnk_34[a->mUnk_28--]);
    a->mUnk_34[++a->mUnk_28] =
        func_0209af74(data_020f475c, v, r6, r4,
                      func_02017b74(&data_020f18ac->mUnk_60dc[a->mUnk_160], 0)->mUnk_2f8->mUnk_08, a->mUnk_34[74]);
    return 3;
}

s32 func_020a096c(UnkStruct_020a2fb4 *a) {
    s32 r4 = a->mUnk_34[a->mUnk_28--];
    s32 r6 = a->mUnk_34[a->mUnk_28--];
    a->mUnk_34[++a->mUnk_28] =
        func_0209b00c(data_020f475c, r6, r4,
                      func_02017b74(&data_020f18ac->mUnk_60dc[a->mUnk_160], 0)->mUnk_2f8->mUnk_08, a->mUnk_34[74]);
    return 3;
}

s32 func_020a09ec(UnkStruct_020a2fb4 *a) {
    data_020f18c8->vfunc_49(0);
    ((UnkStruct_0201ea2c *) data_020f18c8)->func_0201e834(1);
    data_020f18c8->vfunc_105(0);
    func_020a5320(a->mUnk_160, 1);
    return 3;
}

s32 func_020a0a30(UnkStruct_020a2fb4 *a) {
    ((UnkStruct_0201ea2c *) data_020f18c8)->func_0201e834(0);
    data_020f18c8->vfunc_49(1);
    return 3;
}

s32 func_020a0a58(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    a->mUnk_34[++a->mUnk_28] = func_0209b1dc(a->mUnk_08, x);
    return 3;
}

#pragma thumb off
