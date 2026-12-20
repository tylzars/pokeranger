#include "ov002/code_02108820.h"
#include "ov002/code_02106d2c.h"
#include "main/code_0201c21c.h"
#include "main/code_02016f20.h"
#include "main/code_02017b34.h"
#include "main/code_02017af0.h"
#include "main/code_02015cb4.h"
#include "code_020c1b28.h"
#include "main/code_020346f0.h"
#include "main/code_02007bc4.h"
#include "ov002/code_020fd920.h"
#include "ov002/code_020ff9c8.h"
#include "main/code_02002e6c.h"
#include "main/code_02070808.h"
#include "main/code_02062970.h"
#include "main/code_02063384.h"
#include "main/code_020a604c.h"
#include "main/code_020a7828.h"
#include "main/code_02007610.h"
#include "main/code_020077e0.h"
#include "main/code_02007818.h"
#include "main/code_02001650.h"
#include "main/code_02074ad4.h"
#include "main/code_02045bc0.h"
#include "ov002/code_0210b2c0.h"
#include "main/code_0204efa8.h"
#include "main/code_0207018c.h"
#include "main/code_02007bc4.h"
#include "main/code_02049e1c.h"
#include "main/code_02001afc.h"
#include "main/code_020029a8.h"
#include "main/code_020b1218.h"
#include "main/code_020b12fc.h"
#include "main/code_020b132c.h"
#include "ov002/code_021098f0.h"
#include "ov002/code_02109f14.h"

s32 func_ov002_02108820(s32 a) {
    if (a == 0x3f) {
        if (func_0201c21c(data_020f18b8, 0x100001) > 0) {
            return 0x49;
        }
    }
    if (a == 0x9d) {
        if (func_0201c21c(data_020f18b8, 0x100076) > 0) {
            return 0x10a;
        }
    }
    if (a == 0x9e) {
        if (func_0201c21c(data_020f18b8, 0x100076) > 0) {
            return 0x10b;
        }
    }
    if (a == 0xa2) {
        if (func_0201c21c(data_020f18b8, 0x100076) > 0) {
            return 0x10c;
        }
    }
    return a;
}

s32 func_ov002_02108898(s32 a) {
    Unk020f18ac *d = data_020f18ac;
    s32 t = d->mUnk_56ec[d->mUnk_56e6[a]].mUnk_9ee;
    return func_020178c4(&d->mUnk_60dc[a]) - t;
}

void func_ov002_021088dc(s32 a) {
    s32 n = data_020f18ac->mUnk_60dc[a].mUnk_20;
    s32 i;
    for (i = 0; i < n; i++) {
        UnkStruct_02007bc4 *o = func_02017b74(&data_020f18ac->mUnk_60dc[a], i);
        if (o != 0 && o->mUnk_478 == 0xff00) {
            o->vfunc_f4();
        }
    }
}

UnkStruct_02007bc4 *func_ov002_0210893c(Unk02003260C *a) {
    UnkStruct_02007bc4 *p = (UnkStruct_02007bc4 *) *a->vfunc_28();
    s32 k;
    while (p != 0) {
        s32 v = p->vfunc_10();
        if (v == 0x38) {
            k = 1;
        } else if (v == 0x39) {
            k = 2;
        } else if (v == 0x5a) {
            k = 3;
        } else {
            k = 0;
        }
        if (k != 0 && p->mUnk_4a0 == 0) {
            return p;
        }
        p = p->mUnk_490B;
    }
    return 0;
}

void func_ov002_02108994(s32 a, Vec3 b, u8 c, u8 d) {
    func_02017b34(&data_020f18ac->mUnk_60dc[a])->func_02008364(&b, c, d);
    func_02016ea4(&data_020f18ac->mUnk_60dc[a]);
}

void func_ov002_021089dc(s32 a, Unk02003260A *b) {
    s32 n;
    s32 i;
    s32 k;
    s32 v;
    s32 r;
    Unk02017a30 *p;
    Unk02017a30B *q;
    b->mUnk_2bf &= ~0x20;
    n = data_020f18ac->mUnk_60dc[a].mUnk_20;
    for (i = 0; i < n; i++) {
        UnkStruct_02007bc4 *o = func_02017b74(&data_020f18ac->mUnk_60dc[a], i);
        if (o->vfunc_08() == 1) {
            o->func_02008618(b);
        }
    }
    p = &data_020f18ac->mUnk_60dc[a];
    v = b->vfunc_10();
    if (v == 0x38) {
        k = 1;
    } else if (v == 0x39) {
        k = 2;
    } else if (v == 0x5a) {
        k = 3;
    } else {
        k = 0;
    }
    func_02016efc(p, k);
    r = func_02017af0(&data_020f18ac->mUnk_60dc[a], b);
    if (r != -1) {
        p = &data_020f18ac->mUnk_60dc[a];
        q = (Unk02017a30B *) ((u8 *) p + r * 0x68);
        if (*(s32 *) ((u8 *) q + 0x24) == 1) {
            *((u8 *) q + 0x88) = 1;
        }
    }
}

s32 func_ov002_02108aac(s32 a) {
    return func_02017b34(&data_020f18ac->mUnk_60dc[a])->vfunc_b0();
}

void func_ov002_02108adc(s32 a) {
    func_020029a8(data_020f1884, func_02017b34(&data_020f18ac->mUnk_60dc[a]), -0x1922, -0x3ed5, 0x50);
}

void func_ov002_02108b20(s32 a, Vec3 *b) {
    UnkStruct_02007bc4 *o = func_02017b34(&data_020f18ac->mUnk_60dc[a]);
    Vec3 v = *b;
    v.z += 0x14000;
    func_02002af4(data_020f1884, o, &v);
}

void func_ov002_02108b70(s32 a, Vec3 *b) {
    UnkStruct_02007bc4 *o = func_02017b34(&data_020f18ac->mUnk_60dc[a]);
    Vec3 v = *b;
    v.x += 0x14000;
    func_02002af4(data_020f1884, o, &v);
}

void func_ov002_02108bc0(s32 a) {
    Vec3 v;
    Vec3 t;
    s32 r;
    UnkStruct_02007bc4 *o;
    o = func_02017b34(&data_020f18ac->mUnk_60dc[a]);
    v.z = 0;
    v.y = 0;
    v.x = 0;
    r = o->vfunc_138();
    v.x = r >= 0 ? data_020df688[(((r << 16) / 0x6488 & 0xffff) >> 4) * 2]
                 : -data_020df688[(((-r << 16) / 0x6488 & 0xffff) >> 4) * 2];
    v.y = 0;
    if (r < 0) {
        r = -r;
    }
    v.z = data_020df688[(((r << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
    v.y = 0;
    if (v.x != 0 || v.z != 0) {
        func_020b12fc(&v, 0x4000);
    }
    t = *o->vfunc_130();
    func_020b1434(&v, &t);
    func_02002bcc(data_020f1884, o, &v);
}

void func_ov002_02108cb0(s32 a, u8 b) {
    func_02017b34(&data_020f18ac->mUnk_60dc[a])->mUnk_2fc = b;
}

void func_ov002_02108cdc(s32 a, Vec3 *b) {
    Vec3 s;
    Vec3 t;
    UnkStruct_02007bc4 *o = func_02017b34(&data_020f18ac->mUnk_60dc[a]);
    s = *o->vfunc_130();
    t = *b;
    func_020b141c(&t, &s);
    if (func_020b1228(&t) == 0) {
        func_020b132c(&t);
        o->vfunc_134(func_020c1b28(-t.x, -t.z));
    }
    func_02002af4(data_020f1884, o, b);
}

void func_ov002_02108d70(s32 a, Unk02003260A *b) {
    Vec3 s;
    Vec3 t;
    UnkStruct_02007bc4 *o = func_02017b34(&data_020f18ac->mUnk_60dc[a]);
    s = *o->vfunc_130();
    t = *b->vfunc_130();
    func_020b141c(&t, &s);
    if (func_020b1228(&t) == 0) {
        func_020b132c(&t);
        o->vfunc_134(func_020c1b28(-t.x, -t.z));
    }
    func_02002cd8(data_020f1884, o, b, 0x3244);
}

void func_ov002_02108e14(Unk020fb90c *a, s32 b) {
    if (func_ov002_020fd924(a) != 0) {
        if (func_ov002_02106fc8(a->mUnk_00, a->mUnk_0c) == 0) {
            func_ov002_02108e3c(a, b);
        }
    }
}

void func_ov002_02108e3c(Unk020fb90c *a, u32 b) {
    if (b <= 1) {
        func_020076c0(&a->mUnk_454, 0);
        func_02007650(&a->mUnk_454, 0);
        func_02007830(&a->mUnk_454, 0);
        func_020076c0(&a->mUnk_44c, 0);
        func_02007650(&a->mUnk_44c, 0);
        func_02007830(&a->mUnk_44c, 0);
        func_020076c0(&a->mUnk_434, 0);
        func_02007830(&a->mUnk_434, 0);
        func_020076c0(&a->mUnk_43c, 0);
        func_02007830(&a->mUnk_43c, 0);
        if (b != 1 && a->mUnk_12 == 0 && func_ov002_02106fb8(a->mUnk_00, a->mUnk_0c) != 0) {
            a->mUnk_00->func_v41(a->mUnk_0c);
        }
        func_020076c0(&a->mUnk_444, 0);
        func_02007830(&a->mUnk_444, 0);
    } else if (b == 2) {
        if (func_02007818(&a->mUnk_454) != 0 && func_020077fc(&a->mUnk_454) != 5) {
            func_020076c0(&a->mUnk_454, 0);
            func_02007650(&a->mUnk_454, 0);
            func_02007830(&a->mUnk_454, 0);
        }
        func_020076c0(&a->mUnk_44c, 0);
        func_02007650(&a->mUnk_44c, 0);
        func_02007830(&a->mUnk_44c, 0);
        func_020076c0(&a->mUnk_434, 0);
        func_02007830(&a->mUnk_434, 0);
        if (func_02007818(&a->mUnk_43c) != 0 && func_020077fc(&a->mUnk_43c) != 5) {
            func_020076c0(&a->mUnk_43c, 0);
            func_02007830(&a->mUnk_43c, 0);
            if (a->mUnk_12 == 0 && func_ov002_02106fb8(a->mUnk_00, a->mUnk_0c) != 0) {
                a->mUnk_00->func_v41(a->mUnk_0c);
            }
        }
        if (func_02007818(&a->mUnk_444) != 0 && func_020077fc(&a->mUnk_444) != 5) {
            func_020076c0(&a->mUnk_444, 0);
            func_02007830(&a->mUnk_444, 0);
        }
    }
}

s32 func_ov002_02108fe0(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c) {
    s32 r = 0;
    Unk020f18ac *d;
    Unk020fb90c *o;
    s32 i;
    s32 n;
    d = data_020f18ac;
    i = r;
    n = d->mUnk_56e2;
    for (; i < n; i++) {
        if (b == (d->mUnk_56e6 + 1)[i]) {
            goto found;
        }
    }
    i = 1;
found:
    o = a->mUnk_bfa4[i];
    if (o != 0) {
        if (o->mUnk_04 == 1) {
            if (func_ov002_020fd938(o) == 0) {
                r = func_ov002_02109684(a, i, c);
            } else {
                r = func_ov002_021094b8(a, i, c);
            }
        } else if (o->mUnk_04 == 0x10) {
            r = func_ov002_021093d4(a, i, c);
        } else if (o->mUnk_04 == 0x47) {
            r = func_ov002_02109318(a, i, c);
        }
        func_020076c0(&o->mUnk_444, 0);
        func_020076c0(&o->mUnk_43c, 0);
        func_02007830(&o->mUnk_444, 0);
        func_020076c0(&o->mUnk_454, 1);
        func_020076c0(&o->mUnk_44c, 1);
        o->mUnk_0e = 0;
    }
    return r;
}

s32 func_ov002_021090c4(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c) {
    s32 r = 0;
    s32 i;
    Unk020f18ac *d;
    Unk020fb90c *o;
    s32 n;
    d = data_020f18ac;
    i = r;
    n = d->mUnk_56e2;
    for (; i < n; i++) {
        if (b == (d->mUnk_56e6 + 1)[i]) {
            goto found;
        }
    }
    i = 1;
found:
    o = a->mUnk_bfa4[i];
    if (o != 0) {
        if (o->mUnk_04 == 1) {
            if (func_ov002_020fd938(o) == 0) {
                r = func_ov002_021098f0(a, i, c);
            } else {
                r = func_ov002_021094d4(a, i, c);
            }
        } else if (o->mUnk_04 == 0x10) {
            r = func_ov002_02109408(a, i, c);
        } else if (o->mUnk_04 == 0x47) {
            r = func_ov002_02109314(a, i, c);
        }
        if (func_02007818(&o->mUnk_43c) != 0) {
            func_02001ab8(&(&data_020f1878->mUnk_8c)[(data_020f18ac->mUnk_56e6 + 1)[i]]);
        }
    }
    return r;
}

s32 func_ov002_02109194(UnkStruct_0210b9d8 *a, s32 b, Unk02108820C *c, Unk02108820B *d) {
    s32 r;
    s32 i;
    Unk020f18ac *e;
    Unk020fb90c *o;
    s32 n;
    if (func_020708cc((Unk020f4724 *) a->mUnk_bfa8, c->mUnk_00, c->mUnk_04) != 0) {
        return 0;
    }
    if (func_02062d28((Unk02063384 *) ((u8 *) a->mUnk_bfa8 + 0xb4), c->mUnk_00, c->mUnk_04) != 0) {
        return 0;
    }
    r = 0;
    e = data_020f18ac;
    i = r;
    n = e->mUnk_56e2;
    for (; i < n; i++) {
        if (b == (e->mUnk_56e6 + 1)[i]) {
            goto found;
        }
    }
    i = 1;
found:
    o = a->mUnk_bfa4[i];
    if (o != 0) {
        if (o->mUnk_04 == 1) {
            if (func_ov002_020fd938(o) == 0) {
                r = func_ov002_02109f14(a, i, c, d);
            } else {
                r = func_ov002_0210955c(a, i, d);
            }
        } else if (o->mUnk_04 == 0x10) {
            r = func_ov002_0210940c(a, i, d);
        } else if (o->mUnk_04 == 0x47) {
            r = func_ov002_0210931c(a, i, d);
        } else if (o->mUnk_04 == 9) {
            r = func_ov002_021092a0(a, i, d);
        }
    }
    if (r & 1) {
        func_02001ab8(&(&data_020f1878->mUnk_8c)[(data_020f18ac->mUnk_56e6 + 1)[i]]);
    }
    return r;
}

s32 func_ov002_021092a0(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c) {
    Unk020fb90c *o = a->mUnk_bfa4[b];
    s32 r = 0;
    s32 v;
    if (o != 0) {
        Unk02003260A *y = c != 0 ? c->vfunc_0c() : 0;
        if (y != 0) {
            v = o->mUnk_5dc->vfunc_54(y);
            if (v == 3 || v == 4) {
                o->mUnk_468.func_v2(0x22);
                r = 1;
            } else if (v == 5) {
                o->mUnk_468.func_v2(9);
                r = 1;
            }
        }
    }
    return r != 0 ? 2 : 0;
}

s32 func_ov002_02109314(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c) {
    return 0;
}

s32 func_ov002_02109318(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c) {
    return 0;
}

s32 func_ov002_0210931c(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c) {
    s32 r = 0;
    Unk020fb90c *o = a->mUnk_bfa4[b];
    Unk02003260A *y;
    if (o != 0 && o->mUnk_428->mUnk_2ea != 0) {
        y = c != 0 ? c->vfunc_0c() : 0;
        if (y == 0) {
            if (func_020a60fc(o->mUnk_428) != 0) {
                func_020a60fc(o->mUnk_428)->func_v21(0);
                r = 1;
            }
        } else {
            if (y->vfunc_40(b) != 0) {
                o->mUnk_468.func_v2(0x22);
            } else {
                y = 0;
            }
            r = 1;
        }
        func_020076c0(&o->mUnk_43c, 0);
        func_02007830(&o->mUnk_43c, y);
        func_020076c0(&o->mUnk_43c, 1);
    }
    return r != 0 ? 2 : 0;
}

s32 func_ov002_021093d4(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c) {
    Unk020fb90c *o = a->mUnk_bfa4[b];
    if (func_ov002_020fff98(o) != 0) {
        func_020076c0(&o->mUnk_43c, 0);
        func_02007830(&o->mUnk_43c, 0);
    }
    return 0;
}

s32 func_ov002_02109408(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c) {
    return 0;
}

s32 func_ov002_0210940c(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c) {
    s32 r = 0;
    Unk020fb90c *o = a->mUnk_bfa4[b];
    Unk02003260A *y;
    if (func_ov002_020fff98(o) != 0) {
        o->mUnk_488 = 0xf0;
        y = c != 0 ? c->vfunc_0c() : 0;
        if (y == 0) {
            if (o->mUnk_1d8 != 0) {
                o->mUnk_1d8->vfunc_54(0);
                r = 1;
            }
        } else {
            if (y->vfunc_40(b) != 0) {
                o->mUnk_468.func_v2(0x22);
            } else {
                y = 0;
            }
            r = 1;
        }
        func_020076c0(&o->mUnk_43c, 0);
        func_02007830(&o->mUnk_43c, y);
        func_020076c0(&o->mUnk_43c, 1);
    }
    return r != 0 ? 2 : 0;
}

s32 func_ov002_021094b8(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c) {
    func_ov002_020fff98(a->mUnk_bfa4[b]);
    return 0;
}

s32 func_ov002_021094d4(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c) {
    Unk020fb90c *o = a->mUnk_bfa4[b];
    if (func_ov002_020fff98(o) != 0) {
        o->mUnk_488 = 0xf0;
        func_020076c0(&o->mUnk_444, 0);
        func_02007830(&o->mUnk_444, c != 0 ? c->vfunc_0c() : 0);
        func_020076c0(&o->mUnk_43c, 1);
        func_020076c0(&o->mUnk_44c, 1);
        func_020076c0(&o->mUnk_454, 1);
        func_020076c0(&o->mUnk_444, 1);
    }
    return 0;
}

s32 func_ov002_0210955c(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c) {
    Unk020fb90c *o = a->mUnk_bfa4[b];
    Unk02003260A *y;
    if (func_ov002_020fff98(o) != 0) {
        o->mUnk_488 = 0xf0;
        y = c != 0 ? c->vfunc_0c() : 0;
        if (y == 0) {
            func_ov002_02108e14(o, 0);
        } else if (y->vfunc_08() == 4) {
            if (func_ov002_020fc6e8(o, y) != 0) {
                if (func_ov002_020fc6e4(o, y) != 0) {
                    y->vfunc_54();
                    func_ov002_020fc738(o, y);
                    o->mUnk_468.func_v2(9);
                }
            } else if (func_ov002_020fd920(o) != 0) {
                if (func_ov002_0210004c(o) == y->vfunc_44()) {
                    func_02002e6c(data_020f1884, y);
                    func_ov002_020fc784(o, y);
                    o->mUnk_468.func_v2(0x22);
                }
            }
        } else {
            y = 0;
        }
        func_020076c0(&o->mUnk_43c, 0);
        func_02007830(&o->mUnk_43c, y);
        func_020076c0(&o->mUnk_444, 0);
        func_02007830(&o->mUnk_444, 0);
        func_020076c0(&o->mUnk_43c, 1);
        func_020076c0(&o->mUnk_44c, 1);
        func_020076c0(&o->mUnk_454, 1);
    }
    return 0;
}

s32 func_ov002_02109684(UnkStruct_0210b9d8 *a, s32 b, Unk02108820B *c) {
    s32 r = 0;
    Unk020fb90c *o = a->mUnk_bfa4[b];
    Unk02003260A *p1;
    Unk02003260A *p2;
    Unk02003260A *p3;
    Unk02003260A *y;
    if (func_ov002_020fff98(o) != 0) {
        p1 = func_02007818(&o->mUnk_454) ? o->mUnk_454.mUnk_00 : 0;
        p2 = func_02007818(&o->mUnk_44c) ? o->mUnk_44c.mUnk_00 : 0;
        p3 = func_02007818(&o->mUnk_43c) ? o->mUnk_43c.mUnk_00 : 0;
        y = c != 0 ? c->vfunc_0c() : 0;
        if (p3 != 0) {
            if (y == 0) {
                if (p3->vfunc_08() == 4) {
                    if ((func_02007818(&o->mUnk_444) ? o->mUnk_444.mUnk_00 : 0) == y) {
                        if (func_ov002_020fc784(o, y) != -1) {
                            r = 1;
                        }
                    }
                }
            } else if (y->vfunc_08() == 4) {
                if (p3 == y) {
                    p1 = y;
                    p2 = 0;
                } else if ((func_02007818(&o->mUnk_444) ? o->mUnk_444.mUnk_00 : 0) == y) {
                    func_02002e6c(data_020f1884, y);
                    if (func_ov002_020fc784(o, y) != -1) {
                        r = 1;
                    }
                }
            } else if (y->vfunc_08() == 3) {
                if (p3 == y) {
                    p1 = y;
                    p2 = 0;
                }
            } else if (y->vfunc_08() == 1) {
                if (p3 == y) {
                    p1 = y;
                    p2 = 0;
                }
            } else if (y->vfunc_08() == 2) {
                if (p3 == y) {
                    p1 = y;
                    p2 = 0;
                }
            } else if (y->vfunc_08() == 5) {
                if (p3 == y) {
                    p1 = y;
                    p2 = 0;
                } else if ((func_02007818(&o->mUnk_444) ? o->mUnk_444.mUnk_00 : 0) == y) {
                    a->func_v124((data_020f18ac->mUnk_56e6 + 1)[o->mUnk_0c], 1);
                    r = 1;
                }
            } else {
                r = 0;
            }
            func_020076c0(&o->mUnk_444, 0);
            func_02007830(&o->mUnk_444, 0);
            func_020076c0(&o->mUnk_43c, 0);
            if ((func_02007818(&o->mUnk_454) ? o->mUnk_454.mUnk_00 : 0) != p1) {
                func_020076c0(&o->mUnk_454, 0);
                func_02007650(&o->mUnk_454, 0);
                func_02007830(&o->mUnk_454, p1);
            }
            func_020076c0(&o->mUnk_454, 1);
            if ((func_02007818(&o->mUnk_44c) ? o->mUnk_44c.mUnk_00 : 0) != p2) {
                func_020076c0(&o->mUnk_44c, 0);
                func_02007650(&o->mUnk_44c, 0);
                func_02007830(&o->mUnk_44c, p2);
            }
            func_020076c0(&o->mUnk_44c, 1);
        }
    }
    o->mUnk_0e = 0;
    return r;
}
