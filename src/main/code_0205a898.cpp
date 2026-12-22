#include "main/code_0205a898.h"
#include "main/code_02003260.h"
#include "main/code_02007818.h"
#include "main/code_0201c184.h"
#include "main/code_0201c21c.h"
#include "main/code_02040018.h"
#include "main/code_02048acc.h"
#include "main/code_02053a20.h"
#include "main/code_020588e0.h"
#include "main/code_02006e80.h"
#include "main/code_020588cc.h"
#include "main/code_0205f6f8.h"
#include "main/code_020b126c.h"
#include "main/code_020b132c.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_020dac8c.h"
#include "fixed_vector_math_4.h"
#include "code_020c1734.h"
#include "code_020c1b28.h"
#include "main/code_02047210.h"
#include "main/code_0205e7d4.h"
#include "main/code_0201a654.h"
#include "main/code_02002970.h"
#include "main/code_02003e88.h"
#include "main/code_02002770.h"
#include "main/code_0202d20c.h"
#include "main/code_020346f0.h"
#include "main/code_02050000.h"
#include "main/code_0205f738.h"
#include "main/code_02015cb4.h"
#include "main/code_02091280.h"
#include "main/code_02092d04.h"
#include "main/code_02095958.h"
#include "main/code_020b12fc.h"
#include "main/code_020b2bd4.h"
#include "main/code_02058918.h"
#include "main/code_02059db8.h"
#include "main/code_0206fd84.h"
#include "main/code_02007bc4.h"
#include "main/code_020140c8.h"
#include "main/code_02002e90.h"
#include "main/code_02012ef4.h"
#include "main/code_02019288.h"
#include "main/code_0202d20c.h"
#include "main/code_0202c42c.h"
#include "main/code_0204307c.h"
#include "main/code_020438b4.h"
#include "main/code_0204386c.h"
#include "main/code_0205611c.h"
#include "main/code_020d93b4.h"
#include "main/code_0205ed84.h"
#include "main/code_0205f778.h"
#include "main/code_0206a390.h"
#include "main/code_0206a318.h"
#include "main/code_020b2bb8.h"
#include "main/code_02096248.h"
#include "main/code_02053f40.h"
#include "main/code_02017a30.h"
#include "main/code_020194b0.h"
#include "main/code_020af688.h"

#pragma thumb on

static const s32 data_020ddb08[8] = {0, -3217, -6434, -9651, 12868, 9651, 6434, 3217};

static inline Vec3 func_0205a898_inline(Unk02040018E *b, s32 x, s32 z) {
    Vec3 t = b->mUnk_19ec;
    t.x += x << 9;
    t.z += z << 9;
    return t;
}

static inline Vec3 func_0205abc8_inline(Unk02040018E *e, s32 c, s32 d) {
    Vec3 t = e->mUnk_19ec;
    t.x += c << 9;
    t.z += d << 9;
    return t;
}

s32 func_0205b688(s32 a) {
    if (a < 0 || a > 7) {
        a = 4;
    }
    return data_020ddb08[a];
}

s32 func_0205b654(s32 a) {
    s32 r = a * 0x3244 / 180;
    if (r > 0x3244) {
        r -= 0x6488;
    } else if (r < -0x3244) {
        r += 0x6488;
    }
    return r;
}

s32 func_0205b5fc(Unk02059db8 *a, Map *b, s32 c, s32 d) {
    Vec3 u = func_0205abc8_inline((Unk02040018E *) b, c, d);
    if (b->vfunc_13(&u) == 0) {
        a->mUnk_0d = 0;
        return 0;
    }
    return 1;
}

void func_0205b5e4(Unk02059db8 *a) {
    a->mUnk_00 = 0;
    a->mUnk_04 = 0;
    a->mUnk_0d = 0;
    a->mUnk_0e = 0;
    a->mUnk_10 = -1;
    a->mUnk_14 = 0;
    a->mUnk_1c.mUnk_00 = 0;
    a->mUnk_16 = 0;
    a->mUnk_18 = 0;
}

void func_0205b5cc(Unk02059db8 *a, Unk02059db8E *b, Map *c, s32 d) {
    a->mUnk_00 = 0;
    a->mUnk_04 = 0;
    a->mUnk_0c = 0;
    a->mUnk_0d = 0;
    a->mUnk_0e = 0;
    a->mUnk_10 = d;
    a->mUnk_14 = 0;
    a->mUnk_1c.mUnk_00 = 0;
    a->mUnk_16 = 0;
    a->mUnk_18 = 0;
}

Unk02059db8 *func_0205b3ec(Unk02059db8 *a, Unk02059db8E *b, Unk02059db8D *c, Map *d, s32 e) {
    Unk02059db8F *p;
    Unk02003260A *o;
    s32 f;
    u16 t;
    a->mUnk_00 = 0;
    a->mUnk_04 = 0;
    a->mUnk_0c = 0;
    a->mUnk_0d = 1;
    a->mUnk_0e = 0;
    a->mUnk_10 = e;
    a->mUnk_14 = 0;
    a->mUnk_1c.mUnk_00 = 0;
    if (c == 0) {
        return a;
    }
    if (func_0205b5fc(a, d, c->mUnk_00, c->mUnk_02) == 0) {
        return a;
    }
    t = b->mUnk_04;
    if (c->mUnk_09 == 3 && c->mUnk_0a >= c->mUnk_0b) {
        if (c->mUnk_0a > t && c->mUnk_0b <= t) {
            return a;
        }
    } else {
        if ((c->mUnk_09 & 1) != 0 && c->mUnk_0a > t) {
            return a;
        }
        if ((c->mUnk_09 & 2) != 0 && c->mUnk_0b <= t) {
            return a;
        }
    }
    if (c->mUnk_06 == 0) {
        func_0205af0c(a, c->mUnk_0c, c->mUnk_00, c->mUnk_02, (Unk02040018E *) d, e, b);
    } else if (c->mUnk_06 == 1) {
        p = c->mUnk_10;
        if (p != 0) {
            o = 0;
            if (p->mUnk_00 != 0) {
                o = func_0205ae30(a, c->mUnk_0c, c->mUnk_00, c->mUnk_02, 0, (Unk02040018E *) d, e, p->mUnk_00,
                                  p->mUnk_02);
            } else if (p->mUnk_01 != 0) {
                o = func_0205ae30(a, c->mUnk_0c, c->mUnk_00, c->mUnk_02, 0, (Unk02040018E *) d, e, 2, p->mUnk_02);
            } else if (p->mUnk_04 != 0) {
                o = func_0205ad54(a, c->mUnk_0c, c->mUnk_00, c->mUnk_02, (Unk02040018E *) d, e, p->mUnk_04, p->mUnk_06);
            } else if (p->mUnk_05 != 0) {
                o = func_0205ac88(a, c->mUnk_0c, c->mUnk_00, c->mUnk_02, (Unk02040018E *) d, e, p->mUnk_02);
            }
            if (o != 0) {
                if (p->mUnk_08 == 2) {
                    ((UnkStruct_020346f0 *) o)->func_02043198(0);
                } else if (p->mUnk_08 == 1) {
                    ((UnkStruct_020346f0 *) o)->func_02043198(1);
                }
            }
        } else {
            func_0205ae30(a, c->mUnk_0c, c->mUnk_00, c->mUnk_02, 0, (Unk02040018E *) d, e, 0, 0);
        }
    } else if (c->mUnk_06 == 2) {
        func_0205b10c(a, b, c, d, e);
    } else if (c->mUnk_06 == 5) {
        func_0205abc8(a, c->mUnk_0c, c->mUnk_00, c->mUnk_02, (Unk02040018E *) d, e);
    }
    o = func_02007818(&a->mUnk_1c) != 0 ? a->mUnk_1c.mUnk_00 : 0;
    if (o != 0) {
        if (c->mUnk_04 != 0) {
            o->mUnk_478 = c->mUnk_04;
        }
        f = func_0201ad40(data_020f18b4, o);
        if (f > 0) {
            func_02002770(data_020f1884, (Unk02002708 *) o, f);
        }
        a->mUnk_16 = c->mUnk_04;
        a->mUnk_18 = f;
    }
    return a;
}

Unk02059db8 *func_0205b38c(Unk02059db8 *a, Unk02059db8E *b, Unk02059db8H *c, Map *d, s32 e) {
    Unk02003260A *o;
    a->mUnk_00 = c;
    a->mUnk_04 = 0;
    a->mUnk_0c = 0;
    a->mUnk_0d = 1;
    a->mUnk_0e = 0;
    a->mUnk_10 = e;
    a->mUnk_14 = 0;
    a->mUnk_1c.mUnk_00 = 0;
    if (func_0205b5fc(a, d, c->mUnk_08, c->mUnk_0c) == 0) {
        return a;
    }
    o = func_0205a898(a, (Unk02040018E *) d, e);
    if (o != 0) {
        if (c->mUnk_1c != 0) {
            func_02002770(data_020f1884, (Unk02002708 *) o, c->mUnk_1c);
        }
        a->mUnk_16 = 0;
        a->mUnk_18 = c->mUnk_1c;
    }
    return a;
}

Unk02059db8 *func_0205b184(Unk02059db8 *a, Unk02059db8E *b, Unk02059db8B *c, Map *d, s32 e) {
    Unk02003260A *o;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 f;
    a->mUnk_00 = 0;
    a->mUnk_04 = c;
    a->mUnk_0c = 0;
    a->mUnk_0d = 1;
    a->mUnk_0e = 0;
    a->mUnk_10 = e;
    a->mUnk_14 = 0;
    a->mUnk_1c.mUnk_00 = 0;
    if (func_0205b5fc(a, d, c->mUnk_0c, c->mUnk_0e) == 0) {
        return a;
    }
    o = 0;
    if (c->mUnk_00 != 0) {
        o = func_0205a898(a, (Unk02040018E *) d, e);
    } else {
        v1 = 0;
        v2 = 0;
        v3 = 0;
        v4 = 0;
        if (data_020f18b8 != 0) {
            if (func_0201c184(data_020f18b8, &c->mUnk_2c) != 0) {
                v4 = 1;
            }
        }
        if (v4 != 0) {
            if (func_0201c184(data_020f18b8, &c->mUnk_38) != 0) {
                v3 = 1;
            }
        }
        if (v3 != 0) {
            if (func_0201c184(data_020f18b8, &c->mUnk_44) != 0) {
                v2 = 1;
            }
        }
        if (v2 != 0) {
            if (func_0201c184(data_020f18b8, &c->mUnk_50) != 0) {
                v1 = 1;
            }
        }
        if (v1 != 0) {
            if (c->mUnk_02 != 0) {
                o = func_0205ae30(a, c->mUnk_02, c->mUnk_0c, c->mUnk_0e, c->mUnk_10, (Unk02040018E *) d, e,
                                  (c->mUnk_12 & 1) != 0 ? 1 : 0, 0);
                if (o != 0) {
                    if ((c->mUnk_12 & 2) != 0) {
                        o->mUnk_418 |= 0x80000;
                    }
                    if ((c->mUnk_12 & 8) != 0) {
                        o->mUnk_418 |= 0x1000000;
                    }
                    if ((c->mUnk_12 & 4) != 0) {
                        o->mUnk_2fc = 1;
                    }
                    if ((c->mUnk_12 & 0x100) != 0) {
                        o->mUnk_418 |= 0x200000;
                    }
                    if ((c->mUnk_12 & 0x10) != 0) {
                        ((UnkStruct_020346f0 *) o)->func_02043198(0);
                    } else if ((c->mUnk_12 & 0x20) != 0) {
                        ((UnkStruct_020346f0 *) o)->func_02043198(1);
                    }
                }
            } else if (c->mUnk_04 != 0) {
                o = func_0205af0c(a, c->mUnk_04, c->mUnk_0c, c->mUnk_0e, (Unk02040018E *) d, e, b);
            } else if (c->mUnk_06 != 0) {
                o = func_0205abc8(a, c->mUnk_06, c->mUnk_0c, c->mUnk_0e, (Unk02040018E *) d, e);
            }
        }
    }
    if (o != 0) {
        if (c->mUnk_08 != 0) {
            o->mUnk_478 = c->mUnk_08;
        }
        f = func_0201ad40(data_020f18b4, o);
        if (f == 0) {
            f = c->mUnk_28;
        }
        if (f > 0) {
            func_02002770(data_020f1884, (Unk02002708 *) o, f);
        }
        a->mUnk_16 = c->mUnk_08;
        a->mUnk_18 = f;
    }
    return a;
}

void *func_0205b154(void *a) {
    Unk02059db8 *t = (Unk02059db8 *) a;
    Unk02003260A *o;
    if (func_02007818(&t->mUnk_1c) != 0) {
        o = func_02007818(&t->mUnk_1c) != 0 ? t->mUnk_1c.mUnk_00 : 0;
        if (o != 0) {
            o->vfunc_04();
        }
    }
    return a;
}

Vec3 func_0205b12c(s32 a) {
    return data_020f18ac->mUnk_60dc[a].mUnk_04;
}

void func_0205b10c(Unk02059db8 *a, Unk02059db8E *b, Unk02059db8D *c, Map *d, s32 e) {
    b->mUnk_08.mUnk_08[c->mUnk_0c].mUnk_04 = 1;
    a->mUnk_12 = func_02056650((Unk02048accD *) data_020f44d0, c->mUnk_0c);
}

Unk02003260A *func_0205afc8(Unk02059db8 *a, Unk02059db8E *b, Unk02059db8D *c, Unk02040018E *d, s32 e) {
    Unk02059db8F *p;
    Unk02003260A *o;
    s32 f;
    s32 n;
    if (a->mUnk_12 != 0) {
        n = c->mUnk_0c;
        f = 0;
        if (b->mUnk_08.mUnk_08[n].mUnk_00 != 0 && b->mUnk_08.mUnk_08[n].mUnk_02 == 0) {
            f = 1;
        }
        if (f != 0) {
            if (a->mUnk_0c != 0) {
                if (func_020561bc(&b->mUnk_08, n) != 0) {
                    a->mUnk_12 = func_02056650((Unk02048accD *) data_020f44d0, c->mUnk_0c);
                    if (a->mUnk_12 == 0) {
                        return 0;
                    }
                    a->mUnk_0c = 0;
                } else {
                    return 0;
                }
            }
            p = c->mUnk_10;
            if (p != 0) {
                if (p->mUnk_00 != 0) {
                    o = func_0205ae30(a, a->mUnk_12, c->mUnk_00, c->mUnk_02, 0, d, e, p->mUnk_00, p->mUnk_02);
                } else if (p->mUnk_01 != 0) {
                    o = func_0205ae30(a, a->mUnk_12, c->mUnk_00, c->mUnk_02, 0, d, e, 1, 0);
                } else if (p->mUnk_05 != 0) {
                    o = func_0205ac88(a, a->mUnk_12, c->mUnk_00, c->mUnk_02, d, e, p->mUnk_02);
                } else {
                    o = func_0205ae30(a, a->mUnk_12, c->mUnk_00, c->mUnk_02, 0, d, e, 0, 0);
                }
            } else {
                o = func_0205ae30(a, a->mUnk_12, c->mUnk_00, c->mUnk_02, 0, d, e, 0, 0);
            }
            if (o != 0) {
                n = func_0201ad40(data_020f18b4, o);
                if (n > 0) {
                    func_02002770(data_020f1884, (Unk02002708 *) o, n);
                }
                a->mUnk_16 = 0;
                a->mUnk_18 = n;
            }
            return o;
        }
    }
    return 0;
}

Unk02003260A *func_0205af0c(Unk02059db8 *a, s32 b, s32 c, s32 d, Unk02040018E *e, s32 f, Unk02059db8E *g) {
    Unk02040018R s;
    Unk02003260A *o;
    s32 *q;
    if (b != 0) {
        q = (s32 *) func_02095a88((Unk02095a88 *) data_020f4738, e->mUnk_08, f);
        if (q != 0) {
            if (q[1] == 5) {
                return 0;
            }
            if (((s16 *) q)[4] != -1) {
                func_02058dcc(g, ((s16 *) q)[4]);
            }
        }
        s.mUnk_00 = b;
        Vec3 u = func_0205abc8_inline(e, c, d);
        s.mUnk_04 = u.x;
        s.mUnk_08 = u.y;
        s.mUnk_0c = u.z;
        s.mUnk_10 = e->mUnk_08;
        s.mUnk_12 = f;
        o = (Unk02003260A *) new (func_020038b0(data_020f1884)) Yakumono(&s, e);
        func_02007830(&a->mUnk_1c, o);
        return o;
    }
    return 0;
}

Unk02003260A *func_0205ae30(Unk02059db8 *a, s32 b, s32 c, s32 d, s32 e, Unk02040018E *f, s32 g, s32 h, s32 i) {
    Unk02040018S s;
    Unk02003260A *o;
    s32 n;
    s.mUnk_00 = b;
    s.mUnk_04 = 0;
    s.mUnk_08 = 0;
    Vec3 u = func_0205abc8_inline(f, c, d);
    s.mUnk_0c.x = u.x;
    s.mUnk_0c.y = u.y;
    s.mUnk_0c.z = u.z;
    s.mUnk_18 = func_0205b654(e);
    s.mUnk_1c = 0;
    s.mUnk_20 = 1;
    s.mUnk_24 = f->mUnk_08;
    s.mUnk_26 = g;
    s.mUnk_28 = 1;
    s.mUnk_2c = 0;
    s.mUnk_2a = 0;
    o = (Unk02003260A *) new (func_020038b0(data_020f1884)) Pokemon(&s, f);
    if (h == 1) {
        ((UnkStruct_020346f0 *) o)->func_020438e0();
    } else if (h == 2) {
        ((UnkStruct_020346f0 *) o)->func_020438b4(func_0205b688(i));
    }
    n = o->vfunc_1c();
    if (f->mUnk_1a38 != 0) {
        f->mUnk_1a38[n] = f->mUnk_1a38[n] & 1;
    }
    func_02007830(&a->mUnk_1c, o);
    return o;
}

Unk02003260A *func_0205ad54(Unk02059db8 *a, s32 b, s32 c, s32 d, Unk02040018E *e, s32 f, s32 g, s32 h) {
    Vec3 u = func_0205abc8_inline(e, c, d);
    Unk02040018S s;
    Unk02003260A *o;
    s32 n;
    u.y += h << 9;
    s.mUnk_00 = b;
    s.mUnk_04 = 0;
    s.mUnk_08 = 0;
    s.mUnk_0c.x = u.x;
    s.mUnk_0c.y = u.y;
    s.mUnk_0c.z = u.z;
    s.mUnk_18 = 0x3244;
    s.mUnk_1c = 0;
    s.mUnk_20 = 1;
    s.mUnk_24 = e->mUnk_08;
    s.mUnk_26 = f;
    s.mUnk_28 = 1;
    s.mUnk_2c = 0;
    s.mUnk_2a = 0;
    o = (Unk02003260A *) new (func_020038b0(data_020f1884)) Pokemon(&s, e);
    if (g == 1) {
        ((UnkStruct_020346f0 *) o)->func_02043890();
    } else if (g == 2) {
        ((UnkStruct_020346f0 *) o)->func_0204386c();
    }
    n = o->vfunc_1c();
    if (e->mUnk_1a38 != 0) {
        e->mUnk_1a38[n] = e->mUnk_1a38[n] & 1;
    }
    func_02007830(&a->mUnk_1c, o);
    return o;
}

Unk02003260A *func_0205ac88(Unk02059db8 *a, s32 b, s32 c, s32 d, Unk02040018E *e, s32 f, s32 g) {
    Unk02040018S s;
    Unk02003260A *o;
    s32 n;
    s.mUnk_00 = b;
    s.mUnk_04 = 0;
    s.mUnk_08 = 0;
    Vec3 u = func_0205abc8_inline(e, c, d);
    s.mUnk_0c.x = u.x;
    s.mUnk_0c.y = u.y;
    s.mUnk_0c.z = u.z;
    s.mUnk_18 = 0x3244;
    s.mUnk_1c = 0;
    s.mUnk_20 = 1;
    s.mUnk_24 = e->mUnk_08;
    s.mUnk_26 = f;
    s.mUnk_28 = 1;
    s.mUnk_2c = 0;
    s.mUnk_2a = 0;
    o = (Unk02003260A *) new (func_020038b0(data_020f1884)) Pokemon(&s, e);
    ((UnkStruct_020346f0 *) o)->func_0204371c(func_0205b688(g));
    n = o->vfunc_1c();
    if (e->mUnk_1a38 != 0) {
        e->mUnk_1a38[n] = e->mUnk_1a38[n] & 1;
    }
    func_02007830(&a->mUnk_1c, o);
    return o;
}

Unk02003260A *func_0205abc8(Unk02059db8 *a, s32 b, s32 c, s32 d, Unk02040018E *e, s32 f) {
    Unk02040018R s;
    Unk02003260A *o;
    if (func_02019408(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[data_020f18ac->mUnk_56e4]], b) == 0) {
        return 0;
    }
    s.mUnk_00 = b;
    Vec3 u = func_0205abc8_inline(e, c, d);
    s.mUnk_04 = u.x;
    s.mUnk_08 = u.y;
    s.mUnk_0c = u.z;
    s.mUnk_10 = e->mUnk_08;
    s.mUnk_12 = f;
    o = (Unk02003260A *) new (func_020038b0(data_020f1884)) UnkStruct_020b0264(&s, (Unk02003260C *) e, 0);
    func_02007830(&a->mUnk_1c, o);
    return o;
}

Unk02003260A *func_0205a898(Unk02059db8 *a, Unk02040018E *b, s32 c) {
    s32 v;
    s32 e;
    s32 f;
    s32 g;
    Unk02003260D s;
    Unk02059db8H *h;
    Unk02059db8B *k;
    Unk02003260A *o;
    if (a->mUnk_00 != 0) {
        v = 0;
        e = 0;
        f = 0;
        g = 0;
        if (data_020f18b8 != 0) {
            if (func_0201c184(data_020f18b8, &a->mUnk_00->mUnk_20) != 0) {
                g = 1;
            }
        }
        if (g != 0) {
            if (func_0201c184(data_020f18b8, &a->mUnk_00->mUnk_2c) != 0) {
                f = 1;
            }
        }
        if (f != 0) {
            if (func_0201c184(data_020f18b8, &a->mUnk_00->mUnk_38) != 0) {
                e = 1;
            }
        }
        if (e != 0) {
            if (func_0201c184(data_020f18b8, &a->mUnk_00->mUnk_44) != 0) {
                v = 1;
            }
        }
    } else if (a->mUnk_04 != 0) {
        v = 0;
        e = 0;
        f = 0;
        g = 0;
        if (data_020f18b8 != 0) {
            if (func_0201c184(data_020f18b8, &a->mUnk_04->mUnk_2c) != 0) {
                g = 1;
            }
        }
        if (g != 0) {
            if (func_0201c184(data_020f18b8, &a->mUnk_04->mUnk_38) != 0) {
                f = 1;
            }
        }
        if (f != 0) {
            if (func_0201c184(data_020f18b8, &a->mUnk_04->mUnk_44) != 0) {
                e = 1;
            }
        }
        if (e != 0) {
            if (func_0201c184(data_020f18b8, &a->mUnk_04->mUnk_50) != 0) {
                v = 1;
            }
        }
    } else {
        v = 0;
    }
    if (func_02007818(&a->mUnk_1c) == 0) {
        if (v != 0) {
            g = 0;
            if (a->mUnk_04 != 0) {
                g = a->mUnk_04->mUnk_12;
            }
            s.mUnk_04 = 2;
            s.mUnk_08 = 0;
            __clear(&s.mUnk_30, 12);
            s.mUnk_0c = s.mUnk_30;
            s.mUnk_00 = -1;
            s.mUnk_2a = -1;
            s.mUnk_2c = c;
            if (a->mUnk_00 != 0) {
                s.mUnk_28 = a->mUnk_00->mUnk_00;
                h = a->mUnk_00;
                Vec3 u = func_0205a898_inline(b, h->mUnk_08, h->mUnk_0c);
                s.mUnk_18.x = u.x;
                s.mUnk_18.y = u.y;
                s.mUnk_18.z = u.z;
            } else if (a->mUnk_04 != 0) {
                s.mUnk_28 = a->mUnk_04->mUnk_00;
                k = a->mUnk_04;
                Vec3 u = func_0205a898_inline(b, k->mUnk_0c, k->mUnk_0e);
                s.mUnk_18.x = u.x;
                s.mUnk_18.y = u.y;
                s.mUnk_18.z = u.z;
            } else {
                s.mUnk_28 = 1;
                s.mUnk_18.z = 0;
                s.mUnk_18.y = 0;
                s.mUnk_18.x = 0;
            }
            f = 0;
            if (a->mUnk_00 != 0) {
                f = a->mUnk_00->mUnk_10;
            } else if (a->mUnk_04 != 0) {
                f = a->mUnk_04->mUnk_10;
            }
            s.mUnk_24 = func_0205b654(f);
            if ((g & 0x80) != 0) {
                s.mUnk_08 = 2;
            }
            o = (Unk02003260A *) new (func_020038b0(data_020f1884)) Player((Unk02003260D *) &s, (Unk02003260C *) b);
            if (a->mUnk_04 != 0 && a->mUnk_04->mUnk_08 != 0) {
                o->mUnk_478 = a->mUnk_04->mUnk_08;
            }
            f = func_0201ad40(data_020f18b4, o);
            if (f == 0) {
                if (a->mUnk_00 != 0) {
                    f = a->mUnk_00->mUnk_1c;
                }
                if (a->mUnk_04 != 0) {
                    f = a->mUnk_04->mUnk_28;
                }
            }
            if (f > 0) {
                func_02002770(data_020f1884, (Unk02002708 *) o, f);
            }
            if ((g & 4) != 0) {
                o->mUnk_2fc = 1;
            }
            if ((g & 0x100) != 0) {
                o->mUnk_418 |= 0x200000;
            }
            if ((g & 0x40) != 0) {
                ((UnkStruct_02007bc4 *) o)->func_0200820c(0);
            }
            a->mUnk_16 = o->mUnk_478;
            a->mUnk_18 = f;
            func_02007830(&a->mUnk_1c, o);
            func_02003810(data_020f1884, (s32) o);
            return o;
        }
    } else if (v == 0) {
        if (func_02007818(&a->mUnk_1c) != 0) {
            o = func_02007818(&a->mUnk_1c) != 0 ? a->mUnk_1c.mUnk_00 : 0;
            if (o->vfunc_34() == -1) {
                o = func_02007818(&a->mUnk_1c) != 0 ? a->mUnk_1c.mUnk_00 : 0;
                if (o != 0) {
                    o->vfunc_04();
                }
                func_02007830(&a->mUnk_1c, 0);
            }
        }
    }
    return 0;
}

#pragma thumb off
