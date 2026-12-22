#include "ov013/code_02106228.h"
#include "ov013/code_020ffa38.h"
#include "main/code_01ff8000.h"
#include "main/code_02007010.h"
#include "main/code_02007484.h"
#include "main/code_02006fb8.h"
#include "main/code_02002274.h"
#include "main/code_02006f38.h"
#include "main/code_02007574.h"
#include "main/code_020b6494.h"
#include "main/code_020b6480.h"
#include "main/code_020b20b0.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "code_020cbe2c.h"
#include "code_020c6fb0.h"
#include "registers.h"
#include "ov013/code_020fa3a0_ov013.h"
#include "main/code_02007048.h"
#include "main/code_020070c8.h"
#include "main/code_02073eb8.h"
#include "main/code_02001af4.h"
#include "code_020c7d94.h"
#include "main/code_02006e80.h"
#include "main/code_020b2bfc.h"
#include "main/code_020020d4.h"
#include "ov013/code_02102000.h"
#include "main/code_020b132c.h"
#include "main/code_020b2bd4.h"

inline Billboard::Billboard() {
    func_020b6494((Unk020b6494 *) &mUnk_3c);
    func_02007574((Unk020b6494 *) &mUnk_8c);
    func_02002274(&mUnk_2a0);
    func_02006f38(this);
}

inline Billboard::~Billboard() {
    func_020b6480(&mUnk_8c);
    func_020b6480((Unk02007558 *) &mUnk_3c);
}

static inline u32 func_ov013_02106d74_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

UnkStruct_02106cf0::UnkStruct_02106cf0(s32 a) {
    Unk020b4f84 u;
    FSFile f;
    s32 i;
    mUnk_2b0 = 0;
    mUnk_2d8 = 0;
    mUnk_2dc = 0;
    mUnk_2e0 = 0;
    mUnk_2e4 = 0;
    mUnk_2e8 = 0;
    mUnk_2e9 = 0;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (a == 0) {
        func_020b45b8(&f, data_ov013_02108168);
    } else {
        func_020b45b8(&f, data_ov013_02108180);
    }
    mUnk_2b0 = func_020b20e8(func_ov013_02106d74_inline(&f, 1));
    func_020b44a0(&f, mUnk_2b0, 0);
    DC_FlushRange(mUnk_2b0, func_020b4554(&f));
    func_020b5148(&u, mUnk_2b0, func_020b4554(&f));
    for (i = 0; i < 9; i++) {
        mUnk_2b4[i] = (Unk02007048B *) func_020b4fb0(&u, data_ov013_02107460[i]);
    }
    *(u32 *) func_02006fb8((Unk02006fb8 *) this) |= 0x20;
    func_ov013_02106bc0(mUnk_2e8);
    if (func_ov013_02100398_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}

UnkStruct_02106cf0::~UnkStruct_02106cf0() {
    if (mUnk_2b0 != 0) {
        func_020b20b0(mUnk_2b0);
    }
}

void UnkStruct_02106cf0::func_ov013_02106c2c() {
    if (mUnk_2e9 != 0) {
        Vec3 v = *vfunc_08();
        if (v.x > mUnk_2d8) {
            v.x -= mUnk_2e0;
            if (v.x <= mUnk_2d8) {
                v.x = mUnk_2d8;
            }
        } else if (v.x < mUnk_2d8) {
            v.x += mUnk_2e0;
            if (v.x >= mUnk_2d8) {
                v.x = mUnk_2d8;
            }
        }
        if (v.y > mUnk_2dc) {
            v.y -= mUnk_2e4;
            if (v.y <= mUnk_2dc) {
                v.y = mUnk_2dc;
            }
        } else if (v.y < mUnk_2dc) {
            v.y += mUnk_2e4;
            if (v.y >= mUnk_2dc) {
                v.y = mUnk_2dc;
            }
        }
        if (v.x == mUnk_2d8 && v.y == mUnk_2dc) {
            mUnk_2e9 = 0;
        }
        func_0200702c(this, &v);
    }
    func_01ff8b04(this);
}

void UnkStruct_02106cf0::func_ov013_02106be8() {
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff;
    reg_G3_POLYGON_ATTR = 0x151e00c0;
    func_02007484(this, -vfunc_08()->y, 3);
}

void UnkStruct_02106cf0::func_ov013_02106bc0(s8 a) {
    mUnk_2e8 = a;
    func_02007048(this);
    func_020070c8(this, mUnk_2b4[mUnk_2e8]);
}

void func_ov013_02106b24(UnkStruct_02106cf0 *a, s32 b, s32 c, s32 d) {
    Vec3 v = *a->vfunc_08();
    if (v.x >= b) {
        a->func_ov013_02106b00(0);
    } else {
        a->func_ov013_02106b00(1);
    }
    s32 e = v.x - b;
    if (e < 0) {
        e = -e;
    }
    v.x = e;
    e = v.y - c;
    if (e < 0) {
        e = -e;
    }
    v.y = e;
    a->mUnk_2e9 = 1;
    a->mUnk_2d8 = b;
    a->mUnk_2dc = c;
    a->mUnk_2e0 = d * v.x / (v.x + v.y) + 1;
    a->mUnk_2e4 = d * v.y / (v.x + v.y) + 1;
}

void UnkStruct_02106cf0::func_ov013_02106b00(s32 a) {
    if (a != 0) {
        mUnk_70 = -0x1000;
        mUnk_74 = 0x1000;
        mUnk_78 = 0x1000;
    } else {
        mUnk_70 = 0x1000;
        mUnk_74 = 0x1000;
        mUnk_78 = 0x1000;
    }
}

UnkStruct_02106a30::UnkStruct_02106a30() {
    s32 i;
    s32 t = OS_GetTickLo();
    mUnk_00 = new Unk020b2bfc(t | 1);
    for (i = 0; i < 2; i++) {
        mUnk_04[i] = new UnkStruct_02106cf0(i);
        mUnk_0c[i] = 0;
        mUnk_0e[i] = 0;
    }
}

s32 UnkStruct_02106cf0::func_ov013_02106a84(s32 a, s32 b) {
    if (mUnk_2ea == 1) {
        if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
            Vec3 v = *vfunc_08();
            v.x = (v.x >> 5) + 128;
            v.y = 96 - (v.y >> 5);
            if (a >= v.x - 16 && a <= v.x + 16 && b >= v.y - 48 && b <= v.y) {
                return 1;
            }
        }
    }
    return 0;
}

UnkStruct_02106a30::~UnkStruct_02106a30() {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (mUnk_04[i] != 0) {
            delete mUnk_04[i];
        }
    }
    ::operator delete(mUnk_00);
}

void UnkStruct_02106a30::func_ov013_02106878(s32 a, s32 b) {
    s32 i;
    s32 c = 0;
    UnkStruct_02106cf0 *p;
    for (i = 0; i < 2; i++) {
        switch (mUnk_0c[i]) {
            case 2:
                if (mUnk_04[i]->func_ov013_02106a84(a, b) != 0) {
                    func_ov013_02106340(3, i);
                    break;
                }
            case 1:
                if (mUnk_04[i]->mUnk_2e9 == 0) {
                    if ((s8) mUnk_04[i]->mUnk_2e8 != 3 ||
                        func_020020d4(&mUnk_04[i]->mUnk_2a0, mUnk_04[i]->mUnk_30) != 0) {
                        func_ov013_02106340(2, i);
                    }
                }
                break;
            case 3:
                if (func_020020d4(&mUnk_04[i]->mUnk_2a0, mUnk_04[i]->mUnk_30) != 0) {
                    func_ov013_02106340(mUnk_0e[i], i);
                }
                break;
            case 4:
                if (mUnk_04[i]->func_ov013_02106a84(a, b) != 0) {
                    func_ov013_02106340(3, i);
                    break;
                }
                p = mUnk_04[i];
                if (p->mUnk_2e9 == 0) {
                    if ((s8) p->mUnk_2e8 == 3) {
                        if (func_020020d4(&p->mUnk_2a0, p->mUnk_30) == 0) {
                            break;
                        }
                    }
                    func_ov013_02106340(4, i);
                }
                break;
            case 5:
                if (func_020020d4(&mUnk_04[i]->mUnk_2a0, mUnk_04[i]->mUnk_30) != 0) {
                    func_ov013_02106340(6, i);
                }
                break;
            case 6:
                if (mUnk_04[i]->mUnk_2e9 == 0) {
                    if ((s8) mUnk_04[i]->mUnk_2e8 != 5) {
                        func_ov013_02106340(6, i);
                    }
                }
                break;
            case 7:
                if (mUnk_04[i]->mUnk_2e9 == 0) {
                    if ((s8) mUnk_04[i]->mUnk_2e8 != 6) {
                        func_ov013_02106340(7, i);
                    }
                }
                break;
            case 10:
                if (mUnk_04[i]->mUnk_2e9 == 0) {
                    func_ov013_02106340(c, i);
                }
                break;
        }
        mUnk_04[i]->func_ov013_02106c2c();
    }
}

void UnkStruct_02106a30::func_ov013_0210685c() {
    s32 i;
    for (i = 0; i < 2; i++) {
        mUnk_04[i]->func_ov013_02106be8();
    }
}

void UnkStruct_02106a30::func_ov013_02106840(s32 a) {
    s32 i;
    for (i = 0; i < 2; i++) {
        func_ov013_02106340(a, i);
    }
}

static inline void func_ov013_02106340_inline(Vec3 *a, Vec3 *b) {
    Vec3 c;
    c.x = b->x;
    c.y = b->y;
    c.z = b->z;
    func_020b144c(a, &c);
}

void UnkStruct_02106a30::func_ov013_02106340(s32 a, s32 b) {
    s32 e;
    s32 f;
    s32 g;
    s32 j;
    s32 k;
    Vec3 v;
    Vec3 w;
    s32 h;
    s32 i;
    v.x = v.y = v.z = 0;
    w.x = w.y = w.z = 0;
    mUnk_0e[b] = mUnk_0c[b];
    mUnk_0c[b] = a;
    switch (mUnk_0c[b]) {
        case 0:
            mUnk_04[b]->mUnk_2e9 = 0;
            break;
        case 1:
            if (b == 0) {
                v.x = -0x1000;
                v.y = -0x400;
                v.z = 0x400;
                func_0200702c(mUnk_04[b], &v);
                func_ov013_02106b24(mUnk_04[b], -0x700, -0x400, 32);
            } else {
                v.x = 0x1000;
                v.y = -0x400;
                v.z = 0x400;
                func_0200702c(mUnk_04[b], &v);
                func_ov013_02106b24(mUnk_04[b], 0x700, -0x400, 32);
            }
            mUnk_04[b]->func_ov013_02106bc0(1);
            mUnk_04[b]->mUnk_2ea = 1;
            break;
        case 2:
            func_ov013_02106340_inline(&v, mUnk_04[b]->vfunc_08());
            if (b == 0) {
                f = mUnk_04[1]->mUnk_2d8;
                g = mUnk_04[1]->mUnk_2dc;
                func_ov013_02106340_inline(&w, mUnk_04[1]->vfunc_08());
            } else {
                f = mUnk_04[0]->mUnk_2d8;
                g = mUnk_04[0]->mUnk_2dc;
                func_ov013_02106340_inline(&w, mUnk_04[0]->vfunc_08());
            }
            for (i = 0; i < 10; i++) {
                h = (func_020b2bd4(mUnk_00, 5) * 44 - 96) << 5;
                e = (func_020b2bd4(mUnk_00, 4) * 24 - 44) << 5;
                if (func_ov013_02106228(v.x, v.y, h, e, w.x, v.y, f, g) == 0) {
                    break;
                }
            }
            if (i == 10 || v.x == h) {
                mUnk_04[b]->mUnk_2e9 = 0;
                mUnk_04[b]->func_ov013_02106bc0(3);
            } else {
                s32 d = v.x - h;
                if (d < 0) {
                    d = -d;
                }
                if (d > 0x800) {
                    func_ov013_02106b24(mUnk_04[b], h, e, 32);
                    mUnk_04[b]->func_ov013_02106bc0(1);
                } else {
                    func_ov013_02106b24(mUnk_04[b], h, e, 8);
                    mUnk_04[b]->func_ov013_02106bc0(0);
                }
            }
            break;
        case 3:
            mUnk_04[b]->func_ov013_02106bc0(2);
            mUnk_04[b]->mUnk_2e9 = 0;
            break;
        case 4:
            if ((s8) mUnk_04[b]->mUnk_2e8 != 3) {
                mUnk_04[b]->mUnk_2e9 = 0;
                mUnk_04[b]->func_ov013_02106bc0(3);
            } else {
                func_ov013_02106340_inline(&v, mUnk_04[b]->vfunc_08());
                if (b == 0) {
                    j = mUnk_04[1]->mUnk_2d8;
                    k = mUnk_04[1]->mUnk_2dc;
                    func_ov013_02106340_inline(&w, mUnk_04[1]->vfunc_08());
                } else {
                    j = mUnk_04[0]->mUnk_2d8;
                    k = mUnk_04[0]->mUnk_2dc;
                    func_ov013_02106340_inline(&w, mUnk_04[0]->vfunc_08());
                }
                for (i = 0; i < 10; i++) {
                    h = (func_020b2bd4(mUnk_00, 5) * 44 - 96) << 5;
                    e = (func_020b2bd4(mUnk_00, 4) * 24 - 44) << 5;
                    if (func_ov013_02106228(v.x, v.y, h, e, w.x, v.y, j, k) == 0) {
                        break;
                    }
                }
                if (i == 10 || v.x == h) {
                    mUnk_04[b]->mUnk_2e9 = 0;
                    mUnk_04[b]->func_ov013_02106bc0(3);
                } else {
                    func_ov013_02106b24(mUnk_04[b], h, e, 32);
                    mUnk_04[b]->func_ov013_02106bc0(1);
                }
            }
            break;
        case 5:
            mUnk_04[b]->mUnk_2e9 = 0;
            mUnk_04[b]->func_ov013_02106bc0(4);
            break;
        case 6:
            func_ov013_02106340_inline(&v, mUnk_04[b]->vfunc_08());
            if (b == 0) {
                if (v.x != -0x700) {
                    func_ov013_02106b24(mUnk_04[b], -0x700, -0x400, 64);
                    mUnk_04[b]->func_ov013_02106bc0(1);
                    break;
                }
            } else {
                if (v.x != 0x700) {
                    func_ov013_02106b24(mUnk_04[b], 0x700, -0x400, 32);
                    mUnk_04[b]->func_ov013_02106bc0(1);
                    break;
                }
            }
            mUnk_04[b]->func_ov013_02106b00(0);
            mUnk_04[b]->mUnk_2e9 = 0;
            mUnk_04[b]->func_ov013_02106bc0(5);
            break;
        case 7:
            func_ov013_02106340_inline(&v, mUnk_04[b]->vfunc_08());
            if (b == 0) {
                if (v.x != -0x700) {
                    func_ov013_02106b24(mUnk_04[b], -0x700, -0x400, 32);
                    mUnk_04[b]->func_ov013_02106bc0(1);
                    break;
                }
            } else {
                if (v.x != 0x700) {
                    func_ov013_02106b24(mUnk_04[b], 0x700, -0x400, 32);
                    mUnk_04[b]->func_ov013_02106bc0(1);
                    break;
                }
            }
            mUnk_04[b]->func_ov013_02106b00(0);
            mUnk_04[b]->mUnk_2e9 = 0;
            mUnk_04[b]->func_ov013_02106bc0(6);
            break;
        case 8:
            mUnk_04[b]->func_ov013_02106b00(0);
            mUnk_04[b]->mUnk_2e9 = 0;
            mUnk_04[b]->func_ov013_02106bc0(7);
            break;
        case 9:
            mUnk_04[b]->func_ov013_02106b00(0);
            mUnk_04[b]->mUnk_2e9 = 0;
            mUnk_04[b]->func_ov013_02106bc0(8);
            break;
        case 10:
            func_ov013_02106340_inline(&v, mUnk_04[b]->vfunc_08());
            if (v.x < 0) {
                h = -0x1000;
            } else {
                h = 0x1000;
            }
            if (v.y < 0) {
                e = -0xc00;
            } else {
                e = 0xc00;
            }
            func_ov013_02106b24(mUnk_04[b], h, e, 128);
            mUnk_04[b]->func_ov013_02106bc0(1);
            break;
    }
}

s32 UnkStruct_02106a30::func_ov013_02106228(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h) {
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 m;
    s32 r;
    u32 s;
    if (c == g || d == h) {
        return 1;
    }
    if (a >= c) {
        if (a < e && a < g || c > e && c > g) {
            return 0;
        }
    } else {
        if (c < e && c < g || a > e && a > g) {
            return 0;
        }
    }
    if (b >= d) {
        if (b < f && b < h || d > f && d > h) {
            return 0;
        }
    } else {
        if (d < f && d < h || b > f && b > h) {
            return 0;
        }
    }
    i = b - d;
    j = a - c;
    k = j;
    k *= h - b;
    l = i;
    l *= a - g;
    if (k + l < 0) {
        m = 1;
    } else {
        m = 0;
    }
    j *= f - b;
    i *= a - e;
    r = j + i;
    if (r * m != 0) {
        return 1;
    }
    {
        s32 n = f - h;
        s32 o = e - g;
        s32 p = o * (d - f) + n * (e - c);
        s32 q;
        if (p < 0) {
            q = 1;
        } else {
            q = 0;
        }
        s = o * (b - f) + n * (e - a);
        if (s * q != 0) {
            return 1;
        }
        return 0;
    }
}
