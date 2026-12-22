#include "main/code_020b51f8.h"
#include "main/code_020b20e8.h"
#include "main/code_02096248.h"

#pragma thumb off

Unk020b5214B *func_020b54bc(Unk020b5214B *a) {
    Unk020b5214B *p = a->mUnk_08;
    Unk020b5214 *o = a->mUnk_10;
    if (p != 0) {
        p->mUnk_0c = a->mUnk_0c;
    }
    p = a->mUnk_0c;
    if (p != 0) {
        p->mUnk_08 = a->mUnk_08;
    }
    if (o->mUnk_08 == a) {
        o->mUnk_08 = a->mUnk_0c;
    }
    if (o->mUnk_0c == a) {
        o->mUnk_0c = a->mUnk_08;
    }
    return a;
}
#pragma thumb on

#pragma optimize_for_size off
#pragma thumb off

static inline void func_020b5214_inline(Unk020b5214B *b, u32 e, u32 c, Unk020b5214B *r, Unk020b5214 *a) {
    b->mUnk_00 = e;
    b->mUnk_04 = c;
    b->mUnk_08 = r;
    b->mUnk_0c = r != 0 ? r->mUnk_0c : a->mUnk_08;
    b->mUnk_10 = a;
}

Unk020b5214B *func_020b5354(Unk020b5214 *a, Unk020b5214B *b, u32 c, u32 d) {
    Unk020b5214B *p;
    Unk020b5214B *q;
    u32 e;
    s32 f;
    e = a->mUnk_00;
    if (d != 0) {
        u32 g = d - e % d;
        if (g < d) {
            e += g;
        }
    }
    p = a->mUnk_08;
    if (p == 0) {
        f = a->mUnk_04 - e;
        if (f > 0 && (u32) f >= c) {
            p = 0;
        } else {
            return 0;
        }
    } else {
        f = p->mUnk_00 - e;
        if (f > 0 && (u32) f >= c) {
            p = 0;
        } else {
            while (p != 0) {
                e = p->mUnk_00 + p->mUnk_04;
                if (d != 0) {
                    u32 g = d - e % d;
                    if (g < d) {
                        e += g;
                    }
                }
                q = p->mUnk_0c;
                if (q != 0) {
                    f = q->mUnk_00 - e;
                } else {
                    f = a->mUnk_04 - e;
                }
                if (f > 0 && (u32) f >= c) {
                    break;
                }
                p = q;
            }
            if (p == 0) {
                return 0;
            }
        }
    }
    if (b == 0) {
        b = (Unk020b5214B *) ::operator new(20);
    } else {
        b = new (b) Unk020b5214B;
    }
    func_020b5214_inline(b, e, c, p, a);
    if (b->mUnk_08 != 0) {
        b->mUnk_08->mUnk_0c = b;
    } else {
        a->mUnk_08 = b;
    }
    if (b->mUnk_0c != 0) {
        b->mUnk_0c->mUnk_08 = b;
    } else {
        a->mUnk_0c = b;
    }
    return b;
}

Unk020b5214B *func_020b5214(Unk020b5214 *a, Unk020b5214B *b, u32 c, u32 d) {
    Unk020b5214B *r;
    Unk020b5214B *p;
    Unk020b5214B *q;
    u32 e;
    s32 f;
    e = a->mUnk_04 - c;
    if (d != 0) {
        e -= e % d;
    }
    if (a->mUnk_08 == 0) {
        f = e - a->mUnk_00;
        if (f >= 0) {
            r = 0;
        } else {
            return 0;
        }
    } else {
        p = a->mUnk_0c;
        f = e - (p->mUnk_00 + p->mUnk_04);
        if (f >= 0) {
            r = p;
        } else {
            while (p != 0) {
                e = p->mUnk_00 - c;
                if (d != 0) {
                    e -= e % d;
                }
                q = p->mUnk_08;
                if (q != 0) {
                    f = e - (q->mUnk_00 + q->mUnk_04);
                } else {
                    f = e - a->mUnk_00;
                }
                if (f >= 0) {
                    r = q;
                    break;
                }
                p = q;
            }
            if (p == 0) {
                return 0;
            }
        }
    }
    if (b == 0) {
        b = (Unk020b5214B *) ::operator new(20);
    } else {
        b = new (b) Unk020b5214B;
    }
    func_020b5214_inline(b, e, c, r, a);
    if (b->mUnk_08 != 0) {
        b->mUnk_08->mUnk_0c = b;
    } else {
        a->mUnk_08 = b;
    }
    if (b->mUnk_0c != 0) {
        b->mUnk_0c->mUnk_08 = b;
    } else {
        a->mUnk_0c = b;
    }
    return b;
}
#pragma thumb on

#pragma thumb off

void func_020b51f8(Unk020b51f8 *a) {
    Unk020b51f8B *p = a->mUnk_08;
    if (p != 0) {
        do {
            p = p->mUnk_0c;
        } while (p != 0);
    }
}
#pragma thumb on
