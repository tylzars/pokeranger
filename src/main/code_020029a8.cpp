#include "main/code_020029a8.h"
#include "main/code_02005fe8.h"
#include "main/code_02002e00.h"
#include "main/code_02002e6c.h"
#include "main/code_02006e80.h"
#include "main/code_02007818.h"

#pragma thumb on

inline UnkStruct_02013910::UnkStruct_02013910(s32 a) : UnkStruct_020b7ac8(a) {
    mUnk_10 = 0;
    mUnk_14 = 0;
    mUnk_18 = 0;
    mUnk_1c = 0x7f;
}

inline void *operator new(unsigned long a, UnkStruct_02003b30 *b) {
    return func_02003878(b);
}

void func_02002d98(UnkStruct_02003b30 *a, u32 b) {
    Unk02003260A *q = a->mUnk_08;
    u32 i = 0;
    s32 c = b & 1;
    s32 d = b & 2;
    Unk02003260A *p;
    for (; i < a->mUnk_04; i++) {
        p = &q[i];
        if (p->mUnk_04 != 0) {
            if (c != 0) {
                if (p->vfunc_08() == 4) {
                    continue;
                }
            }
            if (d != 0) {
                if (p->mUnk_464 != 0) {
                    continue;
                }
            }
            func_02002e00(a, p);
        }
    }
}

void func_02002d48(UnkStruct_02003b30 *a, Unk02003260A *b, s32 c, s32 d) {
    Unk020027b8 *p;
    if (b != 0) {
        func_02002e6c(a, b);
        p = (Unk020027b8 *) func_02003878(data_020f1884);
        if (p != 0) {
            p->mUnk_00 = data_020e48a8;
            p->mUnk_04 = 1;
            p->mUnk_00 = data_020e4b00;
            p->mUnk_08 = 0;
            p->mUnk_0c = 0;
            p->mUnk_14 = 0;
            p->mUnk_18 = d;
            p->mUnk_1c = 1;
            p->mUnk_1d = 0;
            p->mUnk_1e = 0;
            p->mUnk_10 = c;
        }
        b->mUnk_464 = (Unk02002e6cA *) p;
    }
}

void func_02002cd8(UnkStruct_02003b30 *a, Unk02003260A *b, Unk02003260A *c, s32 d) {
    Unk020027b8 *p;
    if (b != 0) {
        func_02002e6c(a, b);
        p = (Unk020027b8 *) func_02003878(data_020f1884);
        if (p != 0) {
            p->mUnk_00 = data_020e48a8;
            p->mUnk_04 = 1;
            p->mUnk_00 = data_020e4b00;
            p->mUnk_08 = 0;
            p->mUnk_0c = 0;
            p->mUnk_14 = 0;
            p->mUnk_18 = d;
            p->mUnk_1c = 1;
            p->mUnk_1d = 0;
            p->mUnk_1e = 0;
            p->mUnk_10 = 0;
            p->mUnk_00 = data_020e4b60;
            *(s32 *) &p->mUnk_20[0] = 0;
            p->mUnk_28 = 0;
            func_02007830((Unk02003260G *) p->mUnk_20, c);
        }
        b->mUnk_464 = (Unk02002e6cA *) p;
    }
}

void func_02002c68(UnkStruct_02003b30 *a, Unk02003260A *b, Unk02003260A *c, s32 d) {
    Unk020027b8 *p;
    if (b != 0) {
        func_02002e6c(a, b);
        p = (Unk020027b8 *) func_02003878(data_020f1884);
        if (p != 0) {
            p->mUnk_00 = data_020e48a8;
            p->mUnk_04 = 1;
            p->mUnk_00 = data_020e4b00;
            p->mUnk_08 = 0;
            p->mUnk_0c = 0;
            p->mUnk_14 = 0;
            p->mUnk_18 = d;
            p->mUnk_1c = 1;
            p->mUnk_1d = 0;
            p->mUnk_1e = 0;
            p->mUnk_10 = 0;
            p->mUnk_00 = data_020e4b60;
            *(s32 *) &p->mUnk_20[0] = 0;
            p->mUnk_28 = 1;
            func_02007830((Unk02003260G *) p->mUnk_20, c);
        }
        b->mUnk_464 = (Unk02002e6cA *) p;
    }
}

// non-matching: size: the call at +0x46 is preceded by ldr r1, [r4, #28], where r1 holds no loaded value before that
// call; a cmp r4, #0 / beq.n precedes the final vtable store
void func_02002bcc(UnkStruct_02003b30 *a, Unk02003260A *b, Vec3 *c) {
    UnkStruct_020067ac *p;
    if (b != 0) {
        func_02002e6c(a, b);
        p = new (data_020f1884) UnkStruct_020067ac((Unk020067acB *) c, 0x100);
        if (p != 0) {
            *(const void **) p = data_020e4a10;
        }
        b->mUnk_464 = (Unk02002e6cA *) p;
    }
}

void func_02002b94(UnkStruct_02003b30 *a, Unk02003260A *b, s32 c, s32 d) {
    void *p;
    if (b != 0) {
        func_02002e6c(a, b);
        p = func_02003878(data_020f1884);
        if (p != 0) {
            p = func_02006430(p, c, d, 0x100);
        }
        b->mUnk_464 = (Unk02002e6cA *) p;
    }
}

// non-matching: size: the call at +0x46 is preceded by ldr r1, [r4, #28], where r1 holds no loaded value before that
// call; a cmp r4, #0 / beq.n precedes the final vtable store
void func_02002af4(UnkStruct_02003b30 *a, Unk02003260A *b, Vec3 *c) {
    UnkStruct_020060c8 *p;
    if (b != 0) {
        func_02002e6c(a, b);
        p = (UnkStruct_020060c8 *) new (data_020f1884) UnkStruct_020067ac((Unk020067acB *) c, 0x200);
        if (p != 0) {
            *(const void **) p = data_020e4ad0;
            p->mUnk_5c = 0;
        }
        b->mUnk_464 = (Unk02002e6cA *) p;
    }
}

// non-matching: size: the call at +0x4a is preceded by ldr r1, [r4, #28], where r1 holds no loaded value before that
// call; a cmp r4, #0 / beq.n precedes the final vtable store
void func_02002a50(UnkStruct_02003b30 *a, Unk02003260A *b, Vec3 *c, s32 d) {
    UnkStruct_020060c8 *p;
    if (b != 0) {
        func_02002e6c(a, b);
        p = (UnkStruct_020060c8 *) new (data_020f1884) UnkStruct_020067ac((Unk020067acB *) c, 0x200);
        if (p != 0) {
            *(const void **) p = data_020e4ad0;
            p->mUnk_5c = d;
        }
        b->mUnk_464 = (Unk02002e6cA *) p;
    }
}

void func_02002a0c(UnkStruct_02003b30 *a, Unk02003260A *b, s32 c, s32 d) {
    void *p;
    if (b != 0) {
        func_02002e6c(a, b);
        p = func_02003878(data_020f1884);
        if (p != 0) {
            p = func_020062f8(p, c, d, 0x1000, 0x200);
        }
        b->mUnk_464 = (Unk02002e6cA *) p;
    }
}

void func_020029a8(UnkStruct_02003b30 *a, Unk02003260A *b, s32 c, s32 d, s32 e) {
    Unk020027b8 *p;
    if (b != 0) {
        func_02002e6c(a, b);
        p = (Unk020027b8 *) func_02003878(data_020f1884);
        if (p != 0) {
            p->mUnk_00 = data_020e48a8;
            p->mUnk_04 = 1;
            p->mUnk_00 = data_020e4b00;
            p->mUnk_08 = 0;
            p->mUnk_0c = 0;
            p->mUnk_14 = 0;
            p->mUnk_18 = 0x3244;
            p->mUnk_1c = 1;
            p->mUnk_1d = 0;
            p->mUnk_1e = 0;
            p->mUnk_10 = c;
            p->mUnk_00 = data_020e4a40;
            *(s32 *) &p->mUnk_20[0] = d;
            *(s32 *) &p->mUnk_20[4] = e;
        }
        b->mUnk_464 = (Unk02002e6cA *) p;
    }
}
