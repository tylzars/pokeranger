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
#include "main/code_020a5d28.h"
#include "main/code_020b132c.h"
#include "code_020c1b28.h"
#include "main/code_02042e7c.h"
#include "main/code_02022808.h"

#pragma thumb on

void func_02031ef0(UnkStruct_020346f0 *a, Vec3 *b) {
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
    switch (a->mUnk_61a) {
        case 0:
            func_020426a4(a);
            if (a->mUnk_4a0 == 0) {
                j = a->vfunc_76()->x - func_02044934()->x;
                k = a->vfunc_76()->z - func_02044934()->z;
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
                a->mUnk_688 = f.x;
                a->mUnk_68c = f.y;
                a->mUnk_690 = f.z;
                func_020b1468(&g, -j, 0, -k);
                func_020b132c(&g);
                j = (u32) func_02042d84(a) / 10 << 12;
                if (j < 0x1000) {
                    j = 0x1000;
                }
                a->mUnk_6a4.x = g.x;
                a->mUnk_6a4.y = g.y;
                a->mUnk_6a4.z = g.z;
                a->mUnk_6a0 = j;
                a->mUnk_6bc = func_020414fc(a);
                func_020415bc(a);
            }
            a->mUnk_629 = 1;
            if (a->mUnk_4d8 != 0 && func_02041714(a) == 1) {
                func_02041724(a, 7);
                a->mUnk_61a = 1;
                break;
            }
            if (a->mUnk_4e4 != 0) {
                func_02041724(a, 10);
                func_02042e7c(a);
                a->mUnk_61a = 1;
            } else {
                func_02041724(a, 5);
                func_02042e7c(a);
                a->mUnk_61a = 10;
            }
            break;
        case 1:
            if (a->mUnk_4a0 != 0) {
                if (func_02040868(a, &e, &c, &d) != 0) {
                    func_02041424(a, c);
                } else {
                    func_02041458(a);
                }
            }
            if (func_020020d4(a->mUnk_2a8, a->mUnk_38) != 0) {
                switch (func_02041714(a)) {
                    case 7:
                        if (a->mUnk_4e4 != 0) {
                            func_02041724(a, 10);
                            func_02042e7c(a);
                        } else {
                            func_02041724(a, 5);
                        }
                        break;
                    case 10:
                        func_02041724(a, 5);
                        break;
                }
                if (func_02041714(a) == 5) {
                    a->mUnk_61a = 10;
                }
            }
            break;
        case 10:
            func_020a5d28(data_020f4fb8, 0x205a);
            if (a->mUnk_4a0 != 0) {
                if (func_02040868(a, &e, &c, &d) == 0) {
                    q = (Vec3 *) &a->mUnk_688;
                    i = *q;
                    func_020b144c(&e, &i);
                    j = a->vfunc_76()->x - e.x;
                    k = a->vfunc_76()->z - e.z;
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
                a->mUnk_688 = f.x;
                a->mUnk_68c = f.y;
                a->mUnk_690 = f.z;
            }
            func_0203a5d0(a);
            a->mUnk_2be = 2;
            a->mUnk_61a = 11;
            break;
        case 11:
            j = func_02041324(a);
            d = func_020411d0(a);
            if (d < 0x4000) {
                j = func_02041324(a);
                j -= func_02041378(a);
                j *= d;
                j = j / 0x4000;
                j += func_02041378(a);
                if (func_02041714(a) == 5 && a->mUnk_4e8 != 0) {
                    if (a->mUnk_4a0 == 0) {
                        a->mUnk_2be = 1;
                    } else {
                        a->mUnk_2be = 0;
                    }
                    func_02041724(a, 11);
                }
            }
            if (func_0203a618(a, b, j) != 0) {
                if (a->mUnk_4a4 == 3) {
                    a->mUnk_61a = 12;
                } else {
                    a->mUnk_61a = 20;
                }
            }
            break;
        case 12:
            if (func_020020d4(a->mUnk_2a8, a->mUnk_38) != 0) {
                a->mUnk_61a = 20;
            }
            break;
        case 20:
            if ((s32) a->mUnk_682 < 0x78) {
                a->mUnk_682 = 0x78;
            }
            func_0203fd6c(a, 2);
            break;
    }
}

void func_02032380(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 c;
    s32 d;
    Vec3 e;
    s32 g;
    s32 f = 0;
    Vec3 *h;
    s32 i;
    switch (a->mUnk_61a) {
        case 0:
            func_0203a5d0(a);
            func_02041584(a);
            a->mUnk_61c = 180;
            a->mUnk_61a = 10;
            break;
        case 10:
            g = (a->mUnk_4b8->mUnk_04 << 10) + 0x2000;
            if (a->mUnk_4a0 == 0) {
                h = func_02044934();
                a->mUnk_688 = h->x;
                a->mUnk_68c = h->y;
                a->mUnk_690 = h->z;
                d = func_02041210(a);
                if (d < g) {
                    f = 1;
                }
            } else if (func_02040868(a, &e, &c, &d) != 0) {
                a->mUnk_688 = e.x;
                a->mUnk_68c = e.y;
                a->mUnk_690 = e.z;
                if (d < g) {
                    f = 1;
                }
            } else {
                func_0203fd6c(a, 2);
            }
            i = func_0203a618(a, b, func_02041324(a));
            if (a->mUnk_61c == 0 || i != 0 || f != 0) {
                if ((s32) a->mUnk_682 < 600) {
                    a->mUnk_682 = 600;
                }
                func_0203fd6c(a, 6);
            }
            break;
    }
}

void func_02032480(UnkStruct_020346f0 *a, Vec3 *b) {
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
    if ((s32) a->mUnk_61a > 0 && (s32) a->mUnk_61a < 10) {
        if (a->mUnk_4a0 == 0) {
            func_02041490(a);
        } else {
            if (a->mUnk_669 == 0 && func_02040868(a, &e, &c, &d) != 0) {
                a->mUnk_688 = e.x;
                a->mUnk_68c = e.y;
                a->mUnk_690 = e.z;
            }
            func_02041458(a);
        }
    }
    switch (a->mUnk_61a) {
        case 0:
            a->mUnk_61e = 0;
            func_020426a4(a);
            func_02042e7c(a);
            func_0203a5d0(a);
            switch (a->mUnk_4a4) {
                case 15:
                    if (a->mUnk_669 != 0) {
                        func_02041584(a);
                        a->mUnk_61a = 10;
                    } else {
                        func_02041724(a, 5);
                        a->mUnk_61c = 60;
                        a->mUnk_61a = 1;
                    }
                    break;
                case 3:
                case 5:
                case 38:
                    if (a->mUnk_669 != 0) {
                        func_02041724(a, 5);
                        a->mUnk_61a = 10;
                    } else if (a->mUnk_4e4 != 0) {
                        func_02041724(a, 10);
                        a->mUnk_61a = 2;
                    } else {
                        func_02041724(a, 5);
                        a->mUnk_61a = 10;
                    }
                    break;
                default:
                    if (a->mUnk_669 != 0) {
                        func_02041584(a);
                        a->mUnk_61a = 10;
                    } else if (a->mUnk_4d0 != 0) {
                        func_02041724(a, 5);
                        a->mUnk_61a = 3;
                    } else {
                        func_02041584(a);
                        a->mUnk_61a = 10;
                    }
                    break;
            }
            break;
        case 1:
            if (a->mUnk_61c == 0) {
                func_02041584(a);
                a->mUnk_61a = 10;
            }
            break;
        case 2:
            if (func_020020d4(a->mUnk_2a8, a->mUnk_38) != 0) {
                func_02041724(a, 5);
                a->mUnk_61a = 10;
            }
            break;
        case 3:
            if (func_020020d4(a->mUnk_2a8, a->mUnk_38) != 0) {
                func_02041584(a);
                a->mUnk_61a = 10;
            }
            break;
        case 10:
            j = a->mUnk_710;
            if (j != 0) {
                a->mUnk_61c = j;
            } else {
                a->mUnk_61c = 180;
            }
            a->mUnk_61a = 11;
        case 11:
            if (a->mUnk_4a0 == 0) {
                h = func_02044934();
                a->mUnk_688 = h->x;
                a->mUnk_68c = h->y;
                a->mUnk_690 = h->z;
                d = func_02041210(a);
                if (a->mUnk_66b == 0) {
                    g = *a->vfunc_76();
                    if (func_02041110(a, &g) == 0) {
                        f = 1;
                    }
                    q = (Vec3 *) &a->mUnk_688;
                    i = *q;
                    if (func_02041110(a, &i) == 0) {
                        f = 1;
                    }
                }
            } else if (a->mUnk_669 == 0 && func_02040868(a, &e, &c, &d) != 0) {
                a->mUnk_688 = e.x;
                a->mUnk_68c = e.y;
                a->mUnk_690 = e.z;
            } else {
                d = func_020411d0(a);
            }
            k = func_0203a618(a, b, func_02041324(a));
            a->mUnk_61e++;
            if (a->mUnk_669 != 0) {
                j = (a->mUnk_61e >> 5) << 9;
                j = j + (a->vfunc_79() + 0x2000);
                if (d < j) {
                    func_0203fd6c(a, 8);
                    break;
                }
            }
            if (a->mUnk_61c == 0 || k != 0 || f != 0) {
                if (k != 0) {
                    if ((s32) a->mUnk_682 < 120) {
                        a->mUnk_682 = 120;
                    }
                }
                if (a->mUnk_669 != 0) {
                    func_0203fd6c(a, 8);
                } else if (a->mUnk_4e8 != 0) {
                    func_02041724(a, 11);
                    a->mUnk_61a = 100;
                } else {
                    func_0203fd6c(a, (u16) func_0203fc7c(a));
                }
            }
            break;
        case 100:
            if (func_020020d4(a->mUnk_2a8, a->mUnk_38) != 0) {
                func_0203fd6c(a, (u16) func_0203fc7c(a));
            }
            break;
    }
    if ((s32) a->mUnk_61a < 100) {
        if (a->mUnk_4a4 == 3 || a->mUnk_4a4 == 38) {
            if ((a->mUnk_620 & 0x1f) == 0) {
                func_02042654(a);
            }
        }
    }
}

void func_02032854(UnkStruct_020346f0 *a, Vec3 *b) {
    Vec3 f;
    Vec3 e;
    s32 g;
    switch (a->mUnk_61a) {
        case 0:
            func_0203fe78(a);
            func_02041584(a);
            a->mUnk_2b6 = 2;
            a->mUnk_61e = a->mUnk_710;
            a->mUnk_61c = 0;
            a->mUnk_61a = 1;
            break;
        case 1:
        case 10:
            if (a->mUnk_61c == 0) {
                s32 h = func_020415d8(a);
                a->mUnk_61c = 30;
                if (h == 0) {
                    g = 3;
                } else {
                    g = 0;
                }
                func_02041624(a, g);
                a->mUnk_6bc = func_02044844(g);
            }
            if ((a->mUnk_620 & 0x1f) == 0) {
                func_020425e0(a);
            }
            if ((s32) a->mUnk_61a >= 10) {
                if (a->mUnk_61e != 0) {
                    a->mUnk_61e--;
                    if (a->mUnk_61e == 0) {
                        a->mUnk_6c8 = 0;
                        func_0204198c(a, 0);
                        if (a->vfunc_76()->y > 0) {
                            a->mUnk_61a = 20;
                        } else {
                            func_0203fd6c(a, 2);
                        }
                    }
                }
            }
            g = a->vfunc_7();
            if (g != 28 && g != 29) {
                if (a->vfunc_76()->y < 0x2800) {
                    b->y = b->y + 0x800;
                }
            }
            Unk02040018F c = func_020567c4(&a->mUnk_2f8, a->vfunc_76());
            if (c.mUnk_00 < 32 || c.mUnk_00 > 224 || c.mUnk_04 < 52 || c.mUnk_04 > 160) {
                func_02040d7c(&e, a);
                f = e;
                func_0203a91c(a, b, 1000, func_020414c8(a, &f));
            }
            break;
        case 20:
            a->mUnk_6c8 += a->mUnk_604;
            b->y = a->mUnk_6c8;
            if (b->y + a->vfunc_76()->y < 0) {
                b->y = -a->vfunc_76()->y;
                func_0203fd6c(a, 2);
            }
            break;
    }
}

void func_02032a30(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 c;
    func_0203a99c(a, b);
    c = a->mUnk_3f4;
    switch (a->mUnk_61a) {
        case 0:
            func_0203fe78(a);
            func_020426f4(a);
            if (c == 1) {
                c = 0;
            }
            if (c == 2) {
                c = 3;
            }
            func_02041624(a, c);
            func_02041724(a, 0);
            a->mUnk_61c = 60;
            a->mUnk_61a = 1;
            break;
        case 1:
            if (a->mUnk_61c == 0) {
                func_0203fd6c(a, 2);
            }
            break;
    }
    if ((a->mUnk_620 & 0xf) == 0) {
        func_02041624(a, c == 0 ? 3 : 0);
    }
}

void func_02032ac4(UnkStruct_020346f0 *a, Vec3 *b) {
    u32 c;
    func_0203a99c(a, b);
    switch (a->mUnk_61a) {
        case 0:
            func_0203fe78(a);
            func_02041724(a, 0);
            a->mUnk_61c = 15;
            a->mUnk_61a = 1;
            break;
        case 1:
            if (a->mUnk_61c == 0) {
                a->mUnk_61c = 60;
                a->mUnk_61a = 2;
            } else {
                b->x = a->mUnk_6b0.x;
                b->z = a->mUnk_6b0.z;
            }
            break;
        case 2:
            if (a->mUnk_61c == 0) {
                func_0203fd6c(a, 2);
            }
            break;
    }
    c = a->mUnk_3f4;
    if ((a->mUnk_620 & 1) == 0) {
        c++;
        if (c >= 4) {
            c = 0;
        }
    }
    func_02041624(a, c);
}

void func_02032b6c(UnkStruct_020346f0 *a, Vec3 *b) {
    func_0203a99c(a, b);
    switch (a->mUnk_61a) {
        case 0:
            func_0203fe78(a);
            func_02041724(a, 0);
            a->mUnk_61c = a->mUnk_710;
            a->mUnk_61a = 1;
            a->mUnk_6c8 = 0;
            a->mUnk_6cc = a->mUnk_604;
            break;
        case 1:
            if (a->mUnk_61c == 0) {
                func_0203fd6c(a, 2);
            }
            break;
    }
    if (a->vfunc_7() != 82 && (s32) a->mUnk_61c >= 8 && (a->mUnk_620 & 7) == 0) {
        b->y += 0x800;
    }
    if ((a->mUnk_620 & 0x1f) == 0) {
        func_02041ce8(a);
    }
}

void func_02032c20(UnkStruct_020346f0 *a, Vec3 *b) {
    u32 c;
    s32 d;
    func_0203a99c(a, b);
    c = a->mUnk_3f4;
    switch (a->mUnk_61a) {
        case 0:
            func_0203fe78(a);
            func_02041724(a, 0);
            a->mUnk_61c = 3;
            a->mUnk_61a = 1;
        case 1:
            func_020b1434(b, &a->mUnk_6b0);
            if (a->mUnk_61c == 0) {
                a->mUnk_6c0 = func_02044aa0(0x3244);
                a->mUnk_61c = 120;
                a->mUnk_61a = 2;
            }
            if ((a->mUnk_61c & 1) == 0) {
                c++;
                if (c >= 4) {
                    c = 0;
                }
            }
            func_02041624(a, c);
            return;
        case 2:
            if ((a->mUnk_61c & 3) == 0) {
                c++;
                if (c >= 4) {
                    c = 0;
                }
            }
            func_02041624(a, c);
            if (a->mUnk_61c == 0) {
                func_0203fd6c(a, 2);
                return;
            }
            a->mUnk_6c0 += 0x1ac;
            a->mUnk_6c0 = func_0204487c(a->mUnk_6c0);
            if (a->mUnk_6c0 >= 0) {
                d = data_020df688[(((a->mUnk_6c0 << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                d = -data_020df688[(((-a->mUnk_6c0 << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            b->x += d >> 5;
            d = a->mUnk_6c0;
            if (d < 0) {
                d = -d;
            }
            b->z += data_020df688[(((d << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] >> 5;
            return;
    }
}

void func_02032d78(UnkStruct_020346f0 *a, Vec3 *b) {
    Vec3 *c;
    UnkStruct_020f44bc_2 *d;
    func_0203a99c(a, b);
    switch (a->mUnk_61a) {
        case 0:
            func_0203fe78(a);
            func_02041bf4(a, 1);
            a->mUnk_2b7 |= 1;
            a->mUnk_61c = a->mUnk_710;
            a->mUnk_61a = 1;
            break;
        case 1:
            if (a->mUnk_61c == 0) {
                if (func_020a5c54(data_020f4fb8) != 0) {
                    func_020a5d28(data_020f4fb8, 0x2049);
                }
                c = a->vfunc_80();
                d = data_020f44bc->mUnk_6f2c;
                if (d != 0 && d->mUnk_19e8 != 0) {
                    func_02027124(d->mUnk_19e8, c);
                }
                a->mUnk_2b7 &= ~1;
                func_02041bf4(a, 0);
                a->mUnk_676 = 60;
                func_02041724(a, 0);
                func_0203fd6c(a, 2);
            }
            break;
    }
}

void func_02032e50(UnkStruct_020346f0 *a, Vec3 *b) {
    u32 c = a->mUnk_3f4;
    Vec3 d;
    Vec3 e;
    Vec3 g;
    d.x = a->mUnk_6b0.x;
    d.y = a->mUnk_6b0.y;
    d.z = a->mUnk_6b0.z;
    g = d;
    e = *func_020b13b4(&g, 0xf31);
    func_020b144c(&d, &e);
    func_020b144c(&a->mUnk_6b0, &d);
    func_020b1434(b, &d);
    switch (a->mUnk_61a) {
        case 0:
            func_0203fe78(a);
            func_02041724(a, 0);
            a->mUnk_61c = a->mUnk_710 / 2;
            if (func_02040ddc(a) != 0) {
                a->mUnk_61a = 10;
                break;
            }
            a->mUnk_6c8 = 0x200;
            a->mUnk_6cc = func_020413e4(a, 0x800);
            func_020a5d28(data_020f4fb8, 0x204f);
            a->mUnk_61a = 1;
            break;
        case 1:
            b->y = b->y + a->mUnk_6c8;
            if (a->mUnk_61c == 0) {
                a->mUnk_6cc = func_020413e4(a, 0x800);
                a->mUnk_61a = 2;
            }
            if ((a->mUnk_620 & 3) == 0) {
                c++;
                if (c >= 4) {
                    c = 0;
                }
            }
            break;
        case 2:
            if (a->mUnk_6c8 < 0) {
                a->mUnk_6cc = func_020413e4(a, 75);
                a->mUnk_61a = 3;
            }
        case 3:
            if (a->vfunc_76()->y > 0) {
                func_0203a99c(a, b);
            } else {
                a->mUnk_61c = 30;
                a->mUnk_61a = 100;
            }
            if ((a->mUnk_620 & 0xf) == 0) {
                c++;
                if (c >= 4) {
                    c = 0;
                }
            }
            break;
        case 10:
            if (a->mUnk_61c == 0) {
                a->mUnk_61c = 30;
                a->mUnk_61a = 100;
            }
            if ((a->mUnk_620 & 3) == 0) {
                c++;
                if (c >= 4) {
                    c = 0;
                }
            }
            break;
        case 100:
            if (a->mUnk_61c == 0) {
                func_0203fd6c(a, 2);
            }
            break;
    }
    func_02041624(a, c);
    a->mUnk_6bc = func_02044844(c);
    a->mUnk_62b = (a->mUnk_620 & 3) == 0 ? 1 : 0;
}

void func_0203306c(UnkStruct_020346f0 *a, Vec3 *b) {
    Vec3 f;
    switch (a->mUnk_61a) {
        case 0:
            func_0203fe78(a);
            func_02041724(a, 0);
            a->mUnk_61c = 20;
            a->mUnk_718 = 0;
            Unk0204204cA t = func_02042244(a, 0);
            a->mUnk_56c = t;
            func_0206eb08(&a->mUnk_56c, a->mUnk_714);
            a->mUnk_61a = 1;
            break;
        case 1:
            if (a->mUnk_61c == 0) {
                Unk0204204cA t = func_02042244(a, 1);
                a->mUnk_56c = t;
                func_0206eb08(&a->mUnk_56c, a->mUnk_714);
                a->mUnk_61c = a->mUnk_710;
                a->mUnk_61a = 2;
            }
            break;
        case 2:
            if (a->mUnk_61c != 0) {
                if (func_02040ddc(a) == 0) {
                    b->y += data_020df688[((a->mUnk_718 & 0xffff) >> 4) * 2] / 32;
                    a->mUnk_718 += 0x222;
                    if (b->y < 0) {
                        if (b->y + a->vfunc_76()->y < 0) {
                            b->y = 0;
                        }
                    }
                    if (b->y > 0) {
                        if (b->y + a->vfunc_76()->y > 0x1000) {
                            b->y = 0;
                        }
                    }
                }
                func_020b1468(&f, 0, a->mUnk_3ac, 1);
                if (func_0206efd8(&a->mUnk_56c) != 0) {
                    func_0206eb78(&a->mUnk_56c, &f);
                }
            } else {
                func_0203e94c(a);
                Unk0204204cA t = func_02042244(a, 2);
                a->mUnk_56c = t;
                func_0206eb08(&a->mUnk_56c, a->mUnk_714);
                a->mUnk_61c = 20;
                a->mUnk_61a = 3;
            }
            break;
        case 3:
            if (a->mUnk_61c == 0) {
                func_0203fe8c(a);
                a->mUnk_61a = 4;
            }
            break;
        case 4:
            func_0203a99c(a, b);
            if (a->vfunc_76()->y <= 0) {
                func_0203fd6c(a, 2);
            }
            break;
    }
}

void func_02033244(UnkStruct_020346f0 *a, Vec3 *b) {
    if (a->mUnk_61a == 0) {
        func_0203fe78(a);
        func_02041724(a, 0);
        func_0203a99c(a, b);
        if ((a->mUnk_4a8 & 2) == 0) {
            func_0203fd6c(a, 2);
        }
    }
}

void func_02033288(UnkStruct_020346f0 *a, Vec3 *b) {
    func_0203fe78(a);
}

void func_02033290(UnkStruct_020346f0 *a, Vec3 *b) {
    s32 c;
    func_0203a99c(a, b);
    switch (a->mUnk_61a) {
        case 0:
            a->mUnk_6cc = a->mUnk_604;
            func_0203fe78(a);
            func_02041584(a);
            a->mUnk_2b6 = 2;
            a->mUnk_61e = a->mUnk_710;
            a->mUnk_61c = 0;
            a->mUnk_61a = 1;
            break;
        case 1:
            if (a->mUnk_61c == 0) {
                s32 d = func_020415d8(a);
                a->mUnk_61c = 30;
                if (d == 0) {
                    c = 3;
                } else {
                    c = 0;
                }
                func_02041624(a, c);
                a->mUnk_6bc = func_02044844(c);
            }
            if ((a->mUnk_620 & 0x1f) == 0) {
                func_020425e0(a);
            }
            if (a->mUnk_61e != 0) {
                a->mUnk_61e--;
                if (a->mUnk_61e == 0) {
                    func_0204198c(a, 0);
                    func_02041724(a, 0);
                    func_0203fd6c(a, 2);
                }
            }
            break;
    }
}
