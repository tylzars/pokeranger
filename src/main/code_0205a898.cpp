#include "main/code_0205a898.h"
#include "main/code_020140c8.h"
#include "main/code_0201a654.h"
#include "main/code_02002770.h"
#include "main/code_02002e90.h"
#include "main/code_02012ef4.h"
#include "main/code_02019288.h"
#include "main/code_0202d20c.h"
#include "main/code_0204307c.h"
#include "main/code_020346f0.h"
#include "main/code_020438b4.h"
#include "main/code_0204386c.h"
#include "main/code_02040018.h"
#include "main/code_02095a88.h"
#include "main/code_02058918.h"
#include "main/code_0205611c.h"
#include "main/code_02007818.h"
#include "main/code_020d93b4.h"
#include "main/code_0201c184.h"
#include "main/code_0205ed84.h"
#include "main/code_0205f778.h"
#include "main/code_0205f738.h"
#include "main/code_0206a390.h"
#include "main/code_0206a318.h"
#include "main/code_020b2bb8.h"
#include "main/code_02096248.h"
#include "main/code_02053f40.h"
#include "main/code_020b132c.h"
#include "main/code_02017a30.h"
#include "main/code_020194b0.h"
#include "main/code_0204efa8.h"
#include "main/code_02059db8.h"
#include "main/code_02002970.h"
#include "main/code_02007bc4.h"
#include "main/code_02003e88.h"
#include "main/code_020af688.h"
#include "main/code_02006e80.h"

#pragma thumb on

inline UnkStruct_0205bf34::~UnkStruct_0205bf34() {}

// non-matching: size, frame: the flag set by the test at +0x38 should be in r4 and the one set by the test at +0x44 in
// the stack slot at sp+8; here they are swapped and the stack slots shift by 4; 4 bytes smaller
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
        e = 0;
        v = e;
        f = e;
        g = e;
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
        e = 0;
        v = e;
        f = e;
        g = e;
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
            func_020d93b4(&s.mUnk_30, 12);
            s.mUnk_0c = s.mUnk_30;
            s.mUnk_00 = -1;
            s.mUnk_2a = -1;
            s.mUnk_2c = c;
            if (a->mUnk_00 != 0) {
                s.mUnk_28 = a->mUnk_00->mUnk_00;
                h = a->mUnk_00;
                Vec3 t = b->mUnk_19ec;
                t.x += h->mUnk_08 << 9;
                t.z += h->mUnk_0c << 9;
                Vec3 u = t;
                s.mUnk_18.x = u.x;
                s.mUnk_18.y = u.y;
                s.mUnk_18.z = u.z;
            } else if (a->mUnk_04 != 0) {
                s.mUnk_28 = a->mUnk_04->mUnk_00;
                k = a->mUnk_04;
                Vec3 t = b->mUnk_19ec;
                t.x += k->mUnk_0c << 9;
                t.z += k->mUnk_0e << 9;
                Vec3 u = t;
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
            o = (Unk02003260A *) new (func_020038b0(data_020f1884))
                UnkStruct_02012c6c((Unk02003260D *) &s, (Unk02003260C *) b);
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

static inline Vec3 func_0205abc8_inline(Unk02040018E *e, s32 c, s32 d) {
    Vec3 t = e->mUnk_19ec;
    t.x += c << 9;
    t.z += d << 9;
    return t;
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
    o = func_020038b0(data_020f1884);
    if (o != 0) {
        o = func_0202d20c(o, &s, e);
    }
    func_0204371c((UnkStruct_020346f0 *) o, func_0205b688(g));
    n = o->vfunc_1c();
    if (e->mUnk_1a38 != 0) {
        e->mUnk_1a38[n] = e->mUnk_1a38[n] & 1;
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
    o = func_020038b0(data_020f1884);
    if (o != 0) {
        o = func_0202d20c(o, &s, e);
    }
    if (g == 1) {
        func_02043890((UnkStruct_020346f0 *) o);
    } else if (g == 2) {
        func_0204386c((UnkStruct_020346f0 *) o);
    }
    n = o->vfunc_1c();
    if (e->mUnk_1a38 != 0) {
        e->mUnk_1a38[n] = e->mUnk_1a38[n] & 1;
    }
    func_02007830(&a->mUnk_1c, o);
    return o;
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
    o = func_020038b0(data_020f1884);
    if (o != 0) {
        o = func_0202d20c(o, &s, f);
    }
    if (h == 1) {
        func_020438e0((UnkStruct_020346f0 *) o);
    } else if (h == 2) {
        func_020438b4((UnkStruct_020346f0 *) o, func_0205b688(i));
    }
    n = o->vfunc_1c();
    if (f->mUnk_1a38 != 0) {
        f->mUnk_1a38[n] = f->mUnk_1a38[n] & 1;
    }
    func_02007830(&a->mUnk_1c, o);
    return o;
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
        o = func_020038b0(data_020f1884);
        if (o != 0) {
            o = (Unk02003260A *) func_02094888(o, &s, e);
        }
        func_02007830(&a->mUnk_1c, o);
        return o;
    }
    return 0;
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

void func_0205b10c(Unk02059db8 *a, Unk02059db8E *b, Unk02059db8D *c, UnkStruct_020519cc *d, s32 e) {
    b->mUnk_08.mUnk_08[c->mUnk_0c].mUnk_04 = 1;
    a->mUnk_12 = func_02056650((Unk02048accD *) data_020f44d0, c->mUnk_0c);
}

Vec3 func_0205b12c(s32 a) {
    return data_020f18ac->mUnk_60dc[a].mUnk_04;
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

Unk02059db8 *func_0205b184(Unk02059db8 *a, Unk02059db8E *b, Unk02059db8B *c, UnkStruct_020519cc *d, s32 e) {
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
                        func_02043198((UnkStruct_020346f0 *) o, 0);
                    } else if ((c->mUnk_12 & 0x20) != 0) {
                        func_02043198((UnkStruct_020346f0 *) o, 1);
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

Unk02059db8 *func_0205b38c(Unk02059db8 *a, Unk02059db8E *b, Unk02059db8H *c, UnkStruct_020519cc *d, s32 e) {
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

Unk02059db8 *func_0205b3ec(Unk02059db8 *a, Unk02059db8E *b, Unk02059db8D *c, UnkStruct_020519cc *d, s32 e) {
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
                    func_02043198((UnkStruct_020346f0 *) o, 0);
                } else if (p->mUnk_08 == 1) {
                    func_02043198((UnkStruct_020346f0 *) o, 1);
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

void func_0205b5cc(Unk02059db8 *a, Unk02059db8E *b, UnkStruct_020519cc *c, s32 d) {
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

s32 func_0205b5fc(Unk02059db8 *a, UnkStruct_020519cc *b, s32 c, s32 d) {
    Vec3 u = func_0205abc8_inline((Unk02040018E *) b, c, d);
    if (b->vfunc_13(&u) == 0) {
        a->mUnk_0d = 0;
        return 0;
    }
    return 1;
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

s32 func_0205b688(s32 a) {
    if (a < 0 || a > 7) {
        a = 4;
    }
    return data_020ddb08[a];
}

UnkStruct_0205b6a0::~UnkStruct_0205b6a0() {}

void UnkStruct_0205b6a0::func_v5() {}

s32 UnkStruct_0205b6a0::func_0205b6d4() {
    if (mUnk_88[0].mUnk_00 == 0) {
        return 1;
    }
    return 0;
}

s32 UnkStruct_0205b6a0::func_0205b6e4() {
    if (mUnk_88[0].mUnk_00 == 1) {
        return 1;
    }
    return 0;
}

s32 UnkStruct_0205b6a0::func_0205b6f4() {
    if (mUnk_88[0].mUnk_00 == 2) {
        return 1;
    }
    return 0;
}

UnkStruct_0205b704::~UnkStruct_0205b704() {}

void UnkStruct_0205dbd4::func_v27(s32 a) {}

UnkStruct_0205b738::~UnkStruct_0205b738() {}

UnkStruct_0205b798::~UnkStruct_0205b798() {}

void UnkStruct_0205dbd4::func_v6(s32 a) {
    mUnk_04 = a;
}

void UnkStruct_0205dbd4::func_v7(s32 a) {
    mUnk_05 = a;
}

void UnkStruct_0205dbd4::func_v8(s32 a) {
    mUnk_06 = a;
}

void UnkStruct_0205dbd4::func_v11(Vec3 *a) {
    mUnk_3c = a->x;
    mUnk_40 = a->y;
    mUnk_44 = a->z;
}

void UnkStruct_0205dbd4::func_v12(s32 a) {
    mUnk_48 = a;
}

Vec3 *UnkStruct_0205dbd4::func_v13() {
    return (Vec3 *) &mUnk_3c;
}

s32 UnkStruct_0205dbd4::func_v14() {
    return mUnk_48;
}

Unk02003260A *UnkStruct_0205dbd4::func_v26() {
    return 0;
}

void UnkStruct_0205dbd4::func_v29(s32 a) {}

void UnkStruct_0205dbd4::func_v30(s32 a) {}

void UnkStruct_0205dbd4::func_v31(s32 a) {}

void UnkStruct_0205dbd4::func_v32(s32 a) {}

void UnkStruct_0205b798::func_v5() {
    UnkStruct_0205bc3c::func_v5();
}

void UnkStruct_0205b798::func_v4() {
    Vec3 v;
    Unk0206a318C d;
    UnkStruct_0205dbd4::func_v4();
    UnkStruct_0205bc3c::func_v4();
    if (mUnk_05 == 0 && mUnk_04 == 0) {
        if (mUnk_a4 > 0) {
            mUnk_a4 = mUnk_a4 - 1;
        } else {
            Vec3 *p = mUnk_08->vfunc_15();
            s32 x;
            s32 y;
            v.x = p->x;
            v.y = p->y;
            v.z = p->z;
            x = func_020b2bb8((Unk020b2bfc *) &data_020f44bc->mUnk_04, 0x100);
            y = func_020b2bb8((Unk020b2bfc *) &data_020f44bc->mUnk_04, 0xc0);
            v.x += x << 9;
            v.z += y << 9;
            func_0206f048(&d, func_0206a390(&mUnk_08->mUnk_19b0, 0x143, 0, &v, 0, 0, 0xffff, 0, 0, 6));
            mUnk_a4 = 30;
        }
    }
}

void UnkStruct_0205b798::func_v3(Unk0205dbd4A *a) {
    UnkStruct_0205bc3c::func_v3(a);
    mUnk_9c = *(u8 *) ((u8 *) a + 0x50);
    mUnk_a0 = *(s32 *) ((u8 *) a + 0x54);
    u8 c = mUnk_9c;
    Unk0205f738 *t = &mUnk_08->mUnk_374;
    t->mUnk_48 = c;
    if (c != 0) {
        func_0205fbfc((Unk0205f778D *) ((u8 *) t + 0x408));
    } else {
        func_0205fbf4((Unk0205f778D *) ((u8 *) t + 0x408));
    }
}

void UnkStruct_0205b798::func_v2(Unk0205dbd4A *a) {
    UnkStruct_0205bc3c::func_v2(a);
    *(u8 *) ((u8 *) a + 0x50) = mUnk_9c;
    *(s32 *) ((u8 *) a + 0x54) = mUnk_a0;
}

UnkStruct_0205b798::UnkStruct_0205b798(Unk02040018E *a, s32 b, s32 c, u8 d) : UnkStruct_0205bc3c(a, b, c) {
    UnkStruct_020555a8 *p;
    UnkStruct_020555a8 *q;
    mUnk_9c = d;
    mUnk_a0 = 0x1000;
    mUnk_a4 = 0;
    p = a->mUnk_19dc;
    q = a->mUnk_19e0;
    if (p != 0) {
        p->mUnk_8c = 8;
        p->mUnk_90 = 2;
        p->mUnk_94 = 1;
    }
    if (q != 0) {
        q->mUnk_8c = 8;
        q->mUnk_90 = 2;
        q->mUnk_94 = 1;
    }
    if (d != 0) {
        Unk0205f738 *t = &mUnk_08->mUnk_374;
        t->mUnk_48 = 1;
        func_0205fbfc((Unk0205f778D *) ((u8 *) t + 0x408));
    }
}

void UnkStruct_0205bc3c::func_v5() {}

void UnkStruct_0205bc3c::func_v4() {
    UnkStruct_0205dbd4::func_v4();
    if (mUnk_05 == 0 && mUnk_04 == 0 && mUnk_80 != 0) {
        mUnk_88 = mUnk_88 + mUnk_84;
        func_0205ee84(mUnk_98, mUnk_88);
        func_0205ba44();
        if ((mUnk_98->mUnk_2c & 1) != 0) {
            mUnk_80 = 0;
        }
    }
}

void UnkStruct_0205bc3c::func_0205ba44() {
    Vec3 a = mUnk_08->mUnk_19ec;
    Vec3 b = *func_0205ee28(mUnk_98);
    Vec3 c;
    Vec3 e;
    Unk02017a30 *p;
    a.x += b.x;
    a.z += b.y;
    mUnk_8c = a.x;
    mUnk_90 = a.y;
    mUnk_94 = a.z;
    p = &data_020f18ac->mUnk_60dc[data_020f18ac->mUnk_56e4];
    Vec3 *q = &p->mUnk_04;
    c.x = p->mUnk_04.x;
    c.y = q->y;
    c.z = q->z;
    Vec3 d = mUnk_08->mUnk_19ec;
    e.x = d.x;
    e.y = d.y;
    e.z = d.z;
    func_020b141c(&c, &e);
    func_0205ef9c(mUnk_98, &c);
}

void UnkStruct_0205bc3c::func_0205bafc(s32 a) {
    Unk0205ed84 *p = mUnk_98;
    p->mUnk_10 = a;
    p->mUnk_04 = p->mUnk_00->mUnk_00[p->mUnk_10];
    p->mUnk_08 = p->mUnk_04->mUnk_00;
    p->mUnk_2c = 0;
    p->mUnk_38.x = p->mUnk_08->mUnk_04;
    p->mUnk_38.y = p->mUnk_08->mUnk_08;
    p->mUnk_38.z = 0;
}

void UnkStruct_0205bc3c::func_v28(s32 a) {
    mUnk_84 = mUnk_84 - (a << 11);
    if (mUnk_84 < 0x1000) {
        mUnk_84 = 0x1000;
    }
}

void UnkStruct_0205bc3c::func_v27(s32 a) {
    mUnk_84 = mUnk_84 + (a << 11);
    if (mUnk_84 > 0x3000) {
        mUnk_84 = 0x3000;
    }
}

s32 UnkStruct_0205bc3c::func_v9(UnkStruct_02053f40 *a, s32 b) {
    if (mUnk_80 != 0) {
        func_0205ee84(mUnk_98, mUnk_88);
        func_0205ba44();
        a->func_02053aa0((s32) &mUnk_8c, b);
        return 1;
    }
    return 0;
}

void UnkStruct_0205bc3c::func_v3(Unk0205dbd4A *a) {
    UnkStruct_0205dbd4::func_v3(a);
    mUnk_80 = *(u8 *) ((u8 *) a + 0x50);
    mUnk_84 = *(s32 *) ((u8 *) a + 0x54);
    mUnk_88 = *(s32 *) ((u8 *) a + 0x58);
    mUnk_8c = *(s32 *) ((u8 *) a + 0x5c);
    mUnk_90 = *(s32 *) ((u8 *) a + 0x60);
    mUnk_94 = *(s32 *) ((u8 *) a + 0x64);
}

void UnkStruct_0205bc3c::func_v2(Unk0205dbd4A *a) {
    UnkStruct_0205dbd4::func_v2(a);
    *(u8 *) ((u8 *) a + 0x50) = mUnk_80;
    *(s32 *) ((u8 *) a + 0x54) = mUnk_84;
    *(s32 *) ((u8 *) a + 0x58) = mUnk_88;
    *(s32 *) ((u8 *) a + 0x5c) = mUnk_8c;
    *(s32 *) ((u8 *) a + 0x60) = mUnk_90;
    *(s32 *) ((u8 *) a + 0x64) = mUnk_94;
}

UnkStruct_0205bc3c::~UnkStruct_0205bc3c() {
    func_020b20cc(mUnk_98);
}

UnkStruct_0205bc3c::UnkStruct_0205bc3c(Unk02040018E *a, s32 b, s32 c) : UnkStruct_0205dbd4(a) {
    Unk02096248B *p;
    mUnk_80 = 0;
    p = func_020b2118(0x44);
    if (p != 0) {
        p = (Unk02096248B *) func_0205efb0((Unk0205ed84 *) p, (UnkStruct_020519cc *) a);
    }
    mUnk_98 = (Unk0205ed84 *) p;
    func_0205bafc(b);
    func_0205ba44();
    mUnk_84 = c;
    mUnk_80 = 1;
    mUnk_88 = 0;
}

UnkStruct_0205bd04::UnkStruct_0205bd04(Unk02040018E *a) : UnkStruct_0205b704(a), UnkStruct_0205bf34(a, 1) {}

void UnkStruct_0205b738::func_v4() {
    UnkStruct_0205dbd4::func_v4();
}

UnkStruct_0205b738::UnkStruct_0205b738(Unk02040018E *a) : UnkStruct_0205dbd4(a), UnkStruct_0205bf34(a, 5) {}
