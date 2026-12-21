#include "main/code_020951d8.h"
#include "main/code_0206efd8.h"
#include "main/code_0206e888.h"
#include "main/code_0206e858.h"
#include "main/code_0206eb08.h"
#include "main/code_0206a390.h"
#include "main/code_02095940.h"
#include "main/code_01ff8000.h"
#include "main/code_0209442c.h"
#include "main/code_02091280.h"
#include "main/code_020935ec.h"
#include "main/code_020b2bd4.h"
#include "main/code_02048acc.h"
#include "main/code_02003260.h"
#include "main/code_020075cc.h"
#include "main/code_02040018.h"
#include "main/code_020519cc.h"
#include "main/code_02007bc4.h"

#pragma thumb on

void func_020951d8(Unk02092d04B *a, s32 b) {
    if (a->mUnk_18 != b) {
        a->mUnk_18 = b;
        if (a->mUnk_18 != 0) {
            for (s32 i = 0; i < 3; i++) {
                Unk02092d04C *p = &a->mUnk_24[i];
                if (func_0206efd8((Unk020655e0C *) p)) {
                    func_0206e8f0(p, 1);
                }
            }
        } else {
            for (s32 i = 0; i < 3; i++) {
                Unk02092d04C *p = &a->mUnk_24[i];
                if (func_0206efd8((Unk020655e0C *) p)) {
                    func_0206e8f0(p, 0);
                }
            }
        }
    }
}

void func_02095240(Unk02092d04B *a, s32 b, s32 c, Unk02092d04 *d) {
    func_02095940(a->mUnk_00, b);
    a->mUnk_00[b].mUnk_00 = (Unk02095940B *) c;
    func_020953ec(a, &a->mUnk_00[b], d);
}

void func_02095264(Unk02092d04B *a, Unk02092d04 *b, int c) {
    func_020953ec(a, &a->mUnk_00[0], b);
    if (c == 0) {
        func_020953ec(a, &a->mUnk_00[1], b);
    }
    func_01ff90a0(&a->mUnk_54);
    func_01ff90a0(&a->mUnk_68);
    s32 r4 = a->mUnk_80;
    if (r4 > -1) {
        if (r4 == a->mUnk_82) {
            a->mUnk_7c = a->mUnk_7e;
            a->mUnk_80 = -1;
        } else {
            a->mUnk_80 = r4 + 1;
            r4 = a->mUnk_7d;
            a->mUnk_7c = r4 + ((a->mUnk_80 * 10000 / a->mUnk_82) * (a->mUnk_7e - r4)) / 10000;
        }
        if (a->mUnk_7c > 30) {
            a->mUnk_7c = 30;
        }
    }
    r4 = a->mUnk_92;
    if (r4 > -1) {
        if (r4 == a->mUnk_94) {
            a->mUnk_8c = a->mUnk_90;
            a->mUnk_92 = -1;
        } else {
            a->mUnk_92 = r4 + 1;
            r4 = a->mUnk_8e;
            a->mUnk_8c = r4 + ((a->mUnk_92 * 10000 / a->mUnk_94) * (a->mUnk_90 - r4)) / 10000;
        }
        if (a->mUnk_8c < 0) {
            a->mUnk_8c = 0;
        }
    }
    s32 r6 = a->mUnk_88;
    r4 = 0;
    if (r6 > -1) {
        if (r6 == a->mUnk_8a) {
            a->mUnk_84 = r4;
            a->mUnk_88 = -1;
        } else {
            a->mUnk_88 = r6 + 1;
            a->mUnk_84 = 0x1000 - (a->mUnk_8a << 12) / a->mUnk_88;
        }
        if (a->mUnk_84 < 0) {
            a->mUnk_84 = 0;
        } else if (a->mUnk_84 > 0x1000) {
            a->mUnk_84 = 0x1000;
        }
    }
    for (r4 = 0; r4 < 3; r4++) {
        func_02095738(a, &a->mUnk_24[r4]);
    }
}

void func_020953ec(Unk02092d04B *a, Unk02095940 *b, Unk02092d04 *c) {
    if (b->mUnk_00 == 0) {
        return;
    }
    s32 n = b->mUnk_0a;
    if (n <= 0) {
        return;
    }
    if (n == -1) {
        return;
    }
    b->mUnk_0a = n - 1;
    while (b->mUnk_0a == 0) {
        switch (b->mUnk_00->mUnk_00) {
            case 0:
                break;
            case 1:
                b->mUnk_0a = b->mUnk_00->mUnk_04;
                break;
            case 2:
                b->mUnk_0a = -1;
                b->mUnk_00--;
                break;
            case 24:
                a->mUnk_1c = (s32) (b->mUnk_00 + 1);
                b->mUnk_0a = -1;
                b->mUnk_00--;
                break;
            case 3:
                b->mUnk_04 = 0;
                b->mUnk_06 = b->mUnk_00->mUnk_04;
                break;
            case 4:
                if (b->mUnk_06 != -1) {
                    b->mUnk_04 = b->mUnk_04 + 1;
                    if (b->mUnk_04 >= b->mUnk_06) {
                        break;
                    }
                }
                while (b->mUnk_00->mUnk_00 != 3) {
                    b->mUnk_00--;
                }
                break;
            case 5:
                a->mUnk_48 = b->mUnk_00->mUnk_04;
                a->mUnk_4a = b->mUnk_00->mUnk_06;
                break;
            case 6:
                a->mUnk_48 = b->mUnk_00->mUnk_04 + func_020b2bd4((Unk020b2bfc *) &data_020f44bc->mUnk_04,
                                                                 b->mUnk_00->mUnk_06 - b->mUnk_00->mUnk_04 + 1);
                break;
            case 7:
                a->mUnk_4a = b->mUnk_00->mUnk_04 + func_020b2bd4((Unk020b2bfc *) &data_020f44bc->mUnk_04,
                                                                 b->mUnk_00->mUnk_06 - b->mUnk_00->mUnk_04 + 1);
                break;
            case 8:
                a->mUnk_48 = a->mUnk_48 + b->mUnk_00->mUnk_04;
                a->mUnk_4a = a->mUnk_4a + b->mUnk_00->mUnk_06;
                break;
            case 25: {
                Vec3 v = *func_02094474(c);
                v.z += b->mUnk_00->mUnk_04 << 9;
                func_0209442c(c, &v);
                break;
            }
            case 9:
                c->mUnk_80 = c->mUnk_80 - (b->mUnk_00->mUnk_04 << 16) / 360;
                break;
            case 10:
                a->mUnk_8e = a->mUnk_8c;
                a->mUnk_90 = b->mUnk_00->mUnk_06;
                a->mUnk_92 = 0;
                a->mUnk_94 = b->mUnk_00->mUnk_04;
                break;
            case 11:
                func_020075cc(&a->mUnk_68, 0x7fff, 31, b->mUnk_00->mUnk_04);
                break;
            case 12:
                func_020075cc(&a->mUnk_54, 0, 31, b->mUnk_00->mUnk_04);
                break;
            case 13:
                func_020075cc(&a->mUnk_54, 0x7fff, 31, b->mUnk_00->mUnk_04);
                func_020075cc(&a->mUnk_68, 0, 31, b->mUnk_00->mUnk_04);
                break;
            case 14:
                a->mUnk_7d = a->mUnk_7c;
                a->mUnk_7e = b->mUnk_00->mUnk_06;
                a->mUnk_80 = 0;
                a->mUnk_82 = b->mUnk_00->mUnk_04;
                break;
            case 23:
                a->mUnk_4e = b->mUnk_00->mUnk_04;
                a->mUnk_50 = b->mUnk_00->mUnk_06;
                break;
            case 15:
                a->mUnk_4e = b->mUnk_00->mUnk_04 + func_020b2bd4((Unk020b2bfc *) &data_020f44bc->mUnk_04,
                                                                 b->mUnk_00->mUnk_06 - b->mUnk_00->mUnk_04 + 1);
                break;
            case 16:
                a->mUnk_50 = b->mUnk_00->mUnk_04 + func_020b2bd4((Unk020b2bfc *) &data_020f44bc->mUnk_04,
                                                                 b->mUnk_00->mUnk_06 - b->mUnk_00->mUnk_04 + 1);
                break;
            case 17:
                func_02095758(a, c, b->mUnk_00->mUnk_04);
                break;
            case 18:
                a->mUnk_88 = 0;
                a->mUnk_8a = b->mUnk_00->mUnk_04;
                break;
            case 19:
                func_020956f8(a, b->mUnk_00->mUnk_04);
                break;
            case 20:
                func_02091574(c, b->mUnk_00->mUnk_04);
                break;
            case 21:
                func_02003d4c((Unk02003260A *) c, 1);
                break;
            case 22:
                func_02003d4c((Unk02003260A *) c, 0);
                break;
            case 26:
                if (b->mUnk_00->mUnk_04 == 0) {
                    func_02093698(c, b->mUnk_00->mUnk_06);
                } else {
                    func_020936cc(c, b->mUnk_00->mUnk_04);
                }
                break;
            case 27:
                break;
        }
        b->mUnk_00++;
    }
}

void func_020956f8(Unk02092d04B *a, s32 b) {
    s32 z = 0;
    for (s32 i = 0; i < 3; i++) {
        if (b == a->mUnk_24[i].mUnk_08) {
            if (func_0206efd8((Unk020655e0C *) &a->mUnk_24[i])) {
                func_0206e858((Unk0206b4acB *) &a->mUnk_24[i]);
            }
            a->mUnk_24[i].mUnk_08 = z;
        }
    }
}

void func_02095738(Unk02092d04B *a, Unk02092d04C *b) {
    if (func_0206efd8((Unk020655e0C *) b)) {
        func_0206eb08((Unk020655e0C *) b, a->mUnk_84);
    }
}

void func_02095758(Unk02092d04B *a, Unk02092d04 *b, u32 c) {
    Vec3 v = *b->vfunc_08();
    Vec3 u = func_02091d78(b);
    Unk0206a318C e;
    v.z -= 0x200;
    v.y -= 0x200;
    v.x += a->mUnk_4e << 9;
    v.y += a->mUnk_50 << 9;
    u.x += a->mUnk_4e << 9;
    u.y += a->mUnk_50 << 9;
    if (b->UnkStruct_020e421c::mUnk_00 != 0) {
        func_0206f048(&e, func_0206a390(&b->UnkStruct_020e421c::mUnk_00->mUnk_19b0, c, (UnkStruct_020346f0 *) b, &v, 0,
                                        &u, 0xffff, 16, 0, 6));
        if (func_0206efd8((Unk020655e0C *) &e)) {
            a->mUnk_20 = a->mUnk_20 + 1;
            if (a->mUnk_20 == 3) {
                a->mUnk_20 = 0;
            }
            if (func_0206efd8((Unk020655e0C *) &a->mUnk_24[a->mUnk_20])) {
                func_0206e858((Unk0206b4acB *) &a->mUnk_24[a->mUnk_20]);
            }
            Unk02092d04C *q = &a->mUnk_24[a->mUnk_20];
            q->mUnk_00 = e.mUnk_00;
            q->mUnk_04 = e.mUnk_04;
            a->mUnk_24[a->mUnk_20].mUnk_08 = c;
        }
    }
}

void func_0209587c(Unk02092d04B *a) {
    a->mUnk_18 = 0;
    a->mUnk_4c = 0;
    a->mUnk_4a = a->mUnk_4c;
    a->mUnk_48 = a->mUnk_4a;
    func_020075cc(&a->mUnk_54, 0x7fff, 31, 0);
    func_020075cc(&a->mUnk_68, 0, 31, 0);
    a->mUnk_7c = 30;
    a->mUnk_84 = 0x1000;
    a->mUnk_8c = 0;
    for (s32 i = 0; i < 3; i++) {
        Unk02092d04C *p = &a->mUnk_24[i];
        if (func_0206efd8((Unk020655e0C *) p)) {
            func_0206e858((Unk0206b4acB *) p);
        }
        a->mUnk_24[i].mUnk_08 = 0;
    }
    a->mUnk_1c = 0;
    a->mUnk_80 = -1;
    a->mUnk_88 = -1;
    a->mUnk_92 = -1;
    a->mUnk_50 = 0;
    a->mUnk_4e = a->mUnk_50;
    a->mUnk_20 = -1;
    for (s32 i = 0; i < 2; i++) {
        func_02095940(a->mUnk_00, i);
    }
}
