#include "main/code_0206f618.h"
#include "main/code_020346f0.h"
#include "main/code_0206e29c.h"
#include "main/code_0206e838.h"
#include "main/code_0206f614.h"
#include "main/code_0206a390.h"
#include "main/code_02003260.h"
#include "main/code_02066ea4.h"
#include "main/code_02067a20.h"
#include "main/code_020b2bb8.h"
#include "main/code_020b2bd4.h"

#pragma thumb on

void func_0206f998(Unk0206f9a0 *a, u8 *b) {
    a->mUnk_06 = (s8) b[1];
}

void func_0206f940(Unk0206f9a0 *a, u8 *b) {
    Vec3 v;
    if (data_020f44bc != 0 && data_020f44bc->mUnk_6f2c != 0) {
        v = *data_020f44bc->mUnk_6f2c->vfunc_17();
    } else {
        v.z = 0;
        v.y = 0;
        v.x = 0;
    }
    a->mUnk_10.x = v.x + ((s8) b[1] << 11);
    a->mUnk_10.y = v.y + ((s8) b[2] << 11);
    a->mUnk_10.z = v.z + ((s8) b[3] << 11);
}

void func_0206f930(Unk0206f9a0 *a, u8 *b) {
    a->mUnk_28 = (s8) b[1] + ((s8) b[2] << 7);
}

// non-matching: size, frame: the 12-byte copy of the returned Vec3 is three ldr/str pairs; r7 is not saved; 4 bytes
// smaller
void func_0206f840(Unk0206f9a0 *a, Unk020519ccH *b) {
    Unk02003260A *o;
    Unk0206a318B *r;
    Vec3 v;
    Vec3 *v1;
    if (func_02007818(&a->mUnk_30) != 0) {
        o = a->mUnk_30.mUnk_00;
    } else {
        o = 0;
    }
    if ((a->mUnk_0c & 0x40) != 0 && o != 0) {
        v = *o->vfunc_130();
        v1 = &v;
    } else {
        v1 = &a->mUnk_10;
    }
    if ((a->mUnk_0c & 0x20) != 0) {
        r = func_0206a390(b, a->mUnk_28, (UnkStruct_020346f0 *) o, v1, &a->mUnk_1c, 0, 0xffff, a->mUnk_0d, a->mUnk_0e,
                          6);
    } else {
        r = func_0206a390(b, a->mUnk_28, (UnkStruct_020346f0 *) o, v1, 0, 0, 0xffff, a->mUnk_0d, a->mUnk_0e, 6);
    }
    if (r != 0) {
        r->mUnk_3e_7 = 1;
        if (a->mUnk_2c != 0 && func_0206e848(a->mUnk_28) != 0) {
            Unk02066ea4 *t = func_02066ea4(data_020f46b0->mUnk_0000, r->mUnk_10.x);
            s16 s = a->mUnk_2c;
            if (t->mUnk_35 == 5) {
                t->mUnk_48_h[1] = s;
            }
        }
    }
}

void func_0206f804(Unk0206f9a0 *a, u8 *b) {
    if ((a->mUnk_0c & 0x10) != 0) {
        if (a->mUnk_08 == 1) {
            a->mUnk_0c &= ~0x10;
            a->mUnk_08 = 0;
            return;
        }
        if (a->mUnk_08 != 0) {
            a->mUnk_08 = a->mUnk_08 - 1;
        }
        a->mUnk_04 = a->mUnk_0a;
    } else {
        a->mUnk_0c |= 0x10;
        a->mUnk_08 = (s8) b[1];
        a->mUnk_04 = a->mUnk_0a;
    }
}

void func_0206f7d8(Unk0206f9a0 *a) {
    if ((a->mUnk_0c & 2) != 0) {
        a->mUnk_04 = 0;
        a->mUnk_0c |= 8;
    } else {
        a->mUnk_0c |= 4;
    }
    func_0206f614(&a->mUnk_00, 0);
}

void func_0206f7b4(Unk0206f9a0 *a, u8 *b) {
    a->mUnk_0c |= 0x20;
    a->mUnk_1c.x = (s8) b[1] << 9;
    a->mUnk_1c.y = (s8) b[2] << 9;
    a->mUnk_1c.z = (s8) b[3] << 9;
}

void func_0206f784(Unk0206f9a0 *a, u8 *b, Unk020519ccH *c) {
    s32 d = (s8) b[1] << 1;
    if ((s8) b[2] != 0) {
        d += func_020b2bb8(c->mUnk_0020, (s8) b[2]) << 1;
    }
    if (func_020b2bd4(c->mUnk_0020, 2) != 0) {
        d = -d;
    }
    a->mUnk_2c = d;
}

void func_0206f754(Unk0206f9a0 *a, u8 *b) {
    if (data_020f44bc != 0 && data_020f44bc->mUnk_6f2c != 0) {
        func_02065784(&data_020f44bc->mUnk_6f2c->mUnk_1948, (s8) b[1]);
    }
}

// non-matching: size: lsls r1, r1, #16 and lsrs r1, r1, #16 before the final bx r3; 4 bytes larger
void func_0206f738(Unk0206f9a0 *a, u8 *b) {
    func_0206fa4c(data_020f4720, (s8) b[1] + ((s8) b[2] << 7));
}

void func_0206f618(Unk0206f9a0 *a, Unk020519ccH *b) {
    u8 *p;
    u8 *q;
    if (a->mUnk_00 == 0) {
        return;
    }
    if ((a->mUnk_0c & 5) != 0) {
        return;
    }
    q = &a->mUnk_0c;
    for (;;) {
        if (a->mUnk_06 != 0) {
            a->mUnk_06 = a->mUnk_06 - 1;
            return;
        }
        p = a->mUnk_00 + a->mUnk_04 * 4;
        switch (p[0]) {
            case 1:
                func_0206f998(a, p);
                break;
            case 2:
                func_0206f940(a, p);
                break;
            case 3:
                func_0206f930(a, p);
                break;
            case 4:
                func_0206f840(a, b);
                break;
            case 5:
                a->mUnk_0a = a->mUnk_04;
                break;
            case 6:
                func_0206f804(a, p);
                break;
            case 7:
                a->mUnk_04 = (s8) p[1];
                a->mUnk_0c |= 8;
                break;
            case 8:
                func_0206f7d8(a);
                return;
            case 9:
                func_0206f7b4(a, p);
                break;
            case 10:
                a->mUnk_0c &= ~0x20;
                break;
            case 11:
                a->mUnk_0c |= 0x40;
                break;
            case 12:
                *q &= ~0x40;
                break;
            case 13:
                func_0206f784(a, p, b);
                break;
            case 14:
                func_0206f754(a, p);
                break;
            case 15:
                func_0206f738(a, p);
                break;
        }
        if ((a->mUnk_0c & 4) != 0) {
            return;
        }
        if ((a->mUnk_0c & 8) != 0) {
            a->mUnk_0c &= ~8;
        } else {
            a->mUnk_04 = a->mUnk_04 + 1;
        }
    }
}
