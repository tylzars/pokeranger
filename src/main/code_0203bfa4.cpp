#include "main/code_02066ea4.h"
#include "main/code_02067a20.h"
#include "main/code_0203bfa4.h"
#include "main/code_0203b534.h"
#include "main/code_0203bf48.h"
#include "main/code_0203b000.h"
#include "main/code_0203d61c.h"
#include "main/code_0202d20c.h"
#include "main/code_0202cb30.h"
#include "main/code_02001af4.h"
#include "main/code_02004768.h"
#include "main/code_02005000.h"
#include "main/code_020053c8.h"
#include "main/code_0205f738.h"
#include "main/code_0206bc64.h"
#include "main/code_02067000.h"
#include "main/code_02074ad4.h"
#include "main/code_02040018.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203fcf4.h"
#include "main/code_02040efc.h"
#include "main/code_02041028.h"
#include "main/code_02041324.h"
#include "main/code_02041624.h"
#include "main/code_02041714.h"
#include "main/code_020415d8.h"
#include "main/code_02042000.h"
#include "main/code_02042d84.h"
#include "main/code_02043000.h"
#include "main/code_02044000.h"
#include "main/code_02044844.h"
#include "main/code_02044934.h"
#include "main/code_02044ab4.h"
#include "main/code_020378d0.h"
#include "main/code_020b132c.h"
#include "code_020c1504.h"
#include "main/code_02042acc.h"
#include "main/code_0203fe8c.h"
#include "main/code_020441fc.h"
#include "main/code_0203041c.h"
#include "main/code_02002e6c.h"
#include "main/code_020147d4.h"
#include "main/code_02001afc.h"

#pragma thumb on

int func_0203bfa4(UnkStruct_020346f0 *a) {
    if (a->mUnk_6f3 != 0) {
        a->mUnk_6f3 = 0;
        switch (a->vfunc_4()) {
            case 6:
                func_0206bc64(&a->mUnk_2f8->mUnk_19b0, (s32) a);
                func_0202cd68(a, 8);
                a->mUnk_6f0 = func_02044ab4(60) + 0xe10;
                return 0;
            case 7:
                if (a->mUnk_4a0 == 2) {
                    func_0203fd6c(a, 0x5f);
                    return 1;
                }
                return 0;
            case 8:
                func_0202cd68(a, 6);
                func_0203fd6c(a, 0x5f);
                return 1;
            case 0xdb: {
                if (a->mUnk_623 != 0) {
                    if (a->mUnk_6f0 == 0) {
                        a->mUnk_6f0 = 1;
                    }
                    return 0;
                }
                a->mUnk_623 = 1;
                func_0203fd6c(a, 0x58);
                return 1;
            }
            case 0xe5:
            case 0xe6:
            case 0xe8:
            case 0xea:
                if (a->mUnk_4a0 == 2) {
                    if (func_020043d8(a) == 0) {
                        a->mUnk_6f0 = 30;
                        break;
                    }
                    a->mUnk_710 = 0;
                    func_0203fd6c(a, 0x5e);
                    return 1;
                }
                break;
            case 0xcf:
                func_0202cd68(a, 0xce);
                if (a->mUnk_2f8->mUnk_374.mUnk_45 != 0) {
                    func_0203fd6c(a, 0x30);
                    return 1;
                }
                return 0;
            case 0x88:
                if (func_02040288(a) != 0) {
                    u16 *q;
                    a->mUnk_6f0 = func_02044ab4(180) + 0xe10;
                    q = &a->mUnk_706;
                    *q = 0;
                    a->mUnk_704 = *q;
                    func_0202cd68(a, 0x89);
                    func_0203fd6c(a, 0x60);
                    return 1;
                }
                if (a->mUnk_6f0 == 0) {
                    a->mUnk_6f0 = 1;
                }
                return 0;
            case 0x89: {
                u16 *q;
                a->mUnk_6f0 = func_02044ab4(300) + 0x2d0;
                q = &a->mUnk_706;
                *q = 0;
                a->mUnk_704 = *q;
                func_0202cd68(a, 0x88);
                return 0;
            }
            case 0x8c:
            case 0x8d:
                func_02042acc(a);
                func_0203fd6c(a, 0x62);
                return 1;
        }
    }
    if (func_020043d8(a) != 0 && a->mUnk_4a4 == 30) {
        func_0203fd6c(a, 0x2e);
        return 1;
    }
    if (a->mUnk_4a0 == 2) {
        switch (a->vfunc_4()) {
            case 0xce: {
                Unk0205f738 *q = &a->mUnk_2f8->mUnk_374;
                if (q->mUnk_45 != 0) {
                    func_0205f738(q, 0, 60);
                }
                return 0;
            }
            case 0xcf:
                if (a->mUnk_2f8->mUnk_374.mUnk_45 == 0) {
                    func_0202cd68(a, 0xce);
                }
                return 0;
        }
    }
    return 0;
}

void func_0203c23c(UnkStruct_020346f0 *a) {
    if (a->mUnk_65d != 0 && (a->mUnk_8c & 1) == 0) {
        func_02042184(a);
    }
    func_0203fe8c(a);
    if (a->mUnk_4a0 == 2 && func_020401ec(a) != 0) {
        func_02042e3c(a, 0);
        func_020441fc(a);
        func_0203fd6c(a, 0x5b);
        return;
    }
    if (func_0203bfa4(a) != 0) {
        return;
    }
    if (data_020f18ac->mUnk_7468 != 0 || a->mUnk_464 != 0 || a->mUnk_474 != 0 || a->mUnk_468 != 0) {
        if (a->mUnk_618 != 1) {
            func_0203fd6c(a, 1);
        }
        return;
    }
    if (a->mUnk_632 != 0 && a->mUnk_630 == 0) {
        func_02043a2c(a);
        return;
    }
    u32 b = a->mUnk_4a8;
    if ((b & 2) != 0) {
        func_0204307c(a);
        return;
    }
    if ((b & 0x10) != 0) {
        func_0203fd6c(a, 0x20);
        return;
    }
    if (a->mUnk_4a0 == 3) {
        func_0203fd6c(a, 0x63);
    } else if (a->mUnk_4a0 == 1) {
        s32 c = a->mUnk_694.x;
        s32 d = a->mUnk_694.z;
        Vec3 *p = a->vfunc_76();
        Vec3 *q = a->vfunc_76();
        if (func_020446f0(p->x - c, q->z - d) < 0x2000) {
            func_0203fd6c(a, (u16) func_0203fcf4(a));
        } else {
            func_0203fd6c(a, 3);
        }
    } else if (a->mUnk_4a0 == 2) {
        func_0203bf48(a);
    } else if (a->mUnk_4a0 == 0) {
        func_0203bb00(a);
    }
}

void func_0203c3c8(UnkStruct_020346f0 *a) {
    if (a->mUnk_626 != 0 && a->mUnk_65d != 0 && a->mUnk_4a0 == 2) {
        func_02042e3c(a, 0);
    } else {
        func_02042e3c(a, 1);
    }
    switch (a->vfunc_7()) {
        case 6:
            if (a->mUnk_4a0 == 2) {
                a->mUnk_6f0 = 1;
            }
            if (a->vfunc_4() == 7) {
                a->mUnk_6f3 = 1;
            }
            break;
        case 0xcb:
            if (a->mUnk_4a0 == 2) {
                a->mUnk_623 = 0;
                a->mUnk_6f0 = func_02044ab4(300) + 0x708;
            }
            break;
        case 0x81:
            if (a->mUnk_4a0 == 2) {
                a->mUnk_6f0 = func_02044ab4(300) + 0x2d0;
                if (a->vfunc_4() == 0x88) {
                    u16 *p = &a->mUnk_706;
                    *p = 0;
                    a->mUnk_704 = *p;
                    func_0202cd68(a, 0x89);
                    func_0203fd6c(a, 0x60);
                }
            }
            break;
        case 0x82:
            if (a->mUnk_4a0 == 2) {
                switch (a->vfunc_4()) {
                    case 0x8b:
                        func_0203fd6c(a, 0x61);
                        break;
                    case 0x8c:
                        func_0203fd6c(a, 0x62);
                        break;
                }
            }
            break;
        case 0xd5:
            if (a->mUnk_4a0 == 2) {
                if (a->vfunc_4() == 0xe5) {
                    a->mUnk_710 = 0;
                    func_0203fd6c(a, 0x5e);
                } else {
                    a->mUnk_6f0 = 0x528;
                }
            }
            break;
        default:
            if ((s32) a->mUnk_682 < 0) {
                a->mUnk_682 = 0;
            }
            break;
    }
    if (a->mUnk_4a4 == 26) {
        func_02041724(a, 5);
    } else if (a->mUnk_623 != 0 && a->vfunc_76()->y > 0) {
        func_02041724(a, 12);
    } else {
        func_02041724(a, 0);
    }
    if (a->mUnk_4a0 == 0 || a->mUnk_4a0 == 2) {
        if (func_02042de0(a) == 8) {
            a->mUnk_680 = 1;
            a->mUnk_41f = 2;
            func_0203d61c(a);
        }
    }
    if (a->mUnk_4a0 == 2 && a->mUnk_4a4 == 34) {
        a->mUnk_6a0 = a->mUnk_4b8->mUnk_28->mUnk_07;
        a->mUnk_2be = 2;
    }
    func_02044504(a, a->mUnk_4a8);
    if (a->mUnk_618 == 0) {
        if (a->mUnk_4a0 == 2) {
            switch (a->mUnk_4b8->mUnk_30->mUnk_26) {
                case 1:
                    func_0203fd6c(a, 3);
                    return;
                case 2:
                    func_0203fd6c(a, (u16) func_0203fcf4(a));
                    return;
                case 3:
                    if (func_0203bfa4(a) == 0) {
                        func_0203bf48(a);
                    }
                    return;
                default:
                    func_0203fd6c(a, 2);
                    return;
            }
        } else {
            func_0203fd6c(a, 2);
        }
    }
}

void func_0203c668(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 h = 0;
    s32 g;
    s32 f;
    s32 c;
    s32 d = 0;
    s32 e;
    s32 i;
    if (data_020f18ac->mUnk_7468 == 0 && a->mUnk_464 == 0 && a->mUnk_474 == 0 && a->mUnk_468 == 0) {
        func_0203fd6c(a, 2);
        return;
    }
    if (a->mUnk_464 != 0 || a->mUnk_474 != 0 || a->mUnk_468 != 0) {
        func_02004768((UnkStruct_02007bc4 *) a);
        g = func_02005208((UnkStruct_02007bc4 *) a);
        e = func_020051fc((UnkStruct_02007bc4 *) a);
        if (g >= 227) {
            h |= 1;
        } else if (g <= -227) {
            h |= 2;
        }
        if (e <= -227) {
            h |= 8;
        } else if (e >= 227) {
            h |= 4;
        }
        c = FX_Sqrt(MUL_FIXED12_ROUNDED(g, g) + MUL_FIXED12_ROUNDED(e, e));
        if (c < 0x2aa) {
            c = 0;
        }
    } else {
        h = (func_02001af8(&data_020f1878->mUnk_1c) >> 4) & 15;
        d = func_02001af4(&data_020f1878->mUnk_1c);
        c = 0x955;
    }
    d &= 2;
    if (d != 0) {
        if (a->mUnk_4c8 != 0) {
            func_0203fd6c(a, 8);
        }
    } else {
        f = a->mUnk_3f4;
        i = data_020dd8ac[h];
        if (i >= 0) {
            s32 j;
            s32 k;
            if (c <= 0) {
                if (a->mUnk_623 != 0 && a->vfunc_76()->y > 0) {
                    if (func_02041714(a) != 12) {
                        func_020053c8((UnkStruct_020053c8 *) a, 12);
                    }
                } else {
                    if (func_02041714(a) != 0) {
                        func_020053c8((UnkStruct_020053c8 *) a, 0);
                    }
                }
            } else if (c < 0x1000) {
                if (a->mUnk_623 != 0) {
                    if (func_02041714(a) != 13) {
                        func_020053c8((UnkStruct_020053c8 *) a, 13);
                    }
                } else {
                    if (func_02041714(a) != 1) {
                        func_020053c8((UnkStruct_020053c8 *) a, 1);
                    }
                }
            } else {
                if (func_02041714(a) != 2) {
                    if (func_020053c8((UnkStruct_020053c8 *) a, 2) == 0) {
                        if (a->mUnk_623 != 0) {
                            if (func_02041714(a) != 13) {
                                func_020053c8((UnkStruct_020053c8 *) a, 13);
                            }
                        } else {
                            if (func_02041714(a) != 1) {
                                func_020053c8((UnkStruct_020053c8 *) a, 1);
                            }
                        }
                    }
                }
            }
            j = func_02041378(a);
            k = j * 7 / 10;
            switch (i) {
                case 0:
                    b->z = j;
                    func_02041624(a, (f == 0 || f == 1) ? 0 : 3);
                    break;
                case 1:
                    b->x = -k;
                    b->z = k;
                    func_02041624(a, 0);
                    break;
                case 2:
                    b->x = -j;
                    func_02041624(a, (f == 0 || f == 3) ? 0 : 1);
                    break;
                case 3:
                    b->x = -k;
                    b->z = -k;
                    func_02041624(a, 1);
                    break;
                case 4:
                    b->z = -j;
                    func_02041624(a, (f == 0 || f == 1) ? 1 : 2);
                    break;
                case 5:
                    b->x = k;
                    b->z = -k;
                    func_02041624(a, 2);
                    break;
                case 6:
                    b->x = j;
                    func_02041624(a, (f == 0 || f == 3) ? 3 : 2);
                    break;
                case 7:
                    b->x = k;
                    b->z = k;
                    func_02041624(a, 3);
                    break;
            }
            b->x = MUL_FIXED12_ROUNDED(b->x, c);
            b->z = MUL_FIXED12_ROUNDED(b->z, c);
        } else {
            switch (func_02041714(a)) {
                case 0:
                case 12:
                    break;
                case 13:
                case 14:
                case 15:
                    if (a->mUnk_4ec != 0) {
                        func_020053c8((UnkStruct_020053c8 *) a, 12);
                    }
                    break;
                default:
                    if (a->mUnk_4bc != 0) {
                        func_020053c8((UnkStruct_020053c8 *) a, 0);
                    }
                    break;
            }
        }
    }
    a->mUnk_6bc = func_02044844(func_020415d8(a));
}

// non-matching: size: each subs r1, r1, #1 after the two ble branches near +0x60 is preceded by a second ldrh r1, [r0,
// #0] that is missing here; 4 bytes smaller
void func_0203ca1c(UnkStruct_020346f0 *a) {
    a->mUnk_656 = 0;
    a->mUnk_657 = 0;
    a->mUnk_658 = 0;
    a->mUnk_659 = 0;
    switch (a->mUnk_618) {
        case 8:
        case 9:
        case 12:
        case 13:
            if ((s32) a->mUnk_682 < 60) {
                a->mUnk_682 = 60;
            }
            if ((s32) a->mUnk_684 < 60) {
                a->mUnk_684 = 60;
            }
            break;
        default:
            if ((s32) a->mUnk_682 > 0) {
                a->mUnk_682--;
            }
            if ((s32) a->mUnk_684 > 0) {
                a->mUnk_684--;
            }
            break;
    }
    if (a->mUnk_626 != 0 && a->mUnk_65d != 0) {
        a->mUnk_4a8 |= 0x400;
        func_02040efc(a, 0);
    } else {
        a->mUnk_4a8 &= ~0x400;
        func_02040efc(a, 1);
    }
    if ((a->mUnk_418 & 0x10) != 0) {
        if (a->mUnk_632 != 0 && a->mUnk_618 != 31) {
            if (func_02007818(&a->mUnk_608) == 0 ||
                ((func_02007818(&a->mUnk_608) != 0 ? a->mUnk_608 : 0)->mUnk_418 & 0x10) == 0) {
                func_02043a2c(a);
            }
        }
        if (a->vfunc_36() == 0) {
            a->mUnk_724 = a->mUnk_724 + 1;
        }
    } else {
        a->mUnk_8c |= 1;
        a->mUnk_520.mUnk_33 = 1;
    }
    Unk02066ea4 *e = a->mUnk_610.mUnk_00;
    if (e == 0 || a->mUnk_610.mUnk_04 != e->mUnk_30 || e->mUnk_34 == 0) {
        e = 0;
    }
    if (e != 0) {
        Vec3 v = func_02041028(a, func_020415d8(a));
        func_02067c20(&a->mUnk_610, &v);
    }
    a->func_02030d64();
    u8 *p = &a->mUnk_65f;
    if (*p != 0) {
        u16 f = a->mUnk_618;
        if (f != 87 && f != 88) {
            *p = 0;
        }
    }
    if (a->vfunc_4() == 139 && a->mUnk_4a0 == 2) {
        func_0203b3d4(a);
    }
}

int func_0203cc28(UnkStruct_020346f0 *a) {
    s32 b = 0;
    u32 c = a->mUnk_4a0;
    if (c == 0 || c == 2) {
        switch (a->vfunc_7()) {
            case 0xd3:
                if (a->mUnk_6f6 == 1 || a->mUnk_6f6 == 32) {
                    b = 1;
                }
                break;
            case 6:
                if (a->mUnk_6f6 == 1 || a->mUnk_6f6 == 25) {
                    b = 1;
                }
                break;
            case 0x86:
                if (a->mUnk_6f6 == 1 || a->mUnk_6f6 == 38) {
                    b = 1;
                }
                break;
            default:
                return 0;
        }
    }
    if (func_02041714(a) == 1) {
        a->mUnk_6f6 = a->mUnk_6f6 + 1;
        if (b != 0) {
            if (a->mUnk_4a0 == 0) {
                Vec3 *p = func_02044934();
                s32 d = p->x - a->vfunc_76()->x;
                p = func_02044934();
                s32 e = p->z - a->vfunc_76()->z;
                s32 f = FX_Sqrt(MUL_FIXED12_ROUNDED(d, d) + MUL_FIXED12_ROUNDED(e, e));
                if (f < 0x50000) {
                    s32 g = (0x50000 - f) * 127 / 0x48000;
                    if (g > 127) {
                        g = 127;
                    }
                    if (g > 24) {
                        ((Unk0202d20cE *) &a->mUnk_4fc)->mUnk_00[0].func_v2(17);
                        ((Unk0202d20cE *) &a->mUnk_4fc)->mUnk_00[0].func_v8(g);
                    }
                }
            } else {
                ((Unk0202d20cE *) &a->mUnk_4fc)->mUnk_00[0].func_v2(147);
            }
            func_020448fc(1);
        }
        if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
            a->mUnk_6f6 = 0;
        }
    } else {
        a->mUnk_6f6 = 0;
    }
    return 1;
}

void func_0203cd98(UnkStruct_020346f0 *a) {
    a->mUnk_62b = 0;
    if (a->mUnk_63c != 0) {
        a->mUnk_63c = 0;
        a->mUnk_62b = 1;
        return;
    }
    if (a->mUnk_63d != 0) {
        s32 b = a->mUnk_63d;
        s32 c = a->mUnk_63e;
        if (b >= c) {
            a->mUnk_62b = 1;
        } else if (b >= c - 1) {
            if ((a->mUnk_620 & 1) == 0) {
                a->mUnk_62b = 1;
            }
        } else if (b >= c - 2) {
            if ((a->mUnk_620 & 3) == 0) {
                a->mUnk_62b = 1;
            }
        } else if (b >= c - 3) {
            if ((a->mUnk_620 & 7) == 0) {
                a->mUnk_62b = 1;
            }
        }
        if (a->mUnk_636 != 0) {
            Vec3 v;
            func_020b1468(&v, 0x10000, 0x10000, 0x1000);
            a->mUnk_78.x = v.x;
            a->mUnk_78.y = v.y;
            a->mUnk_78.z = v.z;
        }
    } else {
        Vec3 w;
        func_020b1468(&w, 0x10000, 0x10000, 0x1000);
        a->mUnk_78.x = w.x;
        a->mUnk_78.y = w.y;
        a->mUnk_78.z = w.z;
    }
}
