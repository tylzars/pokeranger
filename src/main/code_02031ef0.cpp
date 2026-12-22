#include "main/code_02031ef0.h"
#include "main/code_020346f0.h"
#include "main/code_0203f27c.h"
#include "main/code_02041210.h"
#include "main/code_0203f000.h"
#include "main/code_02042000.h"
#include "main/code_020319dc.h"
#include "main/code_0203fe78.h"
#include "main/code_0206eb08.h"
#include "main/code_0206efd8.h"
#include "main/code_020378d0.h"
#include "main/code_0203e94c.h"
#include "main/code_0203fe8c.h"
#include "main/code_020413cc.h"
#include "main/code_02044aa0.h"
#include "main/code_0204487c.h"
#include "main/code_020a5c54.h"
#include "main/code_02027124.h"
#include "main/code_02041bf4.h"
#include "main/code_02003260.h"
#include "main/code_02041ce8.h"
#include "main/code_020415d8.h"
#include "main/code_02041624.h"
#include "main/code_02044844.h"
#include "main/code_0204198c.h"
#include "main/code_0203a91c.h"
#include "main/code_02040d7c.h"
#include "main/code_020567c4.h"
#include "main/code_02040018.h"
#include "main/code_02041000.h"
#include "main/code_02041324.h"
#include "main/code_020414fc.h"
#include "main/code_02041584.h"
#include "main/code_02041714.h"
#include "main/code_02041724.h"
#include "main/code_020426a4.h"
#include "main/code_02042d84.h"
#include "main/code_0203041c.h"
#include "main/code_0203a618.h"
#include "main/code_0203fd6c.h"
#include "main/code_020446f0.h"
#include "main/code_02044934.h"
#include "main/code_020b132c.h"
#include "code_020c1b28.h"
#include "main/code_02042e7c.h"
#include "main/code_02022808.h"

#pragma thumb on

void UnkStruct_020346f0::func_02031ef0(Vec3 *b) {
    s32 c;
    s32 d;
    Vec3 e;
    Vec3 f;
    Vec3 g;
    Vec3 h;
    Vec3 i;
    s32 j;
    s32 k;
    s32 m;
    Vec3 *q;
    e.z = 0;
    e.y = 0;
    e.x = 0;
    f.z = 0;
    f.y = 0;
    f.x = 0;
    switch (mUnk_61a) {
        case 0:
            func_020426a4();
            if (mUnk_4a0 == 0) {
                j = vfunc_76()->x - func_02044934()->x;
                k = vfunc_76()->z - func_02044934()->z;
                c = func_0204487c(func_020c1b28(j, k));
                h = *func_02044934();
                func_020b144c(&f, &h);
                if (c >= 0) {
                    m = data_020df688[(((c << 16) / 0x6488 & 0xffff) >> 4) * 2];
                } else {
                    m = -data_020df688[(((-c << 16) / 0x6488 & 0xffff) >> 4) * 2];
                }
                f.x = f.x - m * 4;
                m = c;
                if (m < 0) {
                    m = -m;
                }
                f.z = f.z - data_020df688[(((m << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * 4;
                mUnk_688 = f.x;
                mUnk_68c = f.y;
                mUnk_690 = f.z;
                func_020b1468(&g, -j, 0, -k);
                func_020b132c(&g);
                j = (u32) func_02042d84() / 10 << 12;
                if (j < 0x1000) {
                    j = 0x1000;
                }
                mUnk_6a4.x = g.x;
                mUnk_6a4.y = g.y;
                mUnk_6a4.z = g.z;
                mUnk_6a0 = j;
                mUnk_6bc = func_020414fc();
                func_020415bc();
            }
            mUnk_629 = 1;
            if (mUnk_4d8 != 0 && func_02041714() == 1) {
                func_02041724(7);
                mUnk_61a = 1;
                break;
            }
            if (mUnk_4e4 != 0) {
                func_02041724(10);
                func_02042e7c();
                mUnk_61a = 1;
            } else {
                func_02041724(5);
                func_02042e7c();
                mUnk_61a = 10;
            }
            break;
        case 1:
            if (mUnk_4a0 != 0) {
                if (func_02040868(this, &e, &c, &d) != 0) {
                    func_02041424(c);
                } else {
                    func_02041458();
                }
            }
            if (func_020020d4(mUnk_2a8, mUnk_38) != 0) {
                switch (func_02041714()) {
                    case 7:
                        if (mUnk_4e4 != 0) {
                            func_02041724(10);
                            func_02042e7c();
                        } else {
                            func_02041724(5);
                        }
                        break;
                    case 10:
                        func_02041724(5);
                        break;
                }
                if (func_02041714() == 5) {
                    mUnk_61a = 10;
                }
            }
            break;
        case 10:
            func_020a5d28(data_020f4fb8, 0x205a);
            if (mUnk_4a0 != 0) {
                if (func_02040868(this, &e, &c, &d) == 0) {
                    q = (Vec3 *) &mUnk_688;
                    i = *q;
                    func_020b144c(&e, &i);
                    j = vfunc_76()->x - e.x;
                    k = vfunc_76()->z - e.z;
                    c = func_0204487c(func_020c1b28(j, k));
                }
                func_020b144c(&f, &e);
                if (c >= 0) {
                    m = data_020df688[(((c << 16) / 0x6488 & 0xffff) >> 4) * 2];
                } else {
                    m = -data_020df688[(((-c << 16) / 0x6488 & 0xffff) >> 4) * 2];
                }
                f.x = f.x - m * 4;
                m = c;
                if (m < 0) {
                    m = -m;
                }
                f.z = f.z - data_020df688[(((m << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * 4;
                mUnk_688 = f.x;
                mUnk_68c = f.y;
                mUnk_690 = f.z;
            }
            func_0203a5d0();
            mUnk_2be = 2;
            mUnk_61a = 11;
            break;
        case 11:
            j = func_02041324();
            d = func_020411d0();
            if (d < 0x4000) {
                j = func_02041324();
                j -= func_02041378();
                j *= d;
                j = j / 0x4000;
                j += func_02041378();
                if (func_02041714() == 5 && mUnk_4e8 != 0) {
                    if (mUnk_4a0 == 0) {
                        mUnk_2be = 1;
                    } else {
                        mUnk_2be = 0;
                    }
                    func_02041724(11);
                }
            }
            if (func_0203a618(b, j) != 0) {
                if (mUnk_4a4 == 3) {
                    mUnk_61a = 12;
                } else {
                    mUnk_61a = 20;
                }
            }
            break;
        case 12:
            if (func_020020d4(mUnk_2a8, mUnk_38) != 0) {
                mUnk_61a = 20;
            }
            break;
        case 20:
            if ((s32) mUnk_682 < 0x78) {
                mUnk_682 = 0x78;
            }
            func_0203fd6c(2);
            break;
    }
}

void UnkStruct_020346f0::func_02032380(Vec3 *b) {
    s32 c;
    s32 d;
    Vec3 e;
    s32 g;
    s32 f = 0;
    Vec3 *h;
    s32 i;
    switch (mUnk_61a) {
        case 0:
            func_0203a5d0();
            func_02041584();
            mUnk_61c = 180;
            mUnk_61a = 10;
            break;
        case 10:
            g = (mUnk_4b8->mUnk_04 << 10) + 0x2000;
            if (mUnk_4a0 == 0) {
                h = func_02044934();
                mUnk_688 = h->x;
                mUnk_68c = h->y;
                mUnk_690 = h->z;
                d = func_02041210();
                if (d < g) {
                    f = 1;
                }
            } else if (func_02040868(this, &e, &c, &d) != 0) {
                mUnk_688 = e.x;
                mUnk_68c = e.y;
                mUnk_690 = e.z;
                if (d < g) {
                    f = 1;
                }
            } else {
                func_0203fd6c(2);
            }
            i = func_0203a618(b, func_02041324());
            if (mUnk_61c == 0 || i != 0 || f != 0) {
                if ((s32) mUnk_682 < 600) {
                    mUnk_682 = 600;
                }
                func_0203fd6c(6);
            }
            break;
    }
}

void UnkStruct_020346f0::func_02032480(Vec3 *b) {
    s32 c;
    s32 d;
    Vec3 e;
    Vec3 g;
    Vec3 i;
    s32 f = 0;
    Vec3 *h;
    Vec3 *q;
    s32 j;
    s32 k;
    if ((s32) mUnk_61a > 0 && (s32) mUnk_61a < 10) {
        if (mUnk_4a0 == 0) {
            func_02041490();
        } else {
            if (mUnk_669 == 0 && func_02040868(this, &e, &c, &d) != 0) {
                mUnk_688 = e.x;
                mUnk_68c = e.y;
                mUnk_690 = e.z;
            }
            func_02041458();
        }
    }
    switch (mUnk_61a) {
        case 0:
            mUnk_61e = 0;
            func_020426a4();
            func_02042e7c();
            func_0203a5d0();
            switch (mUnk_4a4) {
                case 15:
                    if (mUnk_669 != 0) {
                        func_02041584();
                        mUnk_61a = 10;
                    } else {
                        func_02041724(5);
                        mUnk_61c = 60;
                        mUnk_61a = 1;
                    }
                    break;
                case 3:
                case 5:
                case 38:
                    if (mUnk_669 != 0) {
                        func_02041724(5);
                        mUnk_61a = 10;
                    } else if (mUnk_4e4 != 0) {
                        func_02041724(10);
                        mUnk_61a = 2;
                    } else {
                        func_02041724(5);
                        mUnk_61a = 10;
                    }
                    break;
                default:
                    if (mUnk_669 != 0) {
                        func_02041584();
                        mUnk_61a = 10;
                    } else if (mUnk_4d0 != 0) {
                        func_02041724(5);
                        mUnk_61a = 3;
                    } else {
                        func_02041584();
                        mUnk_61a = 10;
                    }
                    break;
            }
            break;
        case 1:
            if (mUnk_61c == 0) {
                func_02041584();
                mUnk_61a = 10;
            }
            break;
        case 2:
            if (func_020020d4(mUnk_2a8, mUnk_38) != 0) {
                func_02041724(5);
                mUnk_61a = 10;
            }
            break;
        case 3:
            if (func_020020d4(mUnk_2a8, mUnk_38) != 0) {
                func_02041584();
                mUnk_61a = 10;
            }
            break;
        case 10:
            j = mUnk_710;
            if (j != 0) {
                mUnk_61c = j;
            } else {
                mUnk_61c = 180;
            }
            mUnk_61a = 11;
        case 11:
            if (mUnk_4a0 == 0) {
                h = func_02044934();
                mUnk_688 = h->x;
                mUnk_68c = h->y;
                mUnk_690 = h->z;
                d = func_02041210();
                if (mUnk_66b == 0) {
                    g = *vfunc_76();
                    if (func_02041110(&g) == 0) {
                        f = 1;
                    }
                    q = (Vec3 *) &mUnk_688;
                    i = *q;
                    if (func_02041110(&i) == 0) {
                        f = 1;
                    }
                }
            } else if (mUnk_669 == 0 && func_02040868(this, &e, &c, &d) != 0) {
                mUnk_688 = e.x;
                mUnk_68c = e.y;
                mUnk_690 = e.z;
            } else {
                d = func_020411d0();
            }
            k = func_0203a618(b, func_02041324());
            mUnk_61e++;
            if (mUnk_669 != 0) {
                j = (mUnk_61e >> 5) << 9;
                j = j + (vfunc_79() + 0x2000);
                if (d < j) {
                    func_0203fd6c(8);
                    break;
                }
            }
            if (mUnk_61c == 0 || k != 0 || f != 0) {
                if (k != 0) {
                    if ((s32) mUnk_682 < 120) {
                        mUnk_682 = 120;
                    }
                }
                if (mUnk_669 != 0) {
                    func_0203fd6c(8);
                } else if (mUnk_4e8 != 0) {
                    func_02041724(11);
                    mUnk_61a = 100;
                } else {
                    func_0203fd6c((u16) func_0203fc7c());
                }
            }
            break;
        case 100:
            if (func_020020d4(mUnk_2a8, mUnk_38) != 0) {
                func_0203fd6c((u16) func_0203fc7c());
            }
            break;
    }
    if ((s32) mUnk_61a < 100) {
        if (mUnk_4a4 == 3 || mUnk_4a4 == 38) {
            if ((mUnk_620 & 0x1f) == 0) {
                func_02042654();
            }
        }
    }
}

void UnkStruct_020346f0::func_02032854(Vec3 *b) {
    Vec3 f;
    Vec3 e;
    s32 g;
    switch (mUnk_61a) {
        case 0:
            func_0203fe78();
            func_02041584();
            mUnk_2b6 = 2;
            mUnk_61e = mUnk_710;
            mUnk_61c = 0;
            mUnk_61a = 1;
            break;
        case 1:
        case 10:
            if (mUnk_61c == 0) {
                s32 h = func_020415d8();
                mUnk_61c = 30;
                if (h == 0) {
                    g = 3;
                } else {
                    g = 0;
                }
                func_02041624(g);
                mUnk_6bc = func_02044844(g);
            }
            if ((mUnk_620 & 0x1f) == 0) {
                func_020425e0();
            }
            if ((s32) mUnk_61a >= 10) {
                if (mUnk_61e != 0) {
                    mUnk_61e--;
                    if (mUnk_61e == 0) {
                        mUnk_6c8 = 0;
                        func_0204198c(0);
                        if (vfunc_76()->y > 0) {
                            mUnk_61a = 20;
                        } else {
                            func_0203fd6c(2);
                        }
                    }
                }
            }
            g = vfunc_7();
            if (g != 28 && g != 29) {
                if (vfunc_76()->y < 0x2800) {
                    b->y = b->y + 0x800;
                }
            }
            Unk02040018F c = func_020567c4(&mUnk_2f8, vfunc_76());
            if (c.mUnk_00 < 32 || c.mUnk_00 > 224 || c.mUnk_04 < 52 || c.mUnk_04 > 160) {
                func_02040d7c(&e, this);
                f = e;
                func_0203a91c(b, 1000, func_020414c8(&f));
            }
            break;
        case 20:
            mUnk_6c8 += mUnk_604;
            b->y = mUnk_6c8;
            if (b->y + vfunc_76()->y < 0) {
                b->y = -vfunc_76()->y;
                func_0203fd6c(2);
            }
            break;
    }
}

void UnkStruct_020346f0::func_02032a30(Vec3 *b) {
    s32 c;
    func_0203a99c(b);
    c = mUnk_3f4;
    switch (mUnk_61a) {
        case 0:
            func_0203fe78();
            func_020426f4();
            if (c == 1) {
                c = 0;
            }
            if (c == 2) {
                c = 3;
            }
            func_02041624(c);
            func_02041724(0);
            mUnk_61c = 60;
            mUnk_61a = 1;
            break;
        case 1:
            if (mUnk_61c == 0) {
                func_0203fd6c(2);
            }
            break;
    }
    if ((mUnk_620 & 0xf) == 0) {
        func_02041624(c == 0 ? 3 : 0);
    }
}

void UnkStruct_020346f0::func_02032ac4(Vec3 *b) {
    u32 c;
    func_0203a99c(b);
    switch (mUnk_61a) {
        case 0:
            func_0203fe78();
            func_02041724(0);
            mUnk_61c = 15;
            mUnk_61a = 1;
            break;
        case 1:
            if (mUnk_61c == 0) {
                mUnk_61c = 60;
                mUnk_61a = 2;
            } else {
                b->x = mUnk_6b0.x;
                b->z = mUnk_6b0.z;
            }
            break;
        case 2:
            if (mUnk_61c == 0) {
                func_0203fd6c(2);
            }
            break;
    }
    c = mUnk_3f4;
    if ((mUnk_620 & 1) == 0) {
        c++;
        if (c >= 4) {
            c = 0;
        }
    }
    func_02041624(c);
}

void UnkStruct_020346f0::func_02032b6c(Vec3 *b) {
    func_0203a99c(b);
    switch (mUnk_61a) {
        case 0:
            func_0203fe78();
            func_02041724(0);
            mUnk_61c = mUnk_710;
            mUnk_61a = 1;
            mUnk_6c8 = 0;
            mUnk_6cc = mUnk_604;
            break;
        case 1:
            if (mUnk_61c == 0) {
                func_0203fd6c(2);
            }
            break;
    }
    if (vfunc_7() != 82 && (s32) mUnk_61c >= 8 && (mUnk_620 & 7) == 0) {
        b->y += 0x800;
    }
    if ((mUnk_620 & 0x1f) == 0) {
        func_02041ce8();
    }
}

void UnkStruct_020346f0::func_02032c20(Vec3 *b) {
    u32 c;
    s32 d;
    func_0203a99c(b);
    c = mUnk_3f4;
    switch (mUnk_61a) {
        case 0:
            func_0203fe78();
            func_02041724(0);
            mUnk_61c = 3;
            mUnk_61a = 1;
        case 1:
            func_020b1434(b, &mUnk_6b0);
            if (mUnk_61c == 0) {
                mUnk_6c0 = func_02044aa0(0x3244);
                mUnk_61c = 120;
                mUnk_61a = 2;
            }
            if ((mUnk_61c & 1) == 0) {
                c++;
                if (c >= 4) {
                    c = 0;
                }
            }
            func_02041624(c);
            return;
        case 2:
            if ((mUnk_61c & 3) == 0) {
                c++;
                if (c >= 4) {
                    c = 0;
                }
            }
            func_02041624(c);
            if (mUnk_61c == 0) {
                func_0203fd6c(2);
                return;
            }
            mUnk_6c0 += 0x1ac;
            mUnk_6c0 = func_0204487c(mUnk_6c0);
            if (mUnk_6c0 >= 0) {
                d = data_020df688[(((mUnk_6c0 << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                d = -data_020df688[(((-mUnk_6c0 << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            b->x += d >> 5;
            d = mUnk_6c0;
            if (d < 0) {
                d = -d;
            }
            b->z += data_020df688[(((d << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] >> 5;
            return;
    }
}

void UnkStruct_020346f0::func_02032d78(Vec3 *b) {
    Vec3 *c;
    UnkStruct_020f44bc_2 *d;
    func_0203a99c(b);
    switch (mUnk_61a) {
        case 0:
            func_0203fe78();
            func_02041bf4(1);
            mUnk_2b7 |= 1;
            mUnk_61c = mUnk_710;
            mUnk_61a = 1;
            break;
        case 1:
            if (mUnk_61c == 0) {
                if (func_020a5c54(data_020f4fb8) != 0) {
                    func_020a5d28(data_020f4fb8, 0x2049);
                }
                c = vfunc_80();
                d = data_020f44bc->mUnk_6f2c;
                if (d != 0 && d->mUnk_19e8 != 0) {
                    func_02027124(d->mUnk_19e8, c);
                }
                mUnk_2b7 &= ~1;
                func_02041bf4(0);
                mUnk_676 = 60;
                func_02041724(0);
                func_0203fd6c(2);
            }
            break;
    }
}

void UnkStruct_020346f0::func_02032e50(Vec3 *b) {
    u32 c = mUnk_3f4;
    Vec3 d;
    Vec3 e;
    Vec3 g;
    d.x = mUnk_6b0.x;
    d.y = mUnk_6b0.y;
    d.z = mUnk_6b0.z;
    g = d;
    e = *func_020b13b4(&g, 0xf31);
    func_020b144c(&d, &e);
    func_020b144c(&mUnk_6b0, &d);
    func_020b1434(b, &d);
    switch (mUnk_61a) {
        case 0:
            func_0203fe78();
            func_02041724(0);
            mUnk_61c = mUnk_710 / 2;
            if (func_02040ddc() != 0) {
                mUnk_61a = 10;
                break;
            }
            mUnk_6c8 = 0x200;
            mUnk_6cc = func_020413e4(this, 0x800);
            func_020a5d28(data_020f4fb8, 0x204f);
            mUnk_61a = 1;
            break;
        case 1:
            b->y = b->y + mUnk_6c8;
            if (mUnk_61c == 0) {
                mUnk_6cc = func_020413e4(this, 0x800);
                mUnk_61a = 2;
            }
            if ((mUnk_620 & 3) == 0) {
                c++;
                if (c >= 4) {
                    c = 0;
                }
            }
            break;
        case 2:
            if (mUnk_6c8 < 0) {
                mUnk_6cc = func_020413e4(this, 75);
                mUnk_61a = 3;
            }
        case 3:
            if (vfunc_76()->y > 0) {
                func_0203a99c(b);
            } else {
                mUnk_61c = 30;
                mUnk_61a = 100;
            }
            if ((mUnk_620 & 0xf) == 0) {
                c++;
                if (c >= 4) {
                    c = 0;
                }
            }
            break;
        case 10:
            if (mUnk_61c == 0) {
                mUnk_61c = 30;
                mUnk_61a = 100;
            }
            if ((mUnk_620 & 3) == 0) {
                c++;
                if (c >= 4) {
                    c = 0;
                }
            }
            break;
        case 100:
            if (mUnk_61c == 0) {
                func_0203fd6c(2);
            }
            break;
    }
    func_02041624(c);
    mUnk_6bc = func_02044844(c);
    mUnk_62b = (mUnk_620 & 3) == 0 ? 1 : 0;
}

void UnkStruct_020346f0::func_0203306c(Vec3 *b) {
    Vec3 f;
    switch (mUnk_61a) {
        case 0:
            func_0203fe78();
            func_02041724(0);
            mUnk_61c = 20;
            mUnk_718 = 0;
            Unk0204204cA t = func_02042244(0);
            mUnk_56c = t;
            func_0206eb08(&mUnk_56c, mUnk_714);
            mUnk_61a = 1;
            break;
        case 1:
            if (mUnk_61c == 0) {
                Unk0204204cA t = func_02042244(1);
                mUnk_56c = t;
                func_0206eb08(&mUnk_56c, mUnk_714);
                mUnk_61c = mUnk_710;
                mUnk_61a = 2;
            }
            break;
        case 2:
            if (mUnk_61c != 0) {
                if (func_02040ddc() == 0) {
                    b->y += data_020df688[((mUnk_718 & 0xffff) >> 4) * 2] / 32;
                    mUnk_718 += 0x222;
                    if (b->y < 0) {
                        if (b->y + vfunc_76()->y < 0) {
                            b->y = 0;
                        }
                    }
                    if (b->y > 0) {
                        if (b->y + vfunc_76()->y > 0x1000) {
                            b->y = 0;
                        }
                    }
                }
                func_020b1468(&f, 0, mUnk_3ac, 1);
                if (func_0206efd8(&mUnk_56c) != 0) {
                    func_0206eb78(&mUnk_56c, &f);
                }
            } else {
                func_0203e94c();
                Unk0204204cA t = func_02042244(2);
                mUnk_56c = t;
                func_0206eb08(&mUnk_56c, mUnk_714);
                mUnk_61c = 20;
                mUnk_61a = 3;
            }
            break;
        case 3:
            if (mUnk_61c == 0) {
                func_0203fe8c();
                mUnk_61a = 4;
            }
            break;
        case 4:
            func_0203a99c(b);
            if (vfunc_76()->y <= 0) {
                func_0203fd6c(2);
            }
            break;
    }
}

void UnkStruct_020346f0::func_02033244(Vec3 *b) {
    if (mUnk_61a == 0) {
        func_0203fe78();
        func_02041724(0);
        func_0203a99c(b);
        if ((mUnk_4a8 & 2) == 0) {
            func_0203fd6c(2);
        }
    }
}

void UnkStruct_020346f0::func_02033288(Vec3 *b) {
    func_0203fe78();
}

void UnkStruct_020346f0::func_02033290(Vec3 *b) {
    s32 c;
    func_0203a99c(b);
    switch (mUnk_61a) {
        case 0:
            mUnk_6cc = mUnk_604;
            func_0203fe78();
            func_02041584();
            mUnk_2b6 = 2;
            mUnk_61e = mUnk_710;
            mUnk_61c = 0;
            mUnk_61a = 1;
            break;
        case 1:
            if (mUnk_61c == 0) {
                s32 d = func_020415d8();
                mUnk_61c = 30;
                if (d == 0) {
                    c = 3;
                } else {
                    c = 0;
                }
                func_02041624(c);
                mUnk_6bc = func_02044844(c);
            }
            if ((mUnk_620 & 0x1f) == 0) {
                func_020425e0();
            }
            if (mUnk_61e != 0) {
                mUnk_61e--;
                if (mUnk_61e == 0) {
                    func_0204198c(0);
                    func_02041724(0);
                    func_0203fd6c(2);
                }
            }
            break;
    }
}
