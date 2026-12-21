#include "main/code_0200a0d8.h"
#include "main/code_0201233c.h"
#include "main/code_0200f410.h"
#include "main/code_0201082c.h"
#include "code_020c1734.h"
#include "fixed_vector_math_4.h"
#include "code_020c1b28.h"
#include "main/code_0200db4c.h"
#include "main/code_02002e6c.h"
#include "main/code_020147d4.h"
#include "main/code_0204efa8.h"
#include "main/unk_020dc000.h"
#include "main/code_02001afc.h"
#include "main/code_02004768.h"
#include "main/code_0200cc8c.h"
#include "main/code_0200d000.h"
#include "main/code_020111fc.h"
#include "main/code_02015cb4.h"
#include "main/code_02017b34.h"
#include "main/code_0205611c.h"
#include "main/code_02013eb4.h"

#pragma thumb off

static inline void func_0200a0d8_inline(UnkStruct_02007bc4 *a, Vec3 *b, s32 c, s32 d, s32 e, s32 f) {
    Vec3 o;
    Vec3 h;
    Vec3 g;
    Vec3 i;
    Vec3 k;
    Vec3 j;
    Vec3 l;
    Vec3 m;
    s32 p = (s32) (((s64) c * e + 0x800) >> 12);
    s32 q = (d * f) >> 12;
    if (q <= 0) {
        if (d <= 0 || f <= 0) {
            q = 0;
        } else {
            q = 1;
        }
    }
    func_0200cd34(&g, &a->mUnk_650);
    s32 r = func_0200cd28(&g, b);
    func_0200cd0c(&h, b);
    func_0200ccdc(&i, &h, r);
    func_0200cd0c(&j, &g);
    func_0200ccac(&k, &j, &i);
    if (r < 0) {
        if (r < -q) {
            r = r + q;
        } else {
            r = 0;
        }
    }
    r = r + p;
    func_0200cd0c(&l, b);
    func_0200ccdc(&m, &l, r);
    func_020b144c(&i, &m);
    s32 s = func_0200cca0(&k);
    if (s > q) {
        func_020b12fc(&k, s - q);
    } else if (s >= -q) {
        k.x = 0;
        k.y = 0;
        k.z = 0;
    } else {
        func_020b12fc(&k, s + q);
    }
    func_020b1434(&i, &k);
    s32 t = func_0200cca0(&i);
    if (t <= 0) {
        g.x = 0;
        g.y = 0;
        g.z = 0;
    } else {
        func_020b144c(&g, func_020b12fc(&i, t));
    }
    Vec3 n = g;
    o.x = n.x;
    o.y = n.y;
    o.z = n.z;
    func_020b144c(&a->mUnk_650, &o);
}

// non-matching: size, frame: sub sp #604 vs #628; 0x3c bytes smaller; the Vec3 locals of the three inline expansions at
// sp+280 .. sp+376 vs sp+364 .. sp+436 with the copy and the result Vec3 at sp+136 / sp+124; mov r1 vs mov r0 at +0x5f8
// and the registers of the mul/smull operands at +0x608 to +0x630; 698 words differ (first +0x4)
void UnkStruct_02007bc4::func_0200a0d8() {
    s32 c;
    s32 d;
    s32 e;
    s32 z;
    Vec3 q;
    Vec3 a;
    Vec3 b;
    s32 f;
    s32 l;
    s32 j;
    s32 g;
    s32 h;
    s32 i;
    s32 m;
    if (mUnk_48c == 1) {
        func_02010554(this);
    }
    if (mUnk_464 != 0) {
        mUnk_4a9 = 1;
    }
    if (mUnk_464 != 0 && mUnk_48c == 1) {
        data_020f18c8->vfunc_104(0);
    }
    if (func_02012ac0(this) != 0) {
        return;
    }
    func_02004a24(this);
    mUnk_608 = mUnk_608 + 1;
    func_0200d140(this);
    func_0200e114(this);
    func_0200e108(this);
    func_0200e0d8(this);
    if (mUnk_60e != 0) {
        return;
    }
    func_020126c0(this);
    mUnk_378 = 0;
    mUnk_374 = mUnk_378;
    mUnk_370 = mUnk_374;
    vfunc_138();
    mUnk_604 = func_02058524(&mUnk_2fc, vfunc_130());
    func_02004768(this);
    i = func_02005208(this);
    func_020b1468(&a, i, 0, -func_020051fc(this));
    f = func_020b126c(&a);
    b.x = b.y = b.z = 0;
    if (f < 0x2aa) {
        b.x = b.y = b.z = 0;
    } else {
        func_020b144c(&b, &a);
        func_020b12cc(&b);
    }
    if (mUnk_48c == 1) {
        mUnk_2bc[0] = 1;
    } else if (mUnk_48c == 2 && mUnk_558 != -1) {
        mUnk_2bc[0] = 4;
    } else {
        mUnk_2bc[0] = 2;
    }
    if (mUnk_750 == 4) {
        if (func_0200dd70(this, &e) == 0) {
            e = func_020051a8(this);
        }
        func_02005598(this, e);
    }
    l = mUnk_3cc;
    func_020140ac(this, l);
    if (mUnk_750 != 0 && mUnk_6b8.mUnk_00 != 0) {
        func_02014094(this, l);
    }
    if (mUnk_464 != 0 && f < 0x2aa) {
        func_0200dc84(this);
    }
    if ((mUnk_418 & 0x800) == 0 && f > 0x2aa) {
        mUnk_3dc = 0x6488;
        func_02005598(this, func_020051a8(this));
        mUnk_3dc = mUnk_630;
    }
    j = 0x1000;
    c = j;
    if (mUnk_750 == 0 || mUnk_6b8.mUnk_00 == 0) {
        if (func_020111fc(this) == 0 && func_020110f0(this) == 0 && func_02011080(this) == 0 &&
            func_02010d84(this) == 0) {
            func_02010d18(this);
        }
    }
    mUnk_60d = 0;
    d = func_020583fc(&mUnk_2fc, vfunc_130());
    h = func_020567ac(&mUnk_2f8, d);
    g = func_020567a0(&mUnk_2f8, d);
    m = mUnk_5f0;
    switch (m) {
        case 0:
            mUnk_600 = 1;
            mUnk_65c = 0;
            func_0200dc84(this);
            break;
        case 1:
        case 2:
            func_02005530(this, 1);
            mUnk_600 = 1;
            mUnk_65c = 0;
            z = VEC_Mag(&mUnk_650);
            if (z > 0) {
                s32 n = (mUnk_63c * g) >> 12;
                if (n <= 0) {
                    if (mUnk_63c <= 0 || g <= 0) {
                        n = 0;
                    } else {
                        n = 1;
                    }
                }
                z = z - n;
                if (z < 0) {
                    z = 0;
                }
                func_020b12fc(&mUnk_650, z);
            }
            if (mUnk_750 != 0) {
                func_0200f594(this);
            } else if (mUnk_5f4 != 0) {
                func_0200eae8(this);
            } else if (f > 0x2aa) {
                func_0201009c(this);
            }
            break;
        case 3:
            mUnk_600 = 1;
            mUnk_65c = 0;
            z = VEC_Mag(&mUnk_650);
            if (z > 0) {
                s32 n = (mUnk_63c * g) >> 12;
                if (n <= 0) {
                    if (mUnk_63c <= 0 || g <= 0) {
                        n = 0;
                    } else {
                        n = 1;
                    }
                }
                z = z - n;
                if (z < 0) {
                    z = 0;
                }
                func_020b12fc(&mUnk_650, z);
            }
            if (mUnk_750 != 0) {
                func_0200f594(this);
            } else if (mUnk_5f4 != 0) {
                func_0200eae8(this);
            } else if (f <= 0x2aa) {
                func_02010114(this);
            } else {
                z = vfunc_138();
                if (z == func_020051a8(this)) {
                    func_02010060(this);
                }
            }
            break;
        case 4:
            mUnk_600 = 1;
            mUnk_65c = 0;
            func_0200a0d8_inline(this, &b, mUnk_638, mUnk_63c, h, g);
            g = VEC_Mag(&mUnk_650);
            if (g > 0 && g > mUnk_640) {
                g = mUnk_640;
                func_020b12fc(&mUnk_650, g);
            }
            if (mUnk_750 != 0) {
                func_0200f54c(this);
            } else if (f > 0x2aa && mUnk_5f4 == 0) {
                if (f >= 0x1000 && g == mUnk_640) {
                    func_0201001c(this);
                }
            } else {
                func_02010114(this);
            }
            break;
        case 5:
            mUnk_600 = 1;
            mUnk_65c = 0;
            if ((mUnk_60a & 15) == 0 && (mUnk_418 & 0xe000) == 0) {
                Unk02040018E *n = mUnk_2f8;
                Vec3 *o = vfunc_130();
                func_0200ded8(n, o, vfunc_138());
            }
            func_0200a0d8_inline(this, &b, mUnk_644, mUnk_648, h, g);
            if (mUnk_750 != 0) {
                func_0200f54c(this);
            } else if (f < 0x1000 || mUnk_5f4 != 0) {
                func_0200ffd8(this);
            } else {
                z = VEC_Mag(&mUnk_650);
                if (z > 0) {
                    s32 n = (s32) (((s64) mUnk_64c * f + 0x800) >> 12);
                    if (z > n) {
                        func_020b12fc(&mUnk_650, n);
                    }
                }
            }
            break;
        case 6:
            mUnk_600 = 1;
            mUnk_65c = 0;
            if (f >= 0x1000 && mUnk_5f4 == 0) {
                func_0201001c(this);
            } else {
                z = VEC_Mag(&mUnk_650);
                if (z > 0) {
                    s32 n = (mUnk_648 * g) >> 12;
                    if (n <= 0) {
                        if (mUnk_648 <= 0 || g <= 0) {
                            n = 0;
                        } else {
                            n = 1;
                        }
                    }
                    z = z - n;
                    if (z < 0) {
                        z = 0;
                    }
                    func_020b12fc(&mUnk_650, z);
                }
                if (z <= mUnk_640) {
                    func_02010060(this);
                }
            }
            break;
        case 7:
            mUnk_600 = 1;
            mUnk_65c = 0;
            if (mUnk_5f4 != 0) {
                break;
            }
            if (func_02011018(this) != 0) {
                func_0200dc84(this);
                func_0200fe80(this);
                break;
            }
            if (func_02011004(this) != 0) {
                func_0200dc84(this);
                if (mUnk_398 < vfunc_130()->z) {
                    func_020140ac(this, 0);
                }
                if (mUnk_48c == 1) {
                    func_02015a0c(&data_020f18ac->mUnk_60dc[mUnk_558]);
                }
                func_02010114(this);
                break;
            }
            if (f <= 0x2aa) {
                func_0200dc84(this);
                j = 0;
                break;
            }
            z = (mUnk_62c->mUnk_84 << 9) / 60;
            {
                Vec3 n = a;
                func_020b144c(&mUnk_650, func_020b13b4(&n, z));
            }
            func_020140ac(this, func_020c1b28(-a.x, -a.z));
            if (a.z > 0) {
                j = -((mUnk_62c->mUnk_86 << 12) / 100);
            } else {
                j = (mUnk_62c->mUnk_86 << 12) / 100;
            }
            break;
        case 34:
            mUnk_600 = 1;
            mUnk_65c = 0;
            func_0200dc84(this);
            if (func_020020d4(mUnk_2a8, mUnk_38) != 0) {
                mUnk_384 = mUnk_738;
                mUnk_388 = mUnk_73c;
                mUnk_38c = mUnk_740;
                if (mUnk_48c == 1) {
                    func_02015a0c(&data_020f18ac->mUnk_60dc[mUnk_558]);
                }
                func_02010114(this);
            }
            break;
        case 35:
            mUnk_600 = 1;
            mUnk_65c = 0;
            func_0200dc84(this);
            if (func_020020d4(mUnk_2a8, mUnk_38) != 0) {
                mUnk_384 = mUnk_738;
                mUnk_388 = mUnk_73c;
                mUnk_38c = mUnk_740;
                func_0200ff9c(this);
                mUnk_508.vfunc_2(func_02010fdc(func_020583fc(&mUnk_2fc, vfunc_130())));
            }
            break;
        case 30:
        case 31:
            mUnk_600 = 1;
            mUnk_65c = 0;
            func_0200dc84(this);
            break;
        case 38:
            mUnk_600 = 1;
            mUnk_65c = 0;
            func_0200dc84(this);
            if (mUnk_60a > *(u16 *) ((u8 *) mUnk_62c + mUnk_704 * 12 + 0x66)) {
                mUnk_710 = 0;
                func_02010534(&mUnk_508);
                func_0200fc80(this);
            }
            break;
        case 39:
            mUnk_600 = 0;
            if (func_02011c64(this) != 0) {
                u32 c = *(u16 *) ((u8 *) mUnk_62c + mUnk_704 * 12 + 0x6c);
                if (c > 0) {
                    func_0200facc(this, c);
                } else {
                    func_02010114(this);
                }
            }
            break;
        case 41:
        case 42:
            mUnk_600 = 0;
            func_0200dc84(this);
            z = mUnk_65c + vfunc_130()->y;
            if (z > 0) {
                mUnk_65c = mUnk_65c - mUnk_70c;
                break;
            }
            mUnk_65c = 0;
            mUnk_384 = mUnk_724;
            mUnk_388 = mUnk_728;
            mUnk_38c = mUnk_72c;
            func_0200fb18(this, mUnk_62c->mUnk_7e);
            break;
        case 43:
        case 44:
        case 45:
        case 47:
            mUnk_600 = 0;
            func_0200dc84(this);
            if (func_020020d4(mUnk_2a8, mUnk_38) != 0) {
                func_020127d0(this, 7);
            }
            z = mUnk_65c + vfunc_130()->y;
            if (z > 0) {
                mUnk_65c = mUnk_65c - mUnk_70c;
                break;
            }
            mUnk_65c = 0;
            if (mUnk_5f0 == 45) {
                break;
            }
            mUnk_384 = mUnk_724;
            mUnk_388 = mUnk_728;
            mUnk_38c = mUnk_72c;
            if (mUnk_5f0 == 47 && mUnk_48c == 1) {
                func_02015a0c(&data_020f18ac->mUnk_60dc[mUnk_558]);
            }
            func_0200fb18(this, mUnk_62c->mUnk_7e);
            break;
        case 40:
            mUnk_600 = 1;
            mUnk_65c = 0;
            func_0200dc84(this);
            if (mUnk_60a == 1 && (mUnk_418 & 0xe000) == 0) {
                func_020104e4(&mUnk_508);
                Unk02040018E *n = mUnk_2f8;
                func_0200ded4(n, vfunc_130());
            }
            if ((u32) mUnk_60a >= mUnk_730) {
                func_02010114(this);
            }
            break;
        case 23:
        case 46:
        case 48:
        case 49:
        case 50:
            mUnk_600 = 0;
            mUnk_624 = mUnk_624 - mUnk_61c;
            mUnk_65c = mUnk_624;
            mUnk_650.x = mUnk_620;
            mUnk_650.y = 0;
            mUnk_650.z = mUnk_628;
            z = mUnk_604 & 0xf6;
            if (mUnk_65c + vfunc_130()->y > 0 && z == 0) {
                break;
            }
            func_02005530(this, 1);
            func_0200dc84(this);
            mUnk_65c = 0;
            {
                Vec3 n = *vfunc_130();
                n.y = 0;
                mUnk_384 = n.x;
                mUnk_388 = n.y;
                mUnk_38c = n.z;
            }
            if (z != 0) {
                if ((z & 64) != 0) {
                    func_0201194c(this);
                    func_0200fb60(this);
                } else {
                    func_0201233c(this);
                    func_0200f8b8(this);
                }
            } else if (mUnk_5f0 == 50) {
                func_0200f5d4(this);
            } else {
                func_02010114(this);
            }
            break;
        case 51:
            mUnk_600 = 1;
            mUnk_65c = 0;
            func_0200dc84(this);
            if (mUnk_60a > 60) {
                func_02010114(this);
            }
            break;
        case 18: {
            mUnk_600 = 1;
            mUnk_65c = 0;
            func_0200dc84(this);
            Unk02003260A *n = func_02007818(&mUnk_754) != 0 ? mUnk_754.mUnk_00 : 0;
            if (n != 0 && n->vfunc_b0() == 0 && mUnk_60a <= 300) {
                break;
            }
            if (n != 0) {
                n->vfunc_cc();
                n->mUnk_418 = n->mUnk_418 | 0x200000;
            }
            func_0200f4cc(this);
            break;
        }
        case 24:
            mUnk_600 = 0;
            if (func_02011c64(this) != 0) {
                Unk02003260A *n = func_02007818(&mUnk_754) != 0 ? mUnk_754.mUnk_00 : 0;
                if (n != 0) {
                    n->vfunc_cc();
                    n->mUnk_418 = n->mUnk_418 | 0x200000;
                }
                func_0200f4cc(this);
            }
            break;
        case 19:
            mUnk_600 = 1;
            mUnk_65c = 0;
            func_0200dc84(this);
            if (func_020020d4(mUnk_2a8, mUnk_38) == 0 && mUnk_696 != 1) {
                break;
            }
            func_02005530(this, 1);
            if (mUnk_760 != 0) {
                func_02064440(mUnk_760);
                mUnk_760 = 0;
            }
            if (mUnk_6e0 != 0) {
                func_02006dbc(data_020f1888, mUnk_6e0);
                mUnk_6e0 = 0;
            }
            func_020079b0(&mUnk_6b8);
            func_0200f594(this);
            break;
        case 22:
            mUnk_600 = 1;
            if (func_02011c64(this) != 0) {
                func_02010114(this);
            }
            break;
        case 25:
            mUnk_600 = 1;
            if (func_02011c64(this) != 0) {
                func_02005530(this, 1);
                func_02010114(this);
            }
            break;
        case 20:
            mUnk_600 = 1;
            mUnk_65c = 0;
            j = 0x1000;
            c = 0x1000;
            if (mUnk_750 == 4) {
                if (func_0200dd00(this) != 0) {
                    func_0200ea34(this);
                    MapSpecial *n = mUnk_2f8->mUnk_1ae0;
                    if (n != 0) {
                        n->func_v28(1);
                    }
                } else {
                    Unk0205f51cC *n = mUnk_2f8->mUnk_1a68;
                    s32 t;
                    if (n != 0) {
                        t = n->mUnk_16 != 0 ? 1 : 0;
                    } else {
                        t = 0;
                    }
                    if (t != 0) {
                        func_0200dd6c(this);
                    }
                }
            }
            z = VEC_Mag(&mUnk_650);
            if (z > 0) {
                s32 n = (mUnk_63c * g) >> 12;
                if (n <= 0) {
                    if (mUnk_63c <= 0 || g <= 0) {
                        n = 0;
                    } else {
                        n = 1;
                    }
                }
                z = z - n;
                if (z < 0) {
                    z = 0;
                }
                func_020b12fc(&mUnk_650, z);
            }
            if (f > 0x2aa) {
                func_0200f54c(this);
            }
            break;
        case 21:
            mUnk_600 = 1;
            mUnk_65c = 0;
            j = 0x1000;
            c = 0x1000;
            if ((mUnk_60a & 15) == 0 && (mUnk_418 & 0xe000) == 0) {
                Unk02040018E *n = mUnk_2f8;
                Vec3 *o = vfunc_130();
                func_0200ded8(n, o, vfunc_138());
            }
            func_0200a0d8_inline(this, &b, mUnk_644, mUnk_648, h, g);
            if (mUnk_750 == 4) {
                if (func_0200dd00(this) != 0) {
                    func_0200ea34(this);
                } else {
                    Unk0205f51cC *n = mUnk_2f8->mUnk_1a68;
                    if (n != 0 && n->mUnk_16 != 0) {
                        func_0200dd6c(this);
                    }
                }
            }
            if (f >= 0x1000) {
                z = VEC_Mag(&mUnk_650);
                if (z > 0) {
                    s32 n = (s32) (((s64) mUnk_64c * f + 0x800) >> 12);
                    if (z > n) {
                        func_020b12fc(&mUnk_650, n);
                        func_020b12fc(&mUnk_650, n);
                    }
                }
            } else if (f > 0x2aa) {
                z = VEC_Mag(&mUnk_650);
                if (z > 0) {
                    s32 n = mUnk_640;
                    if (z > n) {
                        func_020b12fc(&mUnk_650, n);
                        func_020b12fc(&mUnk_650, n);
                    }
                }
            } else {
                func_0200f594(this);
            }
            break;
        case 28:
            mUnk_600 = 1;
            mUnk_65c = 0;
            z = vfunc_138() + 0x359;
            if (z > 0x3244) {
                z = z - ((z + 0x3244) / 0x6488) * 0x6488;
            } else if (z < -0x3244) {
                z = ((((z < 0) ? -z : z) + 0x3244) / 0x6488) * 0x6488 + z;
            }
            func_020140ac(this, z);
            if (mUnk_7fc != 0) {
                z = 120 - mUnk_60a;
                if (z < 1) {
                    func_0200f594(this);
                    break;
                }
                Vec3 n;
                n.x = mUnk_7f0;
                n.y = mUnk_7f4;
                n.z = mUnk_7f8;
                Vec3 o = *vfunc_130();
                func_020b141c(&n, &o);
                n.x = n.x / z;
                n.y = n.y / z;
                n.z = n.z / z;
                func_020b144c(&mUnk_650, &n);
            } else {
                func_0200dc84(this);
            }
            break;
        case 26:
            mUnk_600 = 1;
            mUnk_65c = 0;
            func_0200dc84(this);
            if (mUnk_5f4 == 0) {
                func_02010114(this);
            }
            break;
        case 9:
            mUnk_600 = 1;
            mUnk_65c = 0;
            func_0200dc84(this);
            if (func_020020d4(mUnk_2a8, mUnk_38) != 0) {
                func_020082d4();
            }
            break;
        case 10:
            mUnk_600 = 1;
            mUnk_65c = 0;
            func_0200dc84(this);
            if (func_020020d4(mUnk_2a8, mUnk_38) != 0) {
                mUnk_2b7 = mUnk_2b7 | 1;
            }
            break;
        case 52:
            mUnk_600 = 1;
            mUnk_65c = 0;
            func_0200dc84(this);
            if ((mUnk_604 & 6) != 0) {
                func_02012310(this);
                func_02005530(this, 1);
                func_0200fbd8(this);
            } else if (mUnk_60a > 5) {
                func_02005530(this, 1);
                func_02010114(this);
            }
            break;
        case 53: {
            mUnk_600 = 1;
            mUnk_65c = 0;
            z = vfunc_138();
            s32 n;
            if (z >= 0) {
                n = data_020df688[(((z << 16) / 0x6488) & 0xffff) >> 4 << 1];
            } else {
                n = -data_020df688[(((-z << 16) / 0x6488) & 0xffff) >> 4 << 1];
            }
            Vec3 o;
            o.x = -n;
            o.y = 0;
            if (z < 0) {
                z = -z;
            }
            o.z = -data_020df688[((((z << 16) / 0x6488) & 0xffff) >> 4 << 1) + 1];
            Vec3 p = o;
            Vec3 q;
            q.x = p.x;
            q.y = p.y;
            q.z = p.z;
            func_020b144c(&mUnk_650, &q);
            func_020b13b4(&mUnk_650, 0x222);
            if (mUnk_60a > 60 || mUnk_5f4 != 0) {
                func_02005530(this, 1);
                func_0200dc84(this);
                func_0200ffd8(this);
            }
            break;
        }
        case 55:
            mUnk_600 = 1;
            mUnk_65c = 0;
            func_0200dc84(this);
            if (mUnk_60a < 30) {
                func_02004204(this, 1);
            } else {
                func_02004204(this, 0);
                mUnk_734 = mUnk_734 - 0x155;
                if (mUnk_734 < 0) {
                    mUnk_734 = 0;
                }
                mUnk_678 = -mUnk_734;
            }
            if (mUnk_734 == 0) {
                func_02005530(this, 1);
                func_0200ffd8(this);
            }
            break;
        case 56:
            mUnk_600 = 1;
            mUnk_65c = 0;
            func_0200dc84(this);
            if (mUnk_60a >= 0 && mUnk_60a <= 20) {
                mUnk_702 = (((mUnk_60a << 12) / 20) * 30) >> 12;
            }
            if (mUnk_60a >= 20 && mUnk_60a <= 40) {
                z = ((0x1000 - (((mUnk_60a - 20) << 12) / 20)) * 30) >> 12;
                if (z > 0) {
                    mUnk_41f = z;
                } else {
                    func_02004204(this, 1);
                }
            }
            break;
        case 57:
            mUnk_600 = 1;
            mUnk_65c = 0;
            func_0200dc84(this);
            if (mUnk_60a < 30) {
                func_02004204(this, 1);
            } else {
                func_02004204(this, 0);
                if (mUnk_60a >= 50 && mUnk_60a <= 70) {
                    mUnk_702 = ((0x1000 - (((mUnk_60a - 50) << 12) / 20)) * 30) >> 12;
                }
                if (mUnk_60a >= 30 && mUnk_60a <= 50) {
                    z = ((((mUnk_60a - 30) << 12) / 20) * 30) >> 12;
                    if (z > 0) {
                        mUnk_41f = z;
                        func_02004204(this, 0);
                    } else {
                        func_02004204(this, 1);
                    }
                }
            }
            if (mUnk_60a > 70) {
                func_020127d0(this, 3);
                mUnk_734 = mUnk_734 - 0x155;
                if (mUnk_734 < 0) {
                    mUnk_734 = 0;
                }
            }
            mUnk_678 = -mUnk_734;
            if (mUnk_734 == 0) {
                func_02005530(this, 1);
                func_0200ffd8(this);
            }
            break;
        case 58:
            mUnk_600 = 1;
            mUnk_65c = 0;
            func_0200dc84(this);
            if (mUnk_60a >= 120) {
                z = 428;
            } else {
                z = (s32) (((s64) func_020c1734(mUnk_60a, 120) * -1287 + 0x800) >> 12) + 0x6b3;
            }
            l = l - z;
            func_020140ac(this, l);
            if (mUnk_60a > 120) {
                z = l - 0x3244;
                if (z > 0x3244) {
                    z = z - ((z + 0x3244) / 0x6488) * 0x6488;
                } else if (z < -0x3244) {
                    z = ((((z < 0) ? -z : z) + 0x3244) / 0x6488) * 0x6488 + z;
                }
                if (z < 0) {
                    z = -z;
                }
                if (z < 0xc91) {
                    func_02005530(this, 1);
                    func_020140ac(this, 0x3244);
                    func_02010114(this);
                }
            }
            break;
        case 59: {
            mUnk_600 = 1;
            mUnk_65c = 0;
            func_0200dc84(this);
            if (mUnk_60a >= 60) {
                z = 0x6b3;
            } else {
                z = (s32) (((s64) func_020c1734(mUnk_60a, 60) * 0x507 + 0x800) >> 12) + 428;
            }
            func_020140ac(this, l - z);
            Vec3 *o = vfunc_130();
            MapSpecial *p = mUnk_2f8->mUnk_1ae0;
            if (p == 0) {
                q = *o;
            } else {
                q = p->func_v22(o);
            }
            Vec3 r = q;
            Vec3 s;
            s.x = r.x;
            s.y = r.y;
            s.z = r.z;
            Vec3 t = *vfunc_130();
            func_020b141c(&s, &t);
            if (func_020b126c(&s) > 0) {
                s.y = 0;
                func_020b12fc(&s, 136);
                func_020b144c(&mUnk_650, &s);
            }
            break;
        }
        case 60:
            mUnk_600 = 1;
            mUnk_65c = 0;
            func_0200dc84(this);
            func_020140ac(this, 0);
            z = (mUnk_5fc << 9) + 10240;
            if (mUnk_5fe != 0) {
                mUnk_5fe = mUnk_5fe - 1;
                if (mUnk_5fe == 0) {
                    func_020127d0(this, 3);
                }
                mUnk_60a = 0;
            } else if (mUnk_734 < z) {
                mUnk_734 = mUnk_734 + 0x155;
                if (mUnk_734 >= z) {
                    func_020127d0(this, 1);
                }
            }
            if (mUnk_60a == mUnk_700 + 56) {
                func_02004204(this, 1);
            }
            mUnk_678 = -mUnk_734;
            z = mUnk_6f0 - vfunc_130()->x;
            if (z > mUnk_734) {
                mUnk_670 = mUnk_734;
            } else if (z < -mUnk_734) {
                mUnk_670 = -mUnk_734;
            } else {
                mUnk_670 = z;
            }
            break;
        case 61:
            mUnk_600 = 1;
            mUnk_65c = 0;
            func_0200dc84(this);
            if (mUnk_700 != 0) {
                mUnk_700 = mUnk_700 - 1;
                mUnk_60a = 0;
            }
            if (mUnk_60a < 81) {
                func_02004204(this, 1);
            } else {
                func_02004204(this, 0);
                mUnk_734 = mUnk_734 - 0x155;
                if (mUnk_734 < 0) {
                    mUnk_734 = 0;
                }
                mUnk_678 = -mUnk_734;
            }
            if (mUnk_734 == 0) {
                func_020127d0(this, 1);
                if (mUnk_5fe != 0) {
                    mUnk_5fe = mUnk_5fe - 1;
                } else {
                    func_02005530(this, 1);
                    func_0200ffd8(this);
                }
            }
            mUnk_678 = -mUnk_734;
            break;
        case 63: {
            mUnk_600 = 1;
            mUnk_65c = 0;
            j = 0x2000;
            z = vfunc_138();
            if (z > 0) {
                if (z < 0x1c47) {
                    z = 0x1c47;
                }
            } else if (z > -0x1c47) {
                z = -0x1c47;
            }
            if (f < 0x2aa) {
                if (z > 0) {
                    z = z + 214;
                } else {
                    z = z - 214;
                }
                if (z > 0x3244) {
                    z = 0x3244;
                } else if (z < -0x3244) {
                    z = -0x3244;
                }
            }
            func_020140ac(this, z);
            s32 n;
            if (z >= 0) {
                n = data_020df688[(((z << 16) / 0x6488) & 0xffff) >> 4 << 1];
            } else {
                n = -data_020df688[(((-z << 16) / 0x6488) & 0xffff) >> 4 << 1];
            }
            Vec3 o;
            o.x = -n;
            o.y = 0;
            if (z < 0) {
                z = -z;
            }
            o.z = -data_020df688[((((z << 16) / 0x6488) & 0xffff) >> 4 << 1) + 1];
            Vec3 p = o;
            Vec3 q;
            q.x = p.x;
            q.y = p.y;
            q.z = p.z;
            func_020b144c(&mUnk_650, &q);
            func_020b13b4(&mUnk_650, (mUnk_62c->mUnk_0e << 9) / 60);
            mUnk_660 = mUnk_660 + 142;
            if (mUnk_660 > 1280) {
                mUnk_660 = 1280;
            }
            mUnk_650.z = mUnk_660;
            break;
        }
        case 17:
            mUnk_600 = 1;
            mUnk_65c = 0;
            func_0200dc84(this);
            if (mUnk_60a == 30) {
                func_02004204(this, 1);
            }
            break;
        case 37:
            mUnk_600 = 0;
            mUnk_664 = mUnk_664 - (mUnk_62c->mUnk_be << 9) / 3600;
            if (mUnk_664 > 0) {
                Vec3 n;
                n.x = mUnk_724;
                n.y = mUnk_728;
                n.z = mUnk_72c;
                func_020b144c(&mUnk_650, &n);
                Vec3 o = *vfunc_130();
                func_020b141c(&mUnk_650, &o);
                mUnk_650.y = 0;
                func_020b12fc(&mUnk_650, mUnk_664);
                if (mUnk_708 > 0) {
                    s32 p = func_020c1734(mUnk_664, (mUnk_62c->mUnk_be << 9) / 3600);
                    s32 q = func_020c1734(mUnk_708, mUnk_70c);
                    s32 r = p - q;
                    if (r < 0) {
                        mUnk_708 = mUnk_708 - mUnk_70c;
                        func_020127d0(this, 6);
                    } else {
                        s32 s = mUnk_70c;
                        s32 t = s / 2;
                        s32 u = mUnk_708 / 2;
                        s32 v = (s32) (((s64) r * r + 0x800) >> 12);
                        s32 w = (s32) (((s64) t * v + 0x800) >> 12);
                        s32 x = (s32) (((s64) u * q + 0x800) >> 12);
                        if (w <= mUnk_710 + x) {
                            mUnk_708 = mUnk_708 - s;
                        }
                        if (mUnk_710 > 40960) {
                            func_020127d0(this, 6);
                        }
                    }
                } else {
                    mUnk_708 = mUnk_708 - mUnk_70c;
                    if (mUnk_67c == 6) {
                        func_020127d0(this, 7);
                    }
                }
                mUnk_710 = mUnk_710 + mUnk_708;
                if (mUnk_710 < 0) {
                    mUnk_710 = 0;
                }
                mUnk_65c = mUnk_710 - vfunc_130()->y;
                Vec3 y;
                y.x = mUnk_650.x;
                y.y = mUnk_650.y;
                y.z = mUnk_650.z;
                if (VEC_Mag(&y) > 0) {
                    func_020b132c(&y);
                    if (mUnk_67c == 5) {
                        vfunc_134(func_020c1b28(y.x, y.z));
                    } else {
                        vfunc_134(func_020c1b28(-y.x, -y.z));
                    }
                }
            } else {
                mUnk_65c = 0;
                func_0200dc84(this);
                mUnk_384 = mUnk_724;
                mUnk_388 = mUnk_728;
                mUnk_38c = mUnk_72c;
                mUnk_618 = mUnk_62c->mUnk_c6;
                if (mUnk_618 > 0) {
                    mUnk_615 = 1;
                } else {
                    mUnk_615 = 0;
                }
                func_0200fb18(this, mUnk_62c->mUnk_7e);
            }
            break;
        case 12:
            mUnk_600 = 0;
            mUnk_65c = 0;
            func_0200dc84(this);
            break;
        case 11:
        case 13:
            mUnk_600 = 0;
            mUnk_65c = 0;
            func_0200dc84(this);
            break;
        case 14:
            mUnk_600 = 0;
            mUnk_65c = 0;
            func_0200dc84(this);
            if (vfunc_130()->y > 0) {
                func_0200ec98(this);
            }
            break;
        case 15:
            mUnk_600 = 0;
            z = mUnk_65c + vfunc_130()->y;
            if (z > 0) {
                mUnk_65c = mUnk_65c - (mUnk_62c->mUnk_7c << 9) / 3600;
                break;
            }
            mUnk_65c = 0;
            {
                Vec3 n = *vfunc_130();
                n.y = 0;
                mUnk_384 = n.x;
                mUnk_388 = n.y;
                mUnk_38c = n.z;
            }
            func_0200ec30(this, mUnk_62c->mUnk_7e);
            break;
        case 16:
            mUnk_600 = 1;
            mUnk_65c = 0;
            func_0200dc84(this);
            if (mUnk_60a == 1 && (mUnk_418 & 0xe000) == 0) {
                func_020104e4(&mUnk_508);
                Unk02040018E *n = mUnk_2f8;
                func_0200ded4(n, vfunc_130());
            }
            if ((u32) mUnk_60a >= mUnk_730) {
                func_0200ecf4(this);
            }
            break;
        case 32:
            mUnk_600 = 0;
            mUnk_65c = 0;
            func_0200dc84(this);
            break;
    }
    mUnk_60a = mUnk_60a + 1;
    g = VEC_Mag(&mUnk_650);
    if (mUnk_600 != 0) {
        z = func_020567b8(&mUnk_2f8, d);
        if (mUnk_5fc != 0) {
            z = (z * 25) / 100;
        }
        if (z == 0x1000 && mUnk_668 == 0) {
            mUnk_66c = g;
        } else if (g > 0) {
            s32 n = (s32) (((s64) g * z + 0x800) >> 12);
            if (n < mUnk_634) {
                mUnk_66c = n;
            }
            s32 o = n - mUnk_66c;
            if (o > 85) {
                mUnk_66c = mUnk_66c + 85;
                mUnk_668 = 1;
            } else if (o < -85) {
                mUnk_66c = mUnk_66c - 85;
                mUnk_668 = 1;
            } else {
                mUnk_66c = n;
                mUnk_668 = 0;
            }
        } else {
            mUnk_66c = 0;
        }
    } else {
        mUnk_66c = g;
    }
    mUnk_6a0 = j;
    if (mUnk_750 != 0 && mUnk_6b8.mUnk_00 != 0) {
        mUnk_6b8.mUnk_14 = c;
    }
    func_0200d250(this);
    func_0200db74(this);
    z = func_02010558(this);
    if (z == -1) {
        return;
    }
    if (func_02017b74(&data_020f18ac->mUnk_60dc[z], 0) != this) {
        return;
    }
    s32 n = 1;
    if (data_020dcd64[mUnk_5f0].mUnk_00 == 0 && data_020dcd64[m].mUnk_00 == 0) {
        n = 0;
    }
    s32 o = 1;
    if (data_020dcd65[mUnk_5f0].mUnk_00 == 0 && data_020dcd65[m].mUnk_00 == 0) {
        o = 0;
    }
    Vec3 p = *vfunc_130();
    if (mUnk_5f0 == 41 || mUnk_5f0 == 47) {
        if (p.y > 0) {
            p.z = p.z - p.y;
        }
    }
    p.y = 0;
    func_0201676c(&data_020f18ac->mUnk_60dc[z], &p, n, o, 0);
}
