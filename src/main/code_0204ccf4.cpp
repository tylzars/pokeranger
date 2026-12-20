#include "main/code_0204ccf4.h"
#include "main/code_02049e1c.h"
#include "main/code_020346f0.h"
#include "main/code_020426f4.h"
#include "main/code_02043e5c.h"
#include "main/code_0204307c.h"
#include "main/code_02040018.h"
#include "main/code_02047c6c.h"
#include "main/code_02070000.h"
#include "main/code_0204e000.h"
#include "main/code_020707e8.h"
#include "main/code_0203336c.h"
#include "main/code_0204efa8.h"
#include "main/code_0204917c.h"
#include "main/code_0204a378.h"
#include "main/code_0204f000.h"
#include "main/code_02050400.h"
#include "main/code_02065784.h"
#include "main/code_0202d20c.h"
#include "main/code_02003260.h"
#include "main/code_0209aaf8.h"
#include "main/code_020a5000.h"
#include "main/code_020a5d28.h"
#include "main/code_020201cc.h"
#include "main/code_020202dc.h"
#include "main/code_020b6714.h"
#include "main/code_02074ad4.h"
#include "registers.h"
#include "main/code_0204e954.h"
#include "main/code_0206facc.h"
#include "main/code_02092d04.h"
#include "main/code_0209b118.h"
#include "main/code_0209b1a4.h"
#include "main/code_0207018c.h"
#include "main/code_020a5df4.h"
#include "main/code_02007bc4.h"
#include "main/code_020a2fb4.h"
#include "main/code_0201f8d4.h"
#include "main/code_020147d4.h"
#include "main/code_020657c4.h"
#include "main/code_0209abc0.h"
#include "main/code_020a5cac.h"

#pragma thumb off

s32 func_0204ccf4() {
    return -1;
}

int func_0204ccfc(UnkStruct_02049e1c *a) {
    s32 n = 0;
    s32 i;
    s32 c = a->mUnk_1cb8;
    for (i = 0; i < c; i++) {
        UnkStruct_020346f0 *p = a->mUnk_1cbc[i].mUnk_00;
        if (p != NULL) {
            if ((p->mUnk_418 & 0x3e0) != 0 || a->mUnk_1cbc[i].mUnk_14 == 0) {
                n++;
            }
        }
    }
    return n;
}

void func_0204cd5c(UnkStruct_02049e1c *a) {
    if (a->mUnk_1cb4 != 0) {
        UnkStruct_020346f0 *p = a->vfunc_10()->mUnk_00;
        while (p != NULL) {
            if (p->mUnk_4a0 != 3) {
                if ((p->mUnk_418 & 0x10) != 0) {
                    func_020429b8(p, a->mUnk_1cb4);
                }
            }
            p = p->mUnk_490;
        }
    }
}

void func_0204cdc8(UnkStruct_02049e1c *a) {
    s32 v = a->mUnk_1bc0;
    if (v <= 0) {
        v = a->mUnk_1bc4;
        if (v <= 0) {
            v = 0;
        }
    }
    reg_G2_BG3CNT |= 0x40;
    func_020b66c8(data_020f5008, 0x5d, v, v);
}

int func_0204ce20(UnkStruct_02049e1c *a) {
    return a->mUnk_1b30 != 0;
}

void func_0204ce38(UnkStruct_02049e1c *a) {
    if (func_0204ce20(a) == 0) {
        return;
    }
    if (a->mUnk_1b30 == 1) {
        func_020a5f58(data_020f4fb4, 0);
        func_020a5cac(data_020f4fb8, 0);
        data_020f1908 = 1;
        data_020f1904 = 0;
        func_020a5d28(data_020f4fb8, 0x204b);
        func_020201cc(data_020f18c8, 10);
        a->mUnk_1b30 = 2;
        a->mUnk_1b32 = 0;
    } else if (a->mUnk_1b30 == 2) {
        if (func_02020278(data_020f18c8) != 0) {
            if (a->mUnk_1b32 > 70) {
                func_020202dc(data_020f18c8, 20);
                a->mUnk_1b30 = 3;
            }
        }
    } else if (a->mUnk_1b30 == 3) {
        if (func_02020278(data_020f18c8) != 0) {
            data_020f1908 = 1;
            data_020f1904 = 1;
            a->mUnk_1b30 = 0;
        }
    }
    a->mUnk_1b32++;
}

void func_0204cf80(UnkStruct_02049e1c *a) {
    if (a->mUnk_1b23 != 0) {
        s32 d = a->mUnk_1b28 - a->mUnk_1b24;
        if (d > 0x1800) {
            a->mUnk_1b24 = a->mUnk_1b24 + 0x1800;
        } else if (d < -0x1800) {
            a->mUnk_1b24 = a->mUnk_1b24 - 0x1800;
        } else {
            a->mUnk_1b24 = a->mUnk_1b28;
            a->mUnk_1b23 = 0;
        }
        a->mUnk_1bc0 = a->mUnk_1b24 >> 12;
    } else {
        a->mUnk_1bc0 = 0;
    }
}

void func_0204cff8(UnkStruct_02049e1c *a) {
    a->mUnk_1b23 = 1;
    a->mUnk_1b28 = 0xf000;
}

void func_0204d010(UnkStruct_02049e1c *a) {
    a->mUnk_1b23 = 1;
    a->mUnk_1b28 = 0;
}

void UnkStruct_02049e1c::func_0204d028() {
    mUnk_1b10 = 0;
    func_0204d058(this);
}

void UnkStruct_02049e1c::func_0204d040() {
    mUnk_1b10 = 1;
    func_0204d058(this);
}

void func_0204d058(UnkStruct_02049e1c *a) {
    s32 c;
    s32 d;
    s32 e;
    s32 n;
    UnkStruct_020346f0 *p;
    s32 f = a->mUnk_1b10;
    e = a->mUnk_1b13;
    if (f != 0) {
        c = 1;
        d = c;
    } else {
        if (a->mUnk_1930 != 0) {
            c = 0;
        } else {
            c = 1;
        }
        d = 0;
        e = d;
    }
    n = 0;
    for (p = (UnkStruct_020346f0 *) a->mUnk_1924.mUnk_00; p != NULL; p = p->mUnk_490) {
        if ((p->mUnk_418 & 0x10) != 0) {
            if (p->mUnk_636 != 0 && func_02043f8c(p) != 0) {
                continue;
            }
            if (p->vfunc_36() != 0) {
                continue;
            }
            if (p->mUnk_660 != 0) {
                continue;
            }
            if (func_02040198(p) == 0) {
                n = 1;
                break;
            }
        }
    }
    if (n == 0) {
        c = 1;
        d = c;
    }
    if (a->mUnk_1b07 != 0) {
        c = 1;
    }
    if (a->mUnk_1b08 != 0) {
        d = 1;
    }
    if (a->mUnk_1b0e == 0) {
        c = 1;
    }
    if (a->mUnk_1b0d == 0) {
        d = 1;
    }
    if (a->mUnk_1b0f == 0) {
        e = 1;
    }
    if (a->mUnk_1afe != 0) {
        e = 1;
        d = e;
        c = e;
    }
    if (a->mUnk_1b06 != 0) {
        e = 1;
        d = e;
        c = e;
    }
    if (func_020490d8(a) != 0) {
        e = 1;
        d = e;
        c = e;
    }
    if (func_0209abc0(6) == 0) {
        d = 1;
    }
    if (a->vfunc_39() > 0 || c == 0) {
        if (data_020f4724->mUnk_09c != 0) {
            data_020f4724->mUnk_09c->vfunc_17(19, 0);
        }
    } else {
        if (data_020f4724->mUnk_09c != 0) {
            data_020f4724->mUnk_09c->vfunc_17(19, 1);
        }
    }
    if (a->mUnk_1b11 != c) {
        if (c != 0) {
            if (data_020f4724->mUnk_09c != 0) {
                data_020f4724->mUnk_09c->vfunc_13(18);
            }
        } else {
            if (data_020f4724->mUnk_09c != 0) {
                data_020f4724->mUnk_09c->vfunc_12(18);
            }
        }
        a->mUnk_1b11 = c;
    }
    if (a->mUnk_1b12 != d) {
        if (d != 0) {
            if (data_020f4724->mUnk_09c != 0) {
                data_020f4724->mUnk_09c->vfunc_13(19);
            }
        } else {
            if (data_020f4724->mUnk_09c != 0) {
                data_020f4724->mUnk_09c->vfunc_12(19);
            }
        }
        a->mUnk_1b12 = d;
    }
    if (a->mUnk_1b13 != e) {
        if (e != 0) {
            if (data_020f4724->mUnk_09c != 0) {
                data_020f4724->mUnk_09c->vfunc_11(12);
            }
        } else {
            if (data_020f4724->mUnk_09c != 0) {
                data_020f4724->mUnk_09c->vfunc_10(12);
            }
        }
        a->mUnk_1b13 = e;
    }
}

void func_0204d38c() {}

void func_0204d390() {}

void func_0204d394(UnkStruct_02049e1c *a) {
    s32 i;
    for (i = 0; i < a->mUnk_1cb8; i++) {
        UnkStruct_020346f0 *p = a->mUnk_1cbc[i].mUnk_00;
        if (p != NULL && a->mUnk_1cbc[i].mUnk_12 == 0) {
            if (p != NULL) {
                func_020433dc(p);
            }
        }
    }
}

void func_0204d3f4(UnkStruct_02049e1c *a) {
    s32 b[18];
    s32 f;
    s32 i;
    s32 j;
    s32 s;
    s32 m;
    s32 t;
    UnkStruct_020346f0 *p;
    if (a->mUnk_1cb0 != -1) {
        return;
    }
    if (a->mUnk_1b20 > 0) {
        a->mUnk_1b20--;
        return;
    }
    f = 0;
    for (j = 0; j < 18; j++) {
        b[j] = 0;
    }
    for (i = 0; i < a->mUnk_1cb8; i++) {
        if (a->mUnk_1cbc[i].mUnk_12 == 0) {
            if (a->mUnk_1cbc[i].mUnk_00 != NULL) {
                u32 k = a->mUnk_1cbc[i].mUnk_00->vfunc_33();
                if (b[k] == 0) {
                    if (func_0204334c(a->mUnk_1cbc[i].mUnk_00) != 0) {
                        f = 1;
                        b[k] = f;
                    } else {
                        b[k] = 2;
                    }
                }
            }
        }
    }
    t = a->mUnk_1b1c;
    s = t;
    if (f != 0) {
        for (m = 0; m < 18; m++) {
            s++;
            if (s == 18) {
                s = 0;
            }
            if (b[s] == 1) {
                break;
            }
        }
        if (s == t) {
            if (b[s] != 1) {
                f = 0;
            }
        }
    }
    if (f != 0) {
        a->mUnk_1b1c = s;
        a->mUnk_1b20 = 300;
        for (i = 0; i < a->mUnk_1cb8; i++) {
            if (a->mUnk_1cbc[i].mUnk_12 == 0) {
                p = a->mUnk_1cbc[i].mUnk_00;
                if (p != NULL) {
                    if (a->mUnk_1b1c == p->vfunc_33()) {
                        func_020433fc(p);
                    } else {
                        func_020433dc(p);
                    }
                }
            }
        }
    } else {
        func_0204d394(a);
    }
}

void func_0204d5e0(UnkStruct_02049e1c *a) {
    data_020f18c8->vfunc_92(0, 0);
    a->mUnk_1b79 = 0;
}

void func_0204d618(UnkStruct_02049e1c *a) {
    a->mUnk_1ba2 = 0;
    a->vfunc_79();
    data_020f1878->mUnk_54.mUnk_01 = 1;
    func_0204a894(a, 0);
    func_0204ff28(a, 0, 30);
    data_020f18c8->vfunc_92(a->mUnk_1b80, 0);
}

void func_0204d690(UnkStruct_02049e1c *a) {
    a->mUnk_1ba2 = 0;
    UnkStruct_020f1878 *g = data_020f1878;
    Unk02001af4 *q;
    g->mUnk_54.mUnk_00 = 0;
    q = &g->mUnk_54;
    q->mUnk_01 = q->mUnk_00;
    func_02065ac4(&a->mUnk_1948);
    a->mUnk_1b78 = 0;
}

void func_0204d6e0(UnkStruct_02049e1c *a) {
    s32 i;
    UnkStruct_020346f0 *p;
    for (i = 0; i < 8; i++) {
        if (func_02007818(&a->mUnk_1bc8[i])) {
            p = func_02007818(&a->mUnk_1bc8[i]) ? (UnkStruct_020346f0 *) a->mUnk_1bc8[i].mUnk_00.mUnk_00 : 0;
            if (p != NULL) {
                if ((p->mUnk_418 & 0x10) != 0) {
                    if (p->mUnk_636 == 0) {
                        if (p->vfunc_36() == 0) {
                            p->vfunc_29();
                        }
                    }
                }
            }
        }
    }
}

void func_0204d780(UnkStruct_02049e1c *a) {
    a->mUnk_1ba2 = 0;
    a->vfunc_79();
    data_020f1878->mUnk_54.mUnk_01 = 1;
    func_02065784(&a->mUnk_1948, 7);
}

void func_0204d7cc(UnkStruct_02049e1c *a) {
    Unk02040018S s;
    Vec3 v = a->mUnk_19ec;
    Unk02003260A *p;
    v.x -= 0x2000;
    v.z += 0xc000;
    s.mUnk_00 = a->mUnk_1cbc[a->mUnk_1cb0].mUnk_14;
    s.mUnk_04 = 3;
    s.mUnk_08 = 0;
    s.mUnk_0c.x = v.x;
    s.mUnk_0c.y = v.y;
    s.mUnk_0c.z = v.z;
    s.mUnk_18 = 0x3244;
    s.mUnk_24 = 0;
    s.mUnk_26 = -1;
    s.mUnk_28 = a->mUnk_1af0;
    s.mUnk_2c = 0;
    s.mUnk_2a = 0;
    p = func_020038b0(data_020f1884);
    if (p != 0) {
        p = func_0202d20c(p, &s, (Unk02040018E *) a);
    }
    a->mUnk_1b70 = (Unk02049e1cF *) p;
    func_02043444((UnkStruct_020346f0 *) a->mUnk_1b70);
    a->vfunc_52(1);
    a->vfunc_54(1);
    func_020494e8(a, 0);
}

void func_0204d8e0(UnkStruct_02049e1c *a) {
    s32 i;
    for (i = 0; i < a->mUnk_1cb8; i++) {
        UnkStruct_020346f0 *p = a->mUnk_1cbc[i].mUnk_00;
        if (p != NULL) {
            if (a->mUnk_1cbc[i].mUnk_12 != 0) {
                if (data_020f4724->mUnk_0b4.mUnk_10a > 0) {
                    func_020433fc(p);
                } else {
                    func_020433dc(p);
                }
            } else {
                func_020433dc(p);
            }
        }
    }
    a->mUnk_1b20 = 0;
}

void func_0204d968(UnkStruct_02049e1c *a) {
    Unk02040018S s;
    Vec3 v = a->mUnk_19ec;
    Unk02003260A *p;
    v.x -= 0x2000;
    v.z += 0xc000;
    s.mUnk_00 = a->mUnk_1cbc[a->mUnk_1cb0].mUnk_14;
    s.mUnk_04 = 3;
    s.mUnk_08 = 0;
    s.mUnk_0c.x = v.x;
    s.mUnk_0c.y = v.y;
    s.mUnk_0c.z = v.z;
    s.mUnk_18 = 0x3244;
    s.mUnk_24 = 0;
    s.mUnk_26 = -1;
    s.mUnk_28 = a->mUnk_1af0;
    s.mUnk_2c = 0;
    s.mUnk_2a = 0;
    p = func_020038b0(data_020f1884);
    if (p != 0) {
        p = func_0202d20c(p, &s, (Unk02040018E *) a);
    }
    a->mUnk_1b70 = (Unk02049e1cF *) p;
    func_02043474((UnkStruct_020346f0 *) a->mUnk_1b70);
    a->mUnk_1b82 = data_020f4724->mUnk_204;
    a->mUnk_1b84 = func_020342c8((UnkStruct_020346f0 *) a->mUnk_1b70);
    func_020707e8((Unk020707e8 *) data_020f4724);
    a->vfunc_52(1);
    a->vfunc_54(1);
    func_020494e8(a, 1);
}

void func_0204dab4(UnkStruct_02049e1c *a) {
    Unk02040018S s;
    Vec3 v = a->mUnk_19ec;
    Unk02003260A *p;
    v.x -= 0x2000;
    v.z += 0xc000;
    s.mUnk_00 = a->mUnk_1cbc[a->mUnk_1cb0].mUnk_14;
    s.mUnk_04 = 3;
    s.mUnk_08 = 0;
    s.mUnk_0c.x = v.x;
    s.mUnk_0c.y = v.y;
    s.mUnk_0c.z = v.z;
    s.mUnk_18 = 0x3244;
    s.mUnk_24 = 0;
    s.mUnk_26 = -1;
    s.mUnk_28 = a->mUnk_1af0;
    s.mUnk_2c = 0;
    s.mUnk_2a = 0;
    p = func_020038b0(data_020f1884);
    if (p != 0) {
        p = func_0202d20c(p, &s, (Unk02040018E *) a);
    }
    a->mUnk_1b70 = (Unk02049e1cF *) p;
    func_020434a4((UnkStruct_020346f0 *) a->mUnk_1b70);
    func_020707e8((Unk020707e8 *) data_020f4724);
    a->vfunc_52(1);
    a->vfunc_54(1);
    func_020494e8(a, 1);
}

void func_0204dbd8(UnkStruct_02049e1c *a) {
    Unk02040018S s;
    Vec3 v = a->mUnk_19ec;
    Unk02003260A *p;
    v.x -= 0x2000;
    v.z += 0xc000;
    s.mUnk_00 = a->mUnk_1cbc[a->mUnk_1cb0].mUnk_14;
    s.mUnk_04 = 3;
    s.mUnk_08 = 0;
    s.mUnk_0c.x = v.x;
    s.mUnk_0c.y = v.y;
    s.mUnk_0c.z = v.z;
    s.mUnk_18 = 0x3244;
    s.mUnk_24 = 0;
    s.mUnk_26 = -1;
    s.mUnk_28 = a->mUnk_1af0;
    s.mUnk_2c = 0;
    s.mUnk_2a = 0;
    p = func_020038b0(data_020f1884);
    if (p != 0) {
        p = func_0202d20c(p, &s, (Unk02040018E *) a);
    }
    a->mUnk_1b70 = (Unk02049e1cF *) p;
    func_0204350c((UnkStruct_020346f0 *) a->mUnk_1b70, data_020f4724->mUnk_0b4.mUnk_10a);
    func_0207082c(data_020f4724, 0);
    func_02070820(data_020f4724, 0);
    a->vfunc_52(1);
    a->vfunc_54(1);
    func_020494e8(a, 0);
}

void func_0204dd20(UnkStruct_02049e1c *a) {
    s32 i;
    for (i = 0; i < a->mUnk_1cb8; i++) {
        if (a->mUnk_1cbc[i].mUnk_12 != 0) {
            Unk02049e1cB *e = &a->mUnk_1cbc[i];
            if (a->mUnk_1cbc[i].mUnk_00 != NULL) {
                a->mUnk_1cbc[i].mUnk_00->mUnk_418 |= 4;
            }
            e->mUnk_00 = (UnkStruct_020346f0 *) func_0204e954(a, a->mUnk_1cbc[i].mUnk_14, &a->mUnk_1cbc[i].mUnk_04,
                                                              (Unk02003260A *) 0);
            return;
        }
    }
}

void func_0204dda8(UnkStruct_02049e1c *a) {
    s32 i;
    Unk0204efa8A s;
    for (i = 0; i < 8; i++) {
        if (func_02007818(&a->mUnk_1bc8[i])) {
            if (a->mUnk_1bc8[i].mUnk_0e == 0) {
                UnkStruct_020346f0 *p =
                    func_02007818(&a->mUnk_1bc8[i]) ? (UnkStruct_020346f0 *) a->mUnk_1bc8[i].mUnk_00.mUnk_00 : 0;
                if (p->vfunc_36() != 0) {
                    if ((p->mUnk_418 & 0x10) == 0) {
                        if (a->mUnk_1bc8[i].mUnk_0c == 0) {
                            if (a->mUnk_1bc8[i].mUnk_0d != 0) {
                                a->mUnk_1bc8[i].mUnk_0e = 1;
                                if (a->mUnk_1b0c != 0) {
                                    if (p->vfunc_33() != 0) {
                                        s.mUnk_2e = 0;
                                        s.mUnk_28 = 0;
                                        s.mUnk_27 = 0;
                                        s.mUnk_29 = 0;
                                        s.mUnk_30 = 1;
                                        s.mUnk_134[0].mUnk_00 = p->vfunc_5();
                                        a->vfunc_43(&s);
                                        return;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void func_0204dee8(UnkStruct_02049e1c *a) {
    if (a->vfunc_77() != 0) {
        if (a->mUnk_1aff != 0) {
            if (a->mUnk_1b18 < 0x014996ff) {
                a->mUnk_1b18 = a->mUnk_1b18 + 1;
            }
        } else {
            if (a->mUnk_1b18 != 0) {
                a->mUnk_1b18 = a->mUnk_1b18 - 1;
            }
        }
    }
}

int UnkStruct_02049e1c::func_0204df44() {
    return mUnk_1aec == 2;
}

int UnkStruct_02049e1c::func_0204df5c() {
    if (mUnk_1b00 != 0) {
        if (mUnk_1b01 != 0) {
            return 1;
        }
    }
    return 0;
}

int UnkStruct_02049e1c::func_0204df84() {
    if (mUnk_1b00 != 0) {
        if (mUnk_1b01 != 0) {
            return 1;
        }
    }
    return 0;
}

int UnkStruct_02049e1c::func_0204dfac() {
    s32 n = 0;
    s32 i = 0;
    for (; i < 8; i++) {
        if (func_02007818(&mUnk_1c48[i])) {
            n++;
        }
    }
    return n;
}

int UnkStruct_02049e1c::func_0204dff4() {
    s32 n = 0;
    s32 i = 0;
    for (; i < 8; i++) {
        if (func_02007818(&mUnk_1bc8[i])) {
            if (mUnk_1bc8[i].mUnk_0e == 0) {
                n++;
            }
        }
    }
    return n;
}

int UnkStruct_02049e1c::func_0204e050() {
    s32 n = 0;
    s32 i;
    s32 c = mUnk_1cb8;
    for (i = 0; i < c; i++) {
        if (mUnk_1cbc[i].mUnk_00 != NULL || mUnk_1cbc[i].mUnk_12 != 0) {
            n++;
        }
    }
    return n;
}
