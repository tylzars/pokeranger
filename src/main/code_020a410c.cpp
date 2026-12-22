#include "main/code_020a410c.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b2bb8.h"
#include "main/code_02017b34.h"
#include "main/code_02007818.h"
#include "main/code_020b126c.h"
#include "main/code_020b132c.h"
#include "main/code_020b46fc.h"
#include "main/code_02020478.h"
#include "main/code_020a5d28.h"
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
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_0206facc.h"
#include "main/code_02092d04.h"
#include "main/code_02097f4c.h"
#include "main/code_0209b054.h"
#include "main/code_0209b118.h"
#include "main/code_0209b1a4.h"
#include "main/code_0209b244.h"
#include "main/code_02016f20.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_0207018c.h"
#include "main/code_02047c6c.h"
#include "main/code_020701e4.h"
#include "main/code_0209af3c.h"
#include "main/code_02007bc4.h"
#include "main/code_02097e70.h"
#include "main/code_02098a3c.h"
#include "main/code_020a2fb4.h"
#include "main/code_02019218.h"
#include "main/code_02002708.h"
#include "main/code_020029a8.h"
#include "main/code_0201a104.h"
#include "main/code_02047acc.h"
#include "main/code_0204f568.h"
#include "main/code_0209abc0.h"
#include "main/code_0209b1dc.h"
#include "main/code_0209b2f0.h"
#include "main/code_020d93b4.h"

#pragma thumb on

static inline s32 func_020a56b8_inline(Unk020b2bfc *r, u32 n) {
    u32 a;
    r->mUnk_04 *= 0x5d588b65;
    a = r->mUnk_04;
    r->mUnk_04 *= 0x5d588b65;
    return ((u64) ((a & 0xffff0000) | (r->mUnk_04 >> 16)) * n) >> 32;
}

s32 ScriptControlRandomWalk::func_v8(Unk020067acC *a) {
    a->mUnk_00 = mUnk_5c;
    a->mUnk_04 = mUnk_64;
    a->mUnk_08 = mUnk_68;
    s32 r = mUnk_6c;
    a->mUnk_0c = r;
    return r;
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

Unk020f4fb0 *func_020a5b24(Unk020f4fb0 *a) {
    func_020b4828(data_020f4ff0, 0);
    data_020f4fb0 = 0;
    return a;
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
#pragma thumb off

#pragma thumb on

s32 func_020a410c(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, a->mUnk_34[a->mUnk_28--]);
    if (o != 0) {
        s32 c = func_020a5304(x);
        Vec3 v;
        __clear(&v, 12);
        s32 d;
        if (c >= 0) {
            d = data_020df688[(((c << 16) / 0x6488 & 0xffff) >> 4) * 2];
        } else {
            d = -data_020df688[(((-c << 16) / 0x6488 & 0xffff) >> 4) * 2];
        }
        v.x = -d;
        if (c < 0) {
            c = -c;
        }
        v.z = -data_020df688[(((c << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
        Vec3 w = *o->vfunc_130();
        w.x = w.x + (s32) (((s64) v.x * 0x2000 + 0x800) >> 12);
        w.z = w.z + (s32) (((s64) v.z * 0x2000 + 0x800) >> 12);
        func_02002bcc(data_020f1884, (Unk02003260A *) o, &w);
        o->mUnk_418 = o->mUnk_418 | 2;
    }
    return 3;
}

s32 func_020a422c(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, a->mUnk_34[a->mUnk_28--]);
    UnkStruct_020a2fb4B *u = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, x);
    if (o != 0 && u != 0) {
        func_02002cd8(data_020f1884, (Unk02003260A *) o, (Unk02003260A *) u, 0x6488);
        o->mUnk_418 = o->mUnk_418 | 2;
    }
    return 3;
}

s32 func_020a4294(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, a->mUnk_34[a->mUnk_28--]);
    UnkStruct_020a2fb4B *u = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, x);
    if (o != 0 && u != 0) {
        func_02002c68(data_020f1884, (Unk02003260A *) o, (Unk02003260A *) u, 0x6488);
        o->mUnk_418 = o->mUnk_418 | 2;
    }
    return 3;
}

s32 func_020a42fc(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, a->mUnk_34[a->mUnk_28--]);
    if (o != 0) {
        CharacterMgr *t = data_020f1884;
        func_02002d48(t, (Unk02003260A *) o, func_020a5304(x), 0x6488);
        o->mUnk_418 = o->mUnk_418 | 2;
    }
    return 3;
}

s32 func_020a4358(UnkStruct_020a2fb4 *a) {
    UnkStruct_020a2fb4B *o;
    s32 x = a->mUnk_34[a->mUnk_28--];
    s32 y = a->mUnk_34[a->mUnk_28--];
    o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, a->mUnk_34[a->mUnk_28--]);
    if (o != 0) {
        if (x == 0) {
            s32 i;
            for (i = y; x == 0; i++) {
                Vec3 v;
                v = func_02047acc((int) data_020f44bc, i);
                if (v.x == 0 && v.z == 0) {
                    x = i - 1;
                }
            }
        }
        func_02002a0c(data_020f1884, (Unk02003260A *) o, y, x);
        o->mUnk_418 = o->mUnk_418 | 2;
    }
    return 3;
}

s32 func_020a43e4(UnkStruct_020a2fb4 *a) {
    UnkStruct_020a2fb4B *o;
    s32 x = a->mUnk_34[a->mUnk_28--];
    s32 y = a->mUnk_34[a->mUnk_28--];
    o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, a->mUnk_34[a->mUnk_28--]);
    if (o != 0) {
        if (x == 0) {
            s32 i;
            for (i = y; x == 0; i++) {
                Vec3 v;
                v = func_02047acc((int) data_020f44bc, i);
                if (v.x == 0 && v.z == 0) {
                    x = i - 1;
                }
            }
        }
        func_02002b94(data_020f1884, (Unk02003260A *) o, y, x);
        o->mUnk_418 = o->mUnk_418 | 2;
    }
    return 3;
}

s32 func_020a4470(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, a->mUnk_34[a->mUnk_28--]);
    if (o != 0) {
        Vec3 v = func_0209b054(data_020f475c, x);
        func_02002af4(data_020f1884, (Unk02003260A *) o, &v);
        o->mUnk_418 = o->mUnk_418 | 2;
    }
    return 3;
}

s32 func_020a44e0(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, a->mUnk_34[a->mUnk_28--]);
    if (o != 0) {
        Vec3 v = func_0209b054(data_020f475c, x);
        func_02002bcc(data_020f1884, (Unk02003260A *) o, &v);
        o->mUnk_418 = o->mUnk_418 | 2;
    }
    return 3;
}

s32 func_020a4550(UnkStruct_020a2fb4 *a) {
    return 3;
}

s32 func_020a4554(UnkStruct_020a2fb4 *a) {
    return 3;
}

s32 func_020a4558(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    Unk020346f0H *p = data_020f18c8->vfunc_54(0);
    s32 n = 0;
    s32 i;
    for (i = 0; i < p->mUnk_06; i++) {
        if (p->mUnk_10[i].mUnk_04 != 0 && x == p->mUnk_10[i].mUnk_00) {
            n++;
        }
    }
    a->mUnk_34[++a->mUnk_28] = n;
    return 3;
}

s32 func_020a45b4(UnkStruct_020a2fb4 *a) {
    Unk020346f0H *p = data_020f18c8->vfunc_54(0);
    s32 n = 0;
    s32 i;
    for (i = 0; i < p->mUnk_06; i++) {
        if (p->mUnk_10[i].mUnk_04 != 0) {
            n++;
        }
    }
    a->mUnk_34[++a->mUnk_28] = n;
    return 3;
}

s32 func_020a45fc(UnkStruct_020a2fb4 *a) {
    data_020f18c8->vfunc_46(0);
    return 3;
}

s32 func_020a4618(UnkStruct_020a2fb4 *a) {
    data_020f18c8->vfunc_46(1);
    return 3;
}

s32 func_020a4634(UnkStruct_020a2fb4 *a) {
    data_020f18c8->vfunc_68(a->mUnk_160, 0, 0);
    return 3;
}

s32 func_020a4660(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    s32 i = a->mUnk_28--;
    data_020f18c8->vfunc_68(a->mUnk_160, a->mUnk_34[i], x != 0 ? 1 : 0);
    return 3;
}

s32 func_020a46ac(UnkStruct_020a2fb4 *a, s32 b) {
    if (b == 0) {
        func_02070aac(data_020f4724, 7, 128, 96, 0);
        return 1;
    }
    Unk020f4724B *p = data_020f4724->mUnk_09c;
    s32 r = p != 0 ? p->vfunc_19() : -1;
    if (r == -1) {
        return 1;
    }
    a->mUnk_34[++a->mUnk_28] = r;
    return 3;
}

s32 func_020a4708(UnkStruct_020a2fb4 *a, s32 b) {
    if (b == 0) {
        a->mUnk_190->mUnk_4d |= 7;
        a->mUnk_190 = 0;
        func_020026c0(data_020f1884, 0);
        return 1;
    }
    return 3;
}

s32 func_020a4744(UnkStruct_020a2fb4 *a, s32 b) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    if (b == 0) {
        MessageWindow *p = a->mUnk_190;
        if (p != 0) {
            if (p != 0) {
                p->~MessageWindow();
                ::operator delete(p);
            }
        }
        a->mUnk_190 = func_0209ac60(2, 0, x);
        s32 c = a->mUnk_19c;
        s32 d = a->mUnk_198;
        if ((d | c) != 0) {
            a->mUnk_190->func_02099b80(c, d);
            a->mUnk_198 = 0;
            a->mUnk_19c = 0;
        }
        if (a->mUnk_194 == 0) {
            MessageWindow *q = a->mUnk_190;
            q->mUnk_51 = 2;
            q->mUnk_52 = 1;
        }
        return 1;
    }
    if ((a->mUnk_190->mUnk_4d & 2) <= 0 && (a->mUnk_190->mUnk_4d & 8) <= 0) {
        return 1;
    }
    return 3;
}

s32 func_020a47f0(UnkStruct_020a2fb4 *a, s32 b) {
    MessageWindow *p = a->mUnk_190;
    if (p != 0) {
        if (b == 0) {
            p->mUnk_4d |= 7;
            func_020026c0(data_020f1884, 0);
            return 1;
        }
        a->mUnk_190 = 0;
        return 3;
    }
    if (b == 0) {
        func_0209abe0(6);
        func_020026c0(data_020f1884, 0);
        return 1;
    }
    if (func_0209abc0(6) != 0) {
        return 3;
    }
    return 1;
}

s32 func_020a485c(UnkStruct_020a2fb4 *a, s32 b) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    s32 y = a->mUnk_34[a->mUnk_28--];
    if (b == 0) {
        UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, y);
        if (o != 0) {
            o->mUnk_418 &= 0xfffffc1f;
            o->mUnk_418 |= 0x100;
            MessageWindow *p = a->mUnk_190;
            if (p != 0) {
                if (p != 0) {
                    p->~MessageWindow();
                    ::operator delete(p);
                }
            }
            a->mUnk_190 = func_0209ac60(1, y, x);
            s32 c = a->mUnk_19c;
            s32 d = a->mUnk_198;
            if ((d | c) != 0) {
                a->mUnk_190->func_02099b80(c, d);
                a->mUnk_198 = 0;
                a->mUnk_19c = 0;
            }
            if (a->mUnk_194 == 0) {
                MessageWindow *q = a->mUnk_190;
                q->mUnk_51 = 2;
                q->mUnk_52 = 1;
            }
            a->mUnk_194 = 0xff;
        }
        return 1;
    }
    if ((a->mUnk_190->mUnk_4d & 2) <= 0 && (a->mUnk_190->mUnk_4d & 8) <= 0) {
        return 1;
    }
    return 3;
}

s32 func_020a4950(UnkStruct_020a2fb4 *a) {
    return 3;
}

s32 func_020a4954(UnkStruct_020a2fb4 *a) {
    return 3;
}

s32 func_020a4958(UnkStruct_020a2fb4 *a) {
    return 3;
}

s32 func_020a495c(UnkStruct_020a2fb4 *a) {
    return 3;
}

s32 func_020a4960(UnkStruct_020a2fb4 *a) {
    return 3;
}

s32 func_020a4964(UnkStruct_020a2fb4 *a) {
    return 3;
}

s32 func_020a4968(UnkStruct_020a2fb4 *a) {
    return 3;
}

s32 func_020a496c(UnkStruct_020a2fb4 *a) {
    data_020f18c8->vfunc_49(0);
    return 3;
}

s32 func_020a4988(UnkStruct_020a2fb4 *a) {
    data_020f18c8->vfunc_49(1);
    return 3;
}

s32 func_020a49a4(UnkStruct_020a2fb4 *a) {
    ((ModeMgr *) data_020f18c8)->func_0201e834(0);
    return 3;
}

s32 func_020a49bc(UnkStruct_020a2fb4 *a) {
    ((ModeMgr *) data_020f18c8)->func_0201e834(1);
    return 3;
}

s32 func_020a49d4(UnkStruct_020a2fb4 *a) {
    a->mUnk_24 = a->mUnk_34[a->mUnk_28--];
    return 3;
}

s32 func_020a49e8(UnkStruct_020a2fb4 *a) {
    if (func_0209b1e4(a->mUnk_08, a->mUnk_34[a->mUnk_28--]) != 0) {
        return 3;
    }
    return 1;
}

s32 func_020a4a10(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    s32 r = func_02007818(&a->mUnk_154) != 0 ? a->mUnk_154 : 0;
    a->mUnk_34[++a->mUnk_28] = func_0209b2f0(a->mUnk_08, x, a->mUnk_160, (Unk02003260A *) r);
    return 3;
}

s32 func_020a4a60(UnkStruct_020a2fb4 *a) {
    func_0209b748((Unk0209b244B *) a, a->mUnk_34[a->mUnk_28--]);
    return 3;
}

s32 func_020a4a7c(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    a->mUnk_34[++a->mUnk_28] = ~x;
    return 3;
}

s32 func_020a4a9c(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    a->mUnk_28 = a->mUnk_28 + 1;
    a->mUnk_34[a->mUnk_28] = x == 0 ? 1 : 0;
    return 3;
}

s32 func_020a4ac4(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    a->mUnk_34[++a->mUnk_28] = -x;
    return 3;
}

s32 func_020a4ae4(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    s32 y = a->mUnk_34[a->mUnk_28--];
    a->mUnk_34[++a->mUnk_28] = y >> x;
    return 3;
}

s32 func_020a4b10(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    s32 y = a->mUnk_34[a->mUnk_28--];
    a->mUnk_34[++a->mUnk_28] = y << x;
    return 3;
}

s32 func_020a4b3c(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    s32 y = a->mUnk_34[a->mUnk_28--];
    a->mUnk_28 = a->mUnk_28 + 1;
    a->mUnk_34[a->mUnk_28] = y < x ? 1 : 0;
    return 3;
}

s32 func_020a4b70(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    s32 y = a->mUnk_34[a->mUnk_28--];
    a->mUnk_28 = a->mUnk_28 + 1;
    a->mUnk_34[a->mUnk_28] = y > x ? 1 : 0;
    return 3;
}

s32 func_020a4ba4(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    s32 y = a->mUnk_34[a->mUnk_28--];
    a->mUnk_28 = a->mUnk_28 + 1;
    a->mUnk_34[a->mUnk_28] = y != x ? 1 : 0;
    return 3;
}

s32 func_020a4bd8(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    s32 y = a->mUnk_34[a->mUnk_28--];
    a->mUnk_28 = a->mUnk_28 + 1;
    a->mUnk_34[a->mUnk_28] = y == x ? 1 : 0;
    return 3;
}

s32 func_020a4c0c(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    s32 y = a->mUnk_34[a->mUnk_28--];
    a->mUnk_28 = a->mUnk_28 + 1;
    a->mUnk_34[a->mUnk_28] = y <= x ? 1 : 0;
    return 3;
}

s32 func_020a4c40(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    s32 y = a->mUnk_34[a->mUnk_28--];
    a->mUnk_28 = a->mUnk_28 + 1;
    a->mUnk_34[a->mUnk_28] = y >= x ? 1 : 0;
    return 3;
}

s32 func_020a4c74(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    s32 y = a->mUnk_34[a->mUnk_28--];
    s32 r = (y != 0 || x != 0) ? 1 : 0;
    a->mUnk_34[++a->mUnk_28] = r;
    return 3;
}

s32 func_020a4cac(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    s32 y = a->mUnk_34[a->mUnk_28--];
    s32 r = (y != 0 && x != 0) ? 1 : 0;
    a->mUnk_34[++a->mUnk_28] = r;
    return 3;
}

s32 func_020a4ce4(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    s32 y = a->mUnk_34[a->mUnk_28--];
    a->mUnk_34[++a->mUnk_28] = y ^ x;
    return 3;
}

s32 func_020a4d10(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    s32 y = a->mUnk_34[a->mUnk_28--];
    a->mUnk_34[++a->mUnk_28] = y | x;
    return 3;
}

s32 func_020a4d3c(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    s32 y = a->mUnk_34[a->mUnk_28--];
    a->mUnk_34[++a->mUnk_28] = y & x;
    return 3;
}

s32 func_020a4d68(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    s32 y = a->mUnk_34[a->mUnk_28--];
    a->mUnk_34[++a->mUnk_28] = y % x;
    return 3;
}

s32 func_020a4d9c(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    s32 y = a->mUnk_34[a->mUnk_28--];
    a->mUnk_34[++a->mUnk_28] = y / x;
    return 3;
}

s32 func_020a4dd0(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    s32 y = a->mUnk_34[a->mUnk_28--];
    a->mUnk_34[++a->mUnk_28] = y * x;
    return 3;
}

s32 func_020a4dfc(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    s32 y = a->mUnk_34[a->mUnk_28--];
    a->mUnk_34[++a->mUnk_28] = y - x;
    return 3;
}

s32 func_020a4e28(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    s32 y = a->mUnk_34[a->mUnk_28--];
    a->mUnk_34[++a->mUnk_28] = y + x;
    return 3;
}

s32 func_020a4e54(UnkStruct_020a2fb4 *a, s32 b) {
    return (a->*data_020f4860[*a->mUnk_14++])(b);
}

void func_020a4e84(UnkStruct_020a2fb4 *a) {}

void func_020a4e88(UnkStruct_020a2fb4 *a) {}

void func_020a4e8c(UnkStruct_020a2fb4 *a) {}

void func_020a4e90(UnkStruct_020a2fb4 *a) {}

void func_020a4e94(UnkStruct_020a2fb4 *a) {}

void func_020a4e98(UnkStruct_020a2fb4 *a) {}

void func_020a4e9c(UnkStruct_020a2fb4 *a) {}

void func_020a4ea0(UnkStruct_020a2fb4 *a) {}

void func_020a4ea4(UnkStruct_020a2fb4 *a) {}

void func_020a4ea8(UnkStruct_020a2fb4 *a) {
    s32 c = (s32) a->mUnk_14 + 4;
    a->mUnk_fc[++a->mUnk_13c] = c;
    s32 d = (s32) a->mUnk_1c;
    a->mUnk_fc[++a->mUnk_13c] = d;
    s32 e = a->mUnk_20;
    a->mUnk_fc[++a->mUnk_13c] = e;
    a->mUnk_1c = (u8 *) func_020a50f8(a);
    a->mUnk_14 = a->mUnk_1c;
    a->mUnk_20 = func_020a50f8(a) + 4;
}

void func_020a4f04(UnkStruct_020a2fb4 *a) {
    a->mUnk_150--;
}

void func_020a4f14(UnkStruct_020a2fb4 *a) {
    s32 n = func_020a50f8(a);
    s32 v = a->mUnk_140[a->mUnk_150];
    if ((v & 1) == 0) {
        if (n == v >> 1) {
            a->mUnk_34[++a->mUnk_28] = 1;
            a->mUnk_140[a->mUnk_150] |= 1;
            return;
        }
        a->mUnk_34[++a->mUnk_28] = 0;
        return;
    }
    a->mUnk_34[++a->mUnk_28] = 1;
}

void func_020a4f80(UnkStruct_020a2fb4 *a) {
    s32 n = func_020a5128(a);
    s32 v = a->mUnk_140[a->mUnk_150];
    if ((v & 1) == 0) {
        if (n == v >> 1) {
            a->mUnk_34[++a->mUnk_28] = 1;
            a->mUnk_140[a->mUnk_150] |= 1;
            return;
        }
        a->mUnk_34[++a->mUnk_28] = 0;
        return;
    }
    a->mUnk_34[++a->mUnk_28] = 1;
}

void func_020a4fec(UnkStruct_020a2fb4 *a) {
    s32 n = func_020a5140(a);
    s32 v = a->mUnk_140[a->mUnk_150];
    if ((v & 1) == 0) {
        if (n == v >> 1) {
            a->mUnk_34[++a->mUnk_28] = 1;
            a->mUnk_140[a->mUnk_150] |= 1;
            return;
        }
        a->mUnk_34[++a->mUnk_28] = 0;
        return;
    }
    a->mUnk_34[++a->mUnk_28] = 1;
}

void func_020a5058(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    a->mUnk_140[++a->mUnk_150] = x << 1;
}

void func_020a5084(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    if (x == 0) {
        a->mUnk_14 = (u8 *) func_020a50f8(a);
    } else {
        a->mUnk_14 = a->mUnk_14 + 4;
    }
}

void func_020a50a8(UnkStruct_020a2fb4 *a) {
    a->mUnk_14 = (u8 *) func_020a50f8(a);
}

void func_020a50b4(UnkStruct_020a2fb4 *a) {
    a->mUnk_14 = a->mUnk_1c + a->mUnk_20 - 2;
}

void func_020a50c0(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    if (x > 0) {
        a->mUnk_28 = a->mUnk_28 + 1;
        a->mUnk_34[a->mUnk_28] = x - 1;
        a->mUnk_14 = a->mUnk_14 + 4;
    } else {
        a->mUnk_14 = (u8 *) func_020a50f8(a);
    }
}

u32 func_020a50f8(UnkStruct_020a2fb4 *a) {
    u32 r = *a->mUnk_14++;
    r |= *a->mUnk_14++ << 8;
    r |= *a->mUnk_14++ << 16;
    r |= *a->mUnk_14++ << 24;
    return r;
}

u32 func_020a5128(UnkStruct_020a2fb4 *a) {
    u32 r = *a->mUnk_14++;
    r |= *a->mUnk_14++ << 8;
    return r;
}

u32 func_020a5140(UnkStruct_020a2fb4 *a) {
    return *a->mUnk_14++;
}

void func_020a514c(UnkStruct_020a2fb4 *a) {
    s32 x = a->mUnk_34[a->mUnk_28--];
    a->mUnk_84[a->mUnk_30 + *a->mUnk_14++] = x;
}

void func_020a5170(UnkStruct_020a2fb4 *a) {
    a->mUnk_28--;
}

void func_020a5178(UnkStruct_020a2fb4 *a) {
    s32 v = a->mUnk_84[a->mUnk_30 + *a->mUnk_14++];
    a->mUnk_34[++a->mUnk_28] = v;
}

void func_020a519c(UnkStruct_020a2fb4 *a) {
    s32 v = func_020a50f8(a);
    a->mUnk_34[++a->mUnk_28] = v;
}

void func_020a51b4(UnkStruct_020a2fb4 *a) {
    s32 v = func_020a5128(a);
    if (v >= 0x8000) {
        v -= 0x10000;
    }
    a->mUnk_34[++a->mUnk_28] = v;
}

void func_020a51e0(UnkStruct_020a2fb4 *a) {
    s32 v = *a->mUnk_14++;
    if (v >= 0x80) {
        v -= 0x100;
    }
    a->mUnk_34[++a->mUnk_28] = v;
}

void func_020a5204(UnkStruct_020a2fb4 *a) {
    a->mUnk_30 = a->mUnk_fc[a->mUnk_13c--];
    if (a->mUnk_13c != -1) {
        a->mUnk_20 = a->mUnk_fc[a->mUnk_13c--];
        a->mUnk_1c = (u8 *) a->mUnk_fc[a->mUnk_13c--];
        a->mUnk_14 = (u8 *) a->mUnk_fc[a->mUnk_13c--];
    } else {
        a->mUnk_24 = 1;
    }
}

void func_020a525c(UnkStruct_020a2fb4 *a) {
    s32 t = a->mUnk_30;
    a->mUnk_fc[++a->mUnk_13c] = t;
    a->mUnk_30 = a->mUnk_30 - *a->mUnk_14++;
}

void func_020a5288(UnkStruct_020a2fb4 *a) {
    s32 r = a->mUnk_10;
    while (a->mUnk_24 == 0) {
        u8 v1 = *a->mUnk_14++;
        if (v1 != 0x9a) {
            (a->*data_020f4760[v1 - 0x80])();
        } else {
            s32 s = a->mUnk_28;
            r = func_020a4e54(a, r);
            if (r == 3) {
                r = 0;
            } else {
                a->mUnk_14 = a->mUnk_14 - 2;
                a->mUnk_28 = s;
                break;
            }
        }
    }
    a->mUnk_10 = r;
    if (a->mUnk_24 != 0) {
        a->mUnk_24--;
    }
}

void func_020a52fc(UnkStruct_020a2fb4 *a) {
    func_020a5288(a);
}

s32 func_020a5304(s32 a) {
    if (a <= 4) {
        return a * 0xc91;
    }
    return (8 - a) * -0xc91;
}

void func_020a5320(s32 a, s32 b) {
    s32 n = *(s32 *) ((u8 *) data_020f18ac + a * 0x1340 + 0x60fc);
    s32 i;
    for (i = 0; i < n; i++) {
        UnkStruct_020a2fb4B *o =
            (UnkStruct_020a2fb4B *) func_02017b74((Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + a * 0x1340), i);
        if (o != 0 && o->vfunc_08() == 2 && o->vfunc_08() == 1 && o->vfunc_08() == 4) {
            if (b != 0) {
                o->mUnk_2bf |= 0x20;
            } else {
                o->mUnk_2bf &= ~0x20;
            }
        }
    }
}

s32 func_020a53b0(s32 a) {
    s32 r;
    switch (a) {
        case 0:
            r = 0;
            break;
        case 1:
            r = (s32) (func_0201a2bc((Unk0201a2bc *) data_020f18b0, 0x13000000) / 60);
            break;
        case 2: {
            s64 t = func_0201a180(data_020f18b0, 0x14000000);
            r = (s32) (t / 0x4000);
            if (t > 0 && r == 0) {
                r = 1;
            }
            break;
        }
        case 3: {
            s64 t = func_0201a180(data_020f18b0, 0x14000001);
            r = (s32) (t / 0x4000);
            if (t > 0 && r == 0) {
                r = 1;
            }
            break;
        }
        case 4:
            r = func_0201a62c(data_020f18b0, 0x11200014);
            break;
        case 5:
            r = func_0201a62c(data_020f18b0, 0x11200015);
            break;
    }
    return r;
}

void func_020a546c(s32 a, s32 b) {
    switch (a) {
        case 0:
            func_0201f158((Unk0201f158 *) data_020f18c8, data_020f18d4);
            break;
        case 1:
            func_0201f158((Unk0201f158 *) data_020f18c8, data_020f18f4);
            break;
        case 2:
            func_0201f158((Unk0201f158 *) data_020f18c8, data_020f18ec);
            break;
        case 3:
            func_0201f158((Unk0201f158 *) data_020f18c8, data_020f18e0);
            break;
        case 4:
            data_020f18c8->vfunc_99(b);
            break;
    }
}

void func_020a54ec(s32 a, s32 b, s32 c) {
    UnkStruct_020a2fb4B *o =
        (UnkStruct_020a2fb4B *) func_02017b74((Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + a * 0x1340), 0);
    switch (b) {
        case 0:
            func_0204fad4((Map *) o->mUnk_2f8, 0, c, 0);
            break;
        case 1:
            func_0204fad4((Map *) o->mUnk_2f8, 0, c, 0xffff);
            break;
        case 2:
            func_0204fad4((Map *) o->mUnk_2f8, 1, c, 0xffff);
            break;
    }
}

s32 func_020a555c(s32 a) {
    return ((Unk02092d04N *) data_020f4734->mUnk_08)[a].mUnk_00->mUnk_00;
}

s32 func_020a5570(s32 a) {
    return data_020f398c->mUnk_00[a].mUnk_00->mUnk_22;
}

inline Control::~Control() {
    mUnk_04 = 0;
}

ScriptControlRandomDir::~ScriptControlRandomDir() {}

ScriptControlLookPlayer::~ScriptControlLookPlayer() {}

ScriptControlRandomWalk::~ScriptControlRandomWalk() {}

s32 ScriptControlRandomDir::func_v7(s32 a, s32 b) {
    return 0x8001;
}

s32 ScriptControlLookPlayer::func_v7(s32 a, s32 b) {
    return 0x8002;
}

s32 ScriptControlRandomWalk::func_v7(s32 a, s32 b, s32 c) {
    return 0x8003;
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
#pragma thumb off
