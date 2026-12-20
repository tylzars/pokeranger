#include "main/code_0200cd7c.h"
#include "main/code_02014158.h"
#include "main/code_02002e6c.h"

#pragma thumb off

void func_0200cd7c(UnkStruct_02007bc4 *a) {
    Vec3 v;
    Vec3 w;
    if (a->vfunc_18c() != 255 && a->mUnk_48c == 2) {
        if (a->mUnk_564 == 0) {
            u8 c = a->mUnk_612;
            v = *a->vfunc_130();
            Vec3 *q = (Vec3 *) &a->mUnk_390;
            w = *q;
            func_020b141c(&v, &w);
            if (func_020b126c(&v) > 1024) {
                c = 0;
            }
            if (c != 0) {
                if (a->mUnk_566 != 0) {
                    a->mUnk_565 = a->mUnk_565 + 1;
                }
                a->mUnk_566 = 5;
                if (a->mUnk_565 > 60) {
                    a->mUnk_564 = 1;
                    a->mUnk_566 = 10;
                }
            } else if (a->mUnk_566 != 0) {
                a->mUnk_566 = a->mUnk_566 - 1;
                if (a->mUnk_566 == 0) {
                    a->mUnk_565 = 0;
                }
            }
        } else {
            if (a->mUnk_566 != 0) {
                a->mUnk_566 = a->mUnk_566 - 1;
            }
            if (a->mUnk_566 == 0) {
                if (func_020587c8(&a->mUnk_2fc, a->vfunc_130()) != 0) {
                    a->mUnk_564 = 0;
                    a->mUnk_565 = 0;
                    a->mUnk_566 = 0;
                } else {
                    a->mUnk_566 = 10;
                }
            }
        }
    }
}

// non-matching: regs, order: the result of the vfunc_18c call is copied to r3 (movs r3, r0) and compared with r3
// against an mvn r0 constant, at both call sites; the compare is r0 against an mvn r1 constant
void func_0200cedc(UnkStruct_02007bc4 *a) {
    s32 x;
    s32 y;
    if (a->mUnk_750 == 4) {
        func_02005530(a, 0);
    }
    if (a->mUnk_48c == 1) {
        s32 r = a->vfunc_18c();
        if (r == 0) {
            if (a->mUnk_750 == 4) {
                y = 0;
                x = 0;
            } else {
                ((Unk0200cd7cA *) &a->mUnk_490)->vfunc_2(a);
                x = ((Unk0200cd7cA *) &a->mUnk_490)->vfunc_3();
                y = ((Unk0200cd7cA *) &a->mUnk_490)->vfunc_4();
            }
            if (a->mUnk_5fa != 0) {
                if (a->mUnk_6e6 == 0) {
                    x = ((Unk0200cd7cA *) &a->mUnk_490)->vfunc_4();
                    y = -((Unk0200cd7cA *) &a->mUnk_490)->vfunc_3();
                } else if (a->mUnk_6e6 == 1) {
                    x = -((Unk0200cd7cA *) &a->mUnk_490)->vfunc_3();
                    y = -((Unk0200cd7cA *) &a->mUnk_490)->vfunc_4();
                } else if (a->mUnk_6e6 == 2) {
                    x = -((Unk0200cd7cA *) &a->mUnk_490)->vfunc_4();
                    y = ((Unk0200cd7cA *) &a->mUnk_490)->vfunc_3();
                }
            }
            a->mUnk_3fc = x;
            a->mUnk_400 = y;
        } else if (r == -1) {
            a->mUnk_3fc = 0;
            a->mUnk_400 = 0;
        } else {
            func_0201417c(((Unk0200cd7cA *) &a->mUnk_490), a, a->mUnk_558, r);
            a->mUnk_3fc = ((Unk0200cd7cA *) &a->mUnk_490)->vfunc_3();
            a->mUnk_400 = ((Unk0200cd7cA *) &a->mUnk_490)->vfunc_4();
        }
    } else if (a->mUnk_48c == 2 && a->mUnk_558 != -1) {
        s32 r = a->vfunc_18c();
        if (r == 0) {
            a->mUnk_3fc = 0;
            a->mUnk_400 = 0;
        } else if (r == -1) {
            a->mUnk_3fc = 0;
            a->mUnk_400 = 0;
        } else {
            func_0201417c(((Unk0200cd7cA *) &a->mUnk_490), a, a->mUnk_558, r);
            a->mUnk_3fc = ((Unk0200cd7cA *) &a->mUnk_490)->vfunc_3();
            a->mUnk_400 = ((Unk0200cd7cA *) &a->mUnk_490)->vfunc_4();
        }
    } else {
        a->mUnk_4b8 = 1;
        a->mUnk_3fc = 0;
        a->mUnk_400 = 0;
    }
}

s32 Unk0200cd7cA::vfunc_4() {
    return mUnk_0c;
}

s32 Unk0200cd7cA::vfunc_3() {
    return mUnk_08;
}

void func_0200d140(UnkStruct_02007bc4 *a) {
    u8 e;
    s32 c;
    s32 d;
    Vec3 v;
    Vec3 w;
    if (a->mUnk_48c == 2) {
        if (a->mUnk_418 & 0x80000) {
            a->mUnk_2bc[1] = 1;
        } else {
            a->mUnk_2bc[1] = 32;
        }
        if (a->mUnk_2bf & 1) {
            e = 1;
        } else {
            e = 0;
        }
        if (a->mUnk_418 & 0x40000000) {
            c = 0;
        } else if (a->vfunc_18c() != 255) {
            c = 0;
        } else {
            Vec3 *q = (Vec3 *) &a->mUnk_390;
            v = *q;
            w = *a->vfunc_130();
            func_020b141c(&v, &w);
            c = func_020b126c(&v) < 512;
        }
        if (c != 0) {
            if (e == 0 && a->mUnk_464 == 0) {
                a->mUnk_2bf = a->mUnk_2bf | 1;
            }
        } else if (e != 0) {
            a->mUnk_2bf = a->mUnk_2bf & ~1;
        }
    }
}
