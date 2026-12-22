#include "main/code_0200cd7c.h"
#include "main/code_02014158.h"
#include "main/code_02002e6c.h"

#pragma thumb off

void UnkStruct_02007bc4::func_0200d140() {
    u8 e;
    s32 c;
    s32 d;
    Vec3 v;
    Vec3 w;
    if (mUnk_48c == 2) {
        if (mUnk_418 & 0x80000) {
            mUnk_2bc[1] = 1;
        } else {
            mUnk_2bc[1] = 32;
        }
        if (mUnk_2bf & 1) {
            e = 1;
        } else {
            e = 0;
        }
        if (mUnk_418 & 0x40000000) {
            c = 0;
        } else if (vfunc_18c() != 255) {
            c = 0;
        } else {
            Vec3 *q = (Vec3 *) &mUnk_390;
            v = *q;
            w = *vfunc_130();
            func_020b141c(&v, &w);
            c = func_020b126c(&v) < 512;
        }
        if (c != 0) {
            if (e == 0 && mUnk_464 == 0) {
                mUnk_2bf = mUnk_2bf | 1;
            }
        } else if (e != 0) {
            mUnk_2bf = mUnk_2bf & ~1;
        }
    }
}

s32 Unk0200cd7cA::vfunc_3() {
    return mUnk_08;
}

s32 Unk0200cd7cA::vfunc_4() {
    return mUnk_0c;
}

void UnkStruct_02007bc4::func_0200cedc() {
    s32 x;
    s32 y;
    if (mUnk_750 == 4) {
        func_02005530(this, 0);
    }
    if (mUnk_48c == 1) {
        s32 r = vfunc_18c();
        if (r == 0) {
            if (mUnk_750 == 4) {
                y = 0;
                x = 0;
            } else {
                ((Unk0200cd7cA *) &mUnk_490)->vfunc_2(this);
                x = ((Unk0200cd7cA *) &mUnk_490)->vfunc_3();
                y = ((Unk0200cd7cA *) &mUnk_490)->vfunc_4();
            }
            if (mUnk_5fa != 0) {
                if (mUnk_6e6 == 0) {
                    x = ((Unk0200cd7cA *) &mUnk_490)->vfunc_4();
                    y = -((Unk0200cd7cA *) &mUnk_490)->vfunc_3();
                } else if (mUnk_6e6 == 1) {
                    x = -((Unk0200cd7cA *) &mUnk_490)->vfunc_3();
                    y = -((Unk0200cd7cA *) &mUnk_490)->vfunc_4();
                } else if (mUnk_6e6 == 2) {
                    x = -((Unk0200cd7cA *) &mUnk_490)->vfunc_4();
                    y = ((Unk0200cd7cA *) &mUnk_490)->vfunc_3();
                }
            }
            mUnk_3fc = x;
            mUnk_400 = y;
        } else if (r == -1) {
            mUnk_3fc = 0;
            mUnk_400 = 0;
        } else {
            func_0201417c(((Unk0200cd7cA *) &mUnk_490), this, mUnk_558, r);
            mUnk_3fc = ((Unk0200cd7cA *) &mUnk_490)->vfunc_3();
            mUnk_400 = ((Unk0200cd7cA *) &mUnk_490)->vfunc_4();
        }
    } else if (mUnk_48c == 2 && mUnk_558 != -1) {
        s32 r = vfunc_18c();
        if (r == 0) {
            mUnk_3fc = 0;
            mUnk_400 = 0;
        } else if (r == -1) {
            mUnk_3fc = 0;
            mUnk_400 = 0;
        } else {
            func_0201417c(((Unk0200cd7cA *) &mUnk_490), this, mUnk_558, r);
            mUnk_3fc = ((Unk0200cd7cA *) &mUnk_490)->vfunc_3();
            mUnk_400 = ((Unk0200cd7cA *) &mUnk_490)->vfunc_4();
        }
    } else {
        mUnk_4b8 = 1;
        mUnk_3fc = 0;
        mUnk_400 = 0;
    }
}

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
