#include "main/code_020a410c.h"
#include "main/code_020a5584.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b2bb8.h"
#include "main/code_02017b34.h"
#include "main/code_02007818.h"
#include "main/code_020b126c.h"
#include "main/code_020b132c.h"
#include "main/code_020b46fc.h"
#include "main/code_02020478.h"
#include "main/code_020a5c54.h"
#include "main/code_020346f0.h"
#include "code_020be190.h"
#include "code_020bd20c.h"
#include "code_020c6950.h"
#include "main/code_020027b8.h"
#include "main/code_020147d4.h"
#include "main/code_0201a654.h"
#include "main/code_02012ef4.h"
#include "main/code_0201c424.h"
#include "main/code_0201dba4.h"
#include "main/code_02001afc.h"
#include "main/code_02003e88.h"
#include "main/code_020021e8.h"
#include "main/code_02003260.h"
#include "main/code_02017a30.h"
#include "main/code_0201a2bc.h"
#include "main/code_0201a5c8.h"
#include "main/code_0201e754.h"
#include "main/code_0201f150.h"
#include "main/code_02040018.h"
#include "main/code_02047210.h"
#include "main/code_020519cc.h"
#include "main/code_0206facc.h"
#include "main/code_02092d04.h"
#include "main/code_02097f4c.h"
#include "main/code_0209b054.h"
#include "main/code_0209b0fc.h"
#include "main/code_02016f20.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_0206fd84.h"
#include "main/code_0209af3c.h"
#include "main/code_02007bc4.h"
#include "main/code_02097e70.h"
#include "main/code_02098a3c.h"
#include "main/code_020a2fb4.h"
#include "main/code_02019218.h"
#include "main/code_02002708.h"
#include "main/code_020029a8.h"
#include "main/code_0201a104.h"
#include "main/code_0204f568.h"
#include "main/code_0209abc0.h"
#include "main/code_0209b2f0.h"
#include "main/code_020d93b4.h"

#pragma thumb on

Unk020f4fb0 *data_020f4fb0;

static inline s32 func_020a56b8_inline(Unk020b2bfc *r, u32 n) {
    u32 a;
    r->mUnk_04 *= 0x5d588b65;
    a = r->mUnk_04;
    r->mUnk_04 *= 0x5d588b65;
    return (u64) ((s64) ((a & 0xffff0000) | (r->mUnk_04 >> 16)) * n) >> 32;
}

inline Control::~Control() {
    mUnk_04 = 0;
}

void func_020a5c0c(Unk020a5c54 *a, s32 b) {
    s32 i;
    if (b < 0) {
        b = 0;
    }
    if (b > 127) {
        b = 127;
    }
    a->mUnk_14c = b;
    for (i = 0; i < 2; i++) {
        NNS_SndArcSetCurrent((NNSSndArc *) a->mUnk_1c[i]);
        NNS_SndPlayerSetVolume(&a->mUnk_134[i], b);
    }
}

void func_020a5b90(u32 a) {
    UnkStruct_020b7ac8 s;
    switch (a & 0xf000) {
        case 0:
            s.UnkStruct_020b7ac8::func_v2(a & 0xffff0fff);
            break;
        case 0x1000:
            data_020f18c8->vfunc_84(a & 0xffff0fff, 0);
            break;
        case 0x2000:
            func_020a5d28(data_020f4fb8, a & 0xffff0fff);
            break;
    }
}

Unk020f4fb0 *func_020a5b44(Unk020f4fb0 *a) {
    s32 i;
    a->mUnk_40 = 0;
    a->mUnk_44 = 0;
    a->mUnk_48 = 0;
    a->mUnk_4c = 0;
    a->mUnk_4d = 0;
    data_020f4fb0 = a;
    a->mUnk_3c = ((OSSystemWork *) 0x027ffc00)->mVblankCount;
    for (i = 0; i < 30; i++) {
        a->mUnk_00[i] = 0;
        a->mUnk_1e[i] = 0;
    }
    func_020b4828(data_020f4ff0, 1);
    return a;
}

Unk020f4fb0 *func_020a5b24(Unk020f4fb0 *a) {
    func_020b4828(data_020f4ff0, 0);
    data_020f4fb0 = 0;
    return a;
}

void func_020a5a50(Unk020f4fb0 *a) {
    u32 x;
    if (((OSSystemWork *) 0x027ffc00)->mVblankCount - a->mUnk_3c > 600) {
        if (a->mUnk_4d == 0) {
            func_020b4828(data_020f4ff0, 0);
            a->mUnk_4d = 1;
        }
    } else if (a->mUnk_4d == 1) {
        func_020b4828(data_020f4ff0, 1);
        a->mUnk_4d = 0;
    }
    if (a->mUnk_4d != 0) {
        a->mUnk_00[a->mUnk_40] = 0;
        a->mUnk_1e[a->mUnk_40] = 0;
    } else {
        u8 y;
        u32 k;
        u8 t;
        s32 d;
        s32 v;
        x = func_020b47e0(data_020f4ff0);
        y = func_020a59ac(a, a->mUnk_00, -1);
        if (y > 2) {
            k = 1;
        } else {
            k = 2;
        }
        v = ((s8 *) &x)[0];
        if (v < 0) {
            v = -v;
        }
        t = v;
        if (t < k) {
            t = 0;
        }
        a->mUnk_00[a->mUnk_40] = t;
        d = t - y;
        if (d < 0) {
            d = -d;
        }
        a->mUnk_1e[a->mUnk_40] = d;
    }
    a->mUnk_40 = a->mUnk_40 + 1;
    if (a->mUnk_40 >= 30) {
        a->mUnk_40 = 0;
    }
    a->mUnk_4c = 0;
}

s32 func_020a5a10(Unk020f4fb0 *a, u32 b) {
    a->mUnk_3c = ((OSSystemWork *) 0x027ffc00)->mVblankCount;
    func_020a59d4(a);
    if (b > 100) {
        b = 100;
    }
    if ((b >> 2) + 4 <= a->mUnk_48 && ((b >> 1) + 1) * 15 <= a->mUnk_44) {
        return 1;
    }
    return 0;
}

void func_020a59d4(Unk020f4fb0 *a) {
    if (a->mUnk_4c == 0) {
        u32 i;
        a->mUnk_48 = 0;
        a->mUnk_44 = 0;
        for (i = 0; i < 30; i++) {
            if (a->mUnk_48 < a->mUnk_00[i]) {
                a->mUnk_48 = a->mUnk_00[i];
            }
            a->mUnk_44 += a->mUnk_00[i];
        }
        a->mUnk_4c = 1;
    }
}

u8 func_020a59ac(Unk020f4fb0 *a, u8 *b, s32 c) {
    s32 n = a->mUnk_40 + c;
    if (n > 30) {
        while (n > 30) {
            n -= 30;
        }
    } else if (n < 0) {
        while (n < -30) {
            n += 30;
        }
        n += 30;
    }
    return b[n];
}

s32 func_020a5938(Vec3 *a, s32 b) {
    s32 n = data_020f18ac->mUnk_56e2;
    s32 r = 1;
    s32 i;
    for (i = 0; i < n; i++) {
        Unk020a5938 *q = (Unk020a5938 *) ((u8 *) data_020f18ac + 0x60dc + i * 0x1340);
        Vec3 *t = &q->mUnk_04;
        Vec3 v;
        Vec3 w;
        s32 d;
        v.x = t->x;
        v.y = t->y;
        v.z = t->z;
        w.x = a->x;
        w.y = a->y;
        w.z = a->z;
        func_020b141c(&v, &w);
        d = func_020b126c(&v);
        if (b > d) {
            b = d;
            r = i;
        }
    }
    return r;
}

void ScriptControlRandomDir::func_v2(s32 a) {
    Unk02003260A *p = (Unk02003260A *) a;
    if (mUnk_24 > 0) {
        mUnk_24--;
    } else {
        if (mUnk_20 != 0) {
            s32 r = p->vfunc_138();
            mUnk_1c = 1;
            mUnk_1d = 0;
            mUnk_1e = 0;
            mUnk_10 = r;
            mUnk_20 = 0;
        } else {
            s32 r = func_020b2bb8(&data_020f44bc->mUnk_04, 4) * 0xc91;
            mUnk_1c = 1;
            mUnk_1d = 0;
            mUnk_1e = 0;
            mUnk_10 = r;
        }
        mUnk_24 = func_020b2bd4(&data_020f44bc->mUnk_04, 0x4b0) + 0x258;
    }
    if (mUnk_1d == 0) {
        ControlTurn::func_v2(a);
    } else {
        mUnk_08 = 0;
        mUnk_0c = 0;
    }
}

void ScriptControlLookPlayer::func_v2(s32 a) {
    Unk02003260A *p = (Unk02003260A *) a;
    mUnk_2a = mUnk_2a + 1;
    if ((mUnk_2a & 1) != 0) {
        mUnk_08 = 0;
        mUnk_0c = 0;
        mUnk_29 = 0;
    } else {
        s32 i = func_020a5938(p->vfunc_130(), 0x8000);
        if (i != 1) {
            func_02007830(&mUnk_20,
                          (Unk02003260A *) func_02017b34((Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + i * 0x1340)));
            ControlTurnChar::func_v2(a);
            mUnk_29 = 1;
        } else {
            mUnk_08 = 0;
            mUnk_0c = 0;
            mUnk_29 = 0;
        }
    }
}

void ScriptControlRandomWalk::func_v2(s32 a) {
    Unk02003260A *p = (Unk02003260A *) a;
    if (mUnk_5c != 0) {
        mUnk_5c = 0;
        Vec3 *v = p->vfunc_130();
        mUnk_64 = v->x;
        mUnk_68 = v->y;
        mUnk_6c = v->z;
        mUnk_60 = func_020b2bd4(&data_020f44bc->mUnk_04, 0x12c) + 0x12c;
        mUnk_18.x = mUnk_64;
        mUnk_18.y = mUnk_68;
        mUnk_18.z = mUnk_6c;
        mUnk_50 = 0;
    }
    if (mUnk_60 != 0) {
        mUnk_60--;
        func_v5();
    } else {
        s32 n;
        u32 m;
        mUnk_60 = func_020b2bd4(&data_020f44bc->mUnk_04, 0x12c) + 0x12c;
        n = 0x4000;
        if (p->vfunc_08() == 2) {
            s32 i = p->vfunc_10();
            Unk020f18b4B *q = data_020f18b4->mUnk_134;
            u8 *e;
            if (q != 0) {
                e = q->mUnk_20 + i * 24;
            } else {
                e = 0;
            }
            n = ((u16 *) e)[6] << 9;
        }
        mUnk_18.x = mUnk_64;
        mUnk_18.y = mUnk_68;
        mUnk_18.z = mUnk_6c;
        m = n * 2 - 1;
        mUnk_18.x += func_020a56b8_inline(&data_020f44bc->mUnk_04, m) - (n = n - 1u);
        mUnk_18.z += func_020a56b8_inline(&data_020f44bc->mUnk_04, m) - n;
        mUnk_50 = 0;
    }
    ControlWalk::func_v2(a);
}

s32 ScriptControlRandomWalk::func_v8(Unk020067acC *a) {
    a->mUnk_00 = mUnk_5c;
    a->mUnk_04 = mUnk_64;
    a->mUnk_08 = mUnk_68;
    s32 r = mUnk_6c;
    a->mUnk_0c = r;
    return r;
}

void ScriptControlRandomWalk::func_v9(Unk020067acC *a) {
    mUnk_5c = a->mUnk_00;
    if (mUnk_5c == 0) {
        mUnk_64 = a->mUnk_04;
        mUnk_68 = a->mUnk_08;
        mUnk_6c = a->mUnk_0c;
    }
    mUnk_60 = 0;
}

s32 ScriptControlRandomWalk::func_v7(s32 a, s32 b, s32 c) {
    return 0x8003;
}

s32 ScriptControlLookPlayer::func_v7(s32 a, s32 b) {
    return 0x8002;
}

s32 ScriptControlRandomDir::func_v7(s32 a, s32 b) {
    return 0x8001;
}

#pragma thumb off
