#include "main/code_020b5504.h"
#include "main/code_020b51f8.h"
#include "main/code_020b62ac.h"

#pragma thumb off

Unk020b5504B *func_020b5958(Unk020b567c *a, u32 b) {
    Unk020b5214B *x = a->mUnk_2814.mUnk_08;
    Unk020b5214B *y;
    Unk020b5504B *p;

    if (x == 0) {
        return 0;
    }
    func_020b54bc(x);
    y = func_020b5354(&a->mUnk_2824, x, b, 16);
    if (y == 0) {
        func_020b5354(&a->mUnk_2814, x, 1, 1);
        return 0;
    }
    p = a->mUnk_0008;
    a->mUnk_0008 = p->mUnk_0c;
    if (a->mUnk_0008 != 0) {
        a->mUnk_0008->mUnk_08 = 0;
    }
    func_020b64ec(p, y);
    p->mUnk_0c = a->mUnk_0000;
    if (a->mUnk_0000 != 0) {
        a->mUnk_0000->mUnk_08 = p;
    }
    p->mUnk_08 = 0;
    a->mUnk_0000 = p;
    return p;
}

Unk020b5504B *func_020b589c(Unk020b567c *a, u32 b) {
    Unk020b5214B *x = a->mUnk_2814.mUnk_08;
    Unk020b5214B *y;
    Unk020b5504B *p;

    if (x == 0) {
        return 0;
    }
    func_020b54bc(x);
    y = func_020b5214(&a->mUnk_2824, x, b, 16);
    if (y == 0) {
        func_020b5354(&a->mUnk_2814, x, 1, 1);
        return 0;
    }
    p = a->mUnk_0008;
    a->mUnk_0008 = p->mUnk_0c;
    if (a->mUnk_0008 != 0) {
        a->mUnk_0008->mUnk_08 = 0;
    }
    func_020b64ec(p, y);
    p->mUnk_0c = a->mUnk_0000;
    if (a->mUnk_0000 != 0) {
        a->mUnk_0000->mUnk_08 = p;
    }
    p->mUnk_08 = 0;
    a->mUnk_0000 = p;
    return p;
}
#pragma thumb on

#pragma thumb off

void func_020b5848(Unk020b567c *a, Unk020b5504B *b) {
    Unk020b5504B *p = b->mUnk_0c;
    if (p != 0) {
        p->mUnk_08 = b->mUnk_08;
    }
    p = b->mUnk_08;
    if (p != 0) {
        p->mUnk_0c = b->mUnk_0c;
    }
    if (a->mUnk_0000 == b) {
        a->mUnk_0000 = b->mUnk_0c;
    }
    b->mUnk_0c = a->mUnk_000c;
    if (b->mUnk_0c != 0) {
        b->mUnk_0c->mUnk_08 = b;
    }
    b->mUnk_08 = 0;
    a->mUnk_000c = b;
}
#pragma thumb on

#pragma thumb off

Unk020b5504B *func_020b578c(Unk020b567c *a, u32 b) {
    Unk020b5214B *x = a->mUnk_2814.mUnk_08;
    Unk020b5214B *y;
    Unk020b5504B *p;

    if (x == 0) {
        return 0;
    }
    func_020b54bc(x);
    y = func_020b5354(&a->mUnk_2834, x, b, 16);
    if (y == 0) {
        func_020b5354(&a->mUnk_2814, x, 1, 1);
        return 0;
    }
    p = a->mUnk_0008;
    a->mUnk_0008 = p->mUnk_0c;
    if (a->mUnk_0008 != 0) {
        a->mUnk_0008->mUnk_08 = 0;
    }
    func_020b64ec(p, y);
    p->mUnk_0c = a->mUnk_0004;
    if (a->mUnk_0004 != 0) {
        a->mUnk_0004->mUnk_08 = p;
    }
    p->mUnk_08 = 0;
    a->mUnk_0004 = p;
    return p;
}

Unk020b5504B *func_020b56d0(Unk020b567c *a, u32 b) {
    Unk020b5214B *x = a->mUnk_2814.mUnk_08;
    Unk020b5214B *y;
    Unk020b5504B *p;

    if (x == 0) {
        return 0;
    }
    func_020b54bc(x);
    y = func_020b5214(&a->mUnk_2834, x, b, 16);
    if (y == 0) {
        func_020b5354(&a->mUnk_2814, x, 1, 1);
        return 0;
    }
    p = a->mUnk_0008;
    a->mUnk_0008 = p->mUnk_0c;
    if (a->mUnk_0008 != 0) {
        a->mUnk_0008->mUnk_08 = 0;
    }
    func_020b64ec(p, y);
    p->mUnk_0c = a->mUnk_0004;
    if (a->mUnk_0004 != 0) {
        a->mUnk_0004->mUnk_08 = p;
    }
    p->mUnk_08 = 0;
    a->mUnk_0004 = p;
    return p;
}
#pragma thumb on

#pragma thumb off

void func_020b567c(Unk020b567c *a, Unk020b5504B *b) {
    Unk020b5504B *p = b->mUnk_0c;
    if (p != 0) {
        p->mUnk_08 = b->mUnk_08;
    }
    p = b->mUnk_08;
    if (p != 0) {
        p->mUnk_0c = b->mUnk_0c;
    }
    if (a->mUnk_0004 == b) {
        a->mUnk_0004 = b->mUnk_0c;
    }
    b->mUnk_0c = a->mUnk_000c;
    if (b->mUnk_0c != 0) {
        b->mUnk_0c->mUnk_08 = b;
    }
    b->mUnk_08 = 0;
    a->mUnk_000c = b;
}
#pragma thumb on

#pragma thumb off

void func_020b5600(Unk020b5504 *a, u32 b, u32 c) {
    func_020b55d0(a);
    if (a->mUnk_2824.mUnk_08 != 0) {
        func_020b51f8(&a->mUnk_2824);
    }
    a->mUnk_2824.mUnk_00 = 16;
    a->mUnk_2824.mUnk_04 = b;
    if (a->mUnk_2834.mUnk_08 != 0) {
        func_020b51f8(&a->mUnk_2834);
    }
    a->mUnk_2834.mUnk_00 = 16;
    a->mUnk_2834.mUnk_04 = c;
    func_020b5504(a);
}

void func_020b55d0(Unk020b5504 *a) {
    while (a->mUnk_000c != 0 || a->mUnk_0010 != 0) {
        func_020b5530(a);
    }
}

void func_020b5530(Unk020b5504 *a) {
    Unk020b5504B *b;
    Unk020b5504B *c;
    b = a->mUnk_0010;
    if (b != 0) {
        do {
            c = b->mUnk_0c;
            if (b->mUnk_04 != 0) {
                func_020b54bc(b->mUnk_04);
                func_020b5354(&a->mUnk_2814, b->mUnk_04, 1, 1);
            }
            func_020b64ec(b, 0);
            b->mUnk_0c = a->mUnk_0008;
            if (a->mUnk_0008 != 0) {
                a->mUnk_0008->mUnk_08 = b;
            }
            b->mUnk_08 = 0;
            a->mUnk_0008 = b;
            b = c;
        } while (c != 0);
    }
    a->mUnk_0010 = a->mUnk_000c;
    a->mUnk_000c = 0;
}

void func_020b5504(Unk020b5504 *a) {
    func_020b51f8(&a->mUnk_2824);
    func_020b51f8(&a->mUnk_2834);
}
#pragma thumb on
