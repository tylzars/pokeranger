#include "main/code_0201233c.h"
#include "main/code_0200f410.h"
#include "main/code_020020d4.h"
#include "main/code_020585a8.h"
#include "main/code_02058000.h"
#include "main/code_02013eb4.h"
#include "main/code_020b2bd4.h"
#include "main/code_020daa10.h"
#include "main/code_0200cd7c.h"
#include "main/code_02012ef4.h"
#include "main/code_0200568c.h"
#include "main/code_02006dbc.h"
#include "main/code_02064440.h"
#include "main/code_02002e6c.h"
#include "main/code_020147d4.h"
#include "main/code_0201a654.h"
#include "main/code_0201c424.h"
#include "main/code_0200a0d8.h"
#include "main/code_02001afc.h"
#include "main/code_02003e88.h"

#pragma thumb off

s32 func_0201233c(UnkStruct_02007bc4 *a) {
    Vec3 v = *a->vfunc_130();
    Vec3 w;
    Vec3 q;
    Vec3 r;
    Unk0201233cA s;
    s32 i;
    s32 j;
    func_020b1468(&w, 0, 0, 0x400);
    Vec3 *p = a->vfunc_130();
    q.x = p->x;
    q.y = p->y;
    q.z = p->z;
    r.z = q.z;
    r.x = q.x;
    r.y = q.y;
    r.z = q.z + 0x1000;
    for (i = 0; i < 72; i++) {
        if (func_02058510(&a->mUnk_2fc, &r, 246) == 0) {
            break;
        }
        func_020b144c(&q, &r);
        r.z = r.z + 0x1000;
    }
    if (i == 72) {
        a->mUnk_724 = v.x;
        a->mUnk_728 = v.y;
        a->mUnk_72c = v.z;
        return 0;
    }
    s = *(Unk0201233cA *) &a->mUnk_2fc;
    s.mUnk_04 = s.mUnk_04 + 0x400;
    s.mUnk_08 = func_02058668((s32) &s, s.mUnk_04);
    s.mUnk_0c.mUnk_00 = 246;
    for (j = 0; j < 20; j++) {
        if (func_020587c8(&s, &q) != 0) {
            break;
        }
        q.z = q.z + 0x200;
    }
    a->mUnk_724 = q.x;
    a->mUnk_728 = q.y;
    a->mUnk_72c = q.z;
    q.y = v.y + (a->mUnk_72c - v.z);
    a->mUnk_384 = q.x;
    a->mUnk_388 = q.y;
    a->mUnk_38c = q.z;
    a->mUnk_70c = (a->mUnk_62c->mUnk_ac << 9) / 3600;
    return 1;
}

void func_02012574(UnkStruct_02007bc4 *a) {
    Vec3 v = *a->vfunc_130();
    s32 i;
    for (i = 0; i < 96; i++) {
        Vec3 *p = a->vfunc_130();
        v.x = p->x;
        v.y = p->y;
        v.z = p->z;
        v.z = v.z - (i << 9);
        if (func_02058510(&a->mUnk_2fc, &v, 6) != 0) {
            break;
        }
    }
    v.z = v.z - 0x800;
    a->mUnk_734 = a->vfunc_130()->z - v.z;
}

void func_02012630(UnkStruct_02007bc4 *a, s32 b) {
    if (b == ((a->mUnk_418 & 0x800) != 0)) {
        return;
    }
    if (b != 0) {
        a->mUnk_418 = a->mUnk_418 | 0x800;
    } else {
        a->mUnk_418 = a->mUnk_418 & ~0x800;
    }
    if (b != 0) {
        func_020140ac(a, a->mUnk_6b4);
        if (a->mUnk_750 != 0 && a->mUnk_6b8.mUnk_00 != 0) {
            func_02014094(a, a->mUnk_6b4);
        }
    } else {
        a->mUnk_6b4 = a->vfunc_138();
    }
}

void func_020126c0(UnkStruct_02007bc4 *a) {
    s32 b;
    if (a->mUnk_684 != 0) {
        if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
            func_02012810(a, a->mUnk_67c);
            func_0201276c(a, a->mUnk_67c);
        }
    } else if (a->mUnk_688 != 0) {
        if (func_02013ef0(a) != 0) {
            a->mUnk_688 = a->mUnk_688 - 1;
            if (a->mUnk_688 == 0) {
                b = func_02013f54(a, a->mUnk_67c);
                if (func_02012810(a, b) != 0) {
                    a->mUnk_684 = b;
                }
            }
        }
    }
}

void func_0201276c(UnkStruct_02007bc4 *a, s32 b) {
    if (func_02013f54(a, b) == 0) {
        a->mUnk_688 = 0;
    } else {
        a->mUnk_688 =
            a->mUnk_62c->mUnk_c8 + func_020b2bd4(&data_020f44bc->mUnk_04, a->mUnk_62c->mUnk_ca - a->mUnk_62c->mUnk_c8);
    }
    a->mUnk_684 = 0;
}

void func_020127d0(UnkStruct_02007bc4 *a, s32 b) {
    if (a->mUnk_67c != b) {
        if (func_02012810(a, b) != 0) {
            func_0201276c(a, b);
        }
        a->mUnk_67c = b;
    }
}

s32 func_02012810(UnkStruct_02007bc4 *a, s32 b) {
    s32 f;
    s32 c;
    s32 d;
    s32 e;
    f = 0;
    c = data_020dc87c[b].mUnk_00;
    if (a->mUnk_750 != 0) {
        c = data_020dc888[b].mUnk_00;
    }
    if (c == 14) {
        switch (a->mUnk_750) {
            case 1:
                c = 24;
                break;
            case 2:
                c = 27;
                break;
            case 3:
                c = 29;
                break;
            default:
                c = 1;
                break;
        }
    } else if (c == 15) {
        switch (a->mUnk_750) {
            case 1:
                c = 25;
                break;
            case 2:
                c = 28;
                break;
            case 3:
                c = 30;
                break;
            default:
                c = 3;
                break;
        }
    } else if (c == 16) {
        switch (a->mUnk_750) {
            case 1:
                c = 26;
                break;
            case 2:
                c = 27;
                break;
            case 3:
                c = 29;
                break;
            default:
                c = 3;
                break;
        }
    }
    d = ((s32 *) &a->mUnk_574)[c];
    if (d == 0 && c != data_020dc88c[b].mUnk_00) {
        f = func_02012810(a, data_020dc88c[b].mUnk_00);
    } else {
        if (d != 0) {
            if (a->mUnk_6ac != data_020dc890[c].mUnk_00[a->mUnk_550->mUnk_04]) {
                a->mUnk_6ac = data_020dc890[c].mUnk_00[a->mUnk_550->mUnk_04];
                a->mUnk_694 = 0;
            }
            a->mUnk_404 = data_020dc890[c].mUnk_00[a->mUnk_550->mUnk_04];
            if (a->mUnk_68c != 0 && ((s32 *) a->mUnk_690)[c] != 0) {
                func_020070c8((Unk02007048 *) a->mUnk_68c, (Unk02007048B *) ((s32 *) a->mUnk_690)[c]);
                a->mUnk_696 = c;
                a->mUnk_69c = -1;
                a->mUnk_69a = 0;
                a->mUnk_6a4 = 0;
                func_02007960((Unk02007960 *) &a->mUnk_68c);
            }
            f = 1;
        }
        if (a->mUnk_750 != 0 && a->mUnk_6b8.mUnk_00 != 0) {
            e = data_020dc89c[b].mUnk_00;
            if (a->mUnk_6b8.mUnk_20 != data_020dc8a0[e].mUnk_00[0]) {
                a->mUnk_6b8.mUnk_20 = data_020dc8a0[e].mUnk_00[0];
                a->mUnk_6b8.mUnk_08 = 0;
            }
            if (a->mUnk_6b8.mUnk_00 != 0 && ((s32 *) a->mUnk_6b8.mUnk_04)[e] != 0) {
                func_020070c8((Unk02007048 *) a->mUnk_6b8.mUnk_00, (Unk02007048B *) ((s32 *) a->mUnk_6b8.mUnk_04)[e]);
                a->mUnk_6b8.mUnk_0a = e;
                a->mUnk_6b8.mUnk_10 = -1;
                a->mUnk_6b8.mUnk_0e = 0;
                a->mUnk_6b8.mUnk_18 = 0;
                func_02007960((Unk02007960 *) &a->mUnk_6b8);
            }
        }
    }
    return f;
}

void func_02012a88(UnkStruct_02007bc4 *a, Vec3 *b) {
    a->mUnk_384 = b->x;
    a->mUnk_388 = b->y;
    a->mUnk_38c = b->z;
    if (a->mUnk_5f0 > 33) {
        func_02010114(a);
    }
}

s32 func_02012ac0(UnkStruct_02007bc4 *a) {
    if (a->mUnk_5f0 == 37) {
        return 0;
    }
    if (a->mUnk_5f0 == 36) {
        return 0;
    }
    if (a->mUnk_418 & 3) {
        return 0;
    }
    if (a->mUnk_464 != 0) {
        if (a->vfunc_b0() == 0) {
            return 0;
        }
    }
    if (a->mUnk_474 != 0 || a->mUnk_468 != 0) {
        return 0;
    }
    return a->vfunc_18c() == 255;
}

void func_02012b58(UnkStruct_02007bc4 *a, s32 b) {
    a->mUnk_41e = b;
    if (b == 255) {
        a->mUnk_418 = a->mUnk_418 & ~0x10000;
        a->mUnk_418 = a->mUnk_418 & ~0x20000;
    } else {
        a->mUnk_418 = a->mUnk_418 | 0x10000;
        a->mUnk_418 = a->mUnk_418 | 0x20000;
    }
}

s32 func_02012b9c(UnkStruct_02007bc4 *a) {
    s32 b;
    u8 *c;
    if (a->mUnk_48c == 1) {
        return *((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[a->mUnk_558] * 0x9f0 + 0x56ec);
    } else if (a->mUnk_48c == 2) {
        b = a->vfunc_10();
        if (b < 0) {
            return 2;
        }
        if (data_020f18b4->mUnk_134 != 0) {
            c = data_020f18b4->mUnk_134->mUnk_20 + b * 24;
        } else {
            c = 0;
        }
        if (c != 0) {
            return *(s32 *) (c + 8);
        }
        return 2;
    }
    return 2;
}

void func_02012c44(UnkStruct_02007bc4 *a) {
    a->mUnk_4ab = 1;
}

void func_02012c50(UnkStruct_02007bc4 *a) {
    a->mUnk_4aa = 1;
    a->mUnk_4a9 = a->mUnk_4aa;
    a->mUnk_4a4 = 0;
}

static inline void func_02012c6c_inline(Unk02003260A *a) {
    if (a->mUnk_480 != 0) {
        if (a->mUnk_488 != 0) {
            a->mUnk_488->mUnk_484 = a->mUnk_484;
        }
        if (a->mUnk_484 != 0) {
            a->mUnk_484->mUnk_488 = a->mUnk_488;
        }
        if (a->mUnk_480->mUnk_00 == a) {
            a->mUnk_480->mUnk_00 = a->mUnk_484;
        }
        a->mUnk_480 = 0;
    }
}

Unk02003260A *func_02012c6c(Unk02003260A *a) {
    s32 i;
    *(const void **) a = data_020e4e20;
    a->mUnk_08 = (u32) data_020e4fc4;
    a->mUnk_2b8 = (u32) data_020e4fdc;
    a->mUnk_344 = (u32) data_020e5004;
    if (a->mUnk_480 != 0) {
        func_02012c6c_inline(a);
    }
    for (i = 0; i < 2; i++) {
        (&a->mUnk_508)[i].vfunc_4(0);
    }
    if (a->mUnk_760 != 0) {
        func_02064440(a->mUnk_760);
        a->mUnk_760 = 0;
    }
    if (a->mUnk_6e0 != 0) {
        func_02006dbc(data_020f1888, a->mUnk_6e0);
    }
    ((Unk0201233cE *) &a->mUnk_508)->~Unk0201233cE();
    a->mUnk_490 = (u32) data_020e5070;
    a->mUnk_490 = (u32) data_020e48a8;
    a->mUnk_494 = 0;
    func_0200568c(a);
    return a;
}

Unk02003260A *func_02012db0(Unk02003260A *a) {
    s32 i;
    *(const void **) a = data_020e4e20;
    a->mUnk_08 = (u32) data_020e4fc4;
    a->mUnk_2b8 = (u32) data_020e4fdc;
    a->mUnk_344 = (u32) data_020e5004;
    if (a->mUnk_480 != 0) {
        func_02012c6c_inline(a);
    }
    for (i = 0; i < 2; i++) {
        (&a->mUnk_508)[i].vfunc_4(0);
    }
    if (a->mUnk_760 != 0) {
        func_02064440(a->mUnk_760);
        a->mUnk_760 = 0;
    }
    if (a->mUnk_6e0 != 0) {
        func_02006dbc(data_020f1888, a->mUnk_6e0);
    }
    ((Unk0201233cE *) &a->mUnk_508)->~Unk0201233cE();
    a->mUnk_490 = (u32) data_020e5070;
    a->mUnk_490 = (u32) data_020e48a8;
    a->mUnk_494 = 0;
    func_0200568c(a);
    return a;
}
