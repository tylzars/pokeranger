#include "main/code_02095b14.h"
#include "main/code_020b51f8.h"

#pragma thumb off

Unk02095d20 *func_02095d20(Unk02095d20 *a) {
    if (a->mUnk_00 != 0) {
        func_02095b54(a->mUnk_04, (Unk020b5214B **) a);
    }
    return a;
}
#pragma thumb on

#pragma thumb off

static inline void func_02095b20_inline(Unk020b51f8 *a, u32 b) {
    if (a->mUnk_08 != 0) {
        NopBlockHeap(a);
    }
    a->mUnk_00 = 0;
    a->mUnk_04 = b;
}

Unk02095b54 *func_02095c48(Unk02095b54 *a, u32 b) {
    *(s32 *) &a->mUnk_0000.mStart = 0;
    a->mUnk_0000.mEnd = 0;
    a->mUnk_0000.mHead = 0;
    a->mUnk_0000.mTail = 0;
    a->mUnk_0010.mStart = 0;
    a->mUnk_0010.mEnd = 0;
    a->mUnk_0010.mHead = 0;
    a->mUnk_0010.mTail = 0;
    func_02095b20_inline((Unk020b51f8 *) &a->mUnk_0000, b);
    func_02095b20_inline((Unk020b51f8 *) &a->mUnk_0010, 512);
    Unk020b5214B *q = a->mUnk_0020;
    for (s32 i = 0; i < 512; i++, q++) {
        AllocHeapBlockFromStart(&a->mUnk_0010, q, 1, 1);
    }
    Unk02095b54B *p = a->mUnk_2820;
    for (s32 i = 0; i < 512; i++, p++) {
        if (p != 0) {
            p->mUnk_00 = 0;
            p->mUnk_04 = (u32) a;
        }
    }
    return a;
}
#pragma thumb on

#pragma thumb off

Unk02095b54B *func_02095b9c(Unk02095b54 *a, u32 b, u32 c) {
    Unk020b5214B *x = a->mUnk_0010.mHead;
    Unk020b5214B *y;
    Unk02095b54B *p;
    s32 i;

    if (x == 0) {
        return 0;
    }
    RemoveHeapBlock(x);
    y = AllocHeapBlockFromStart(&a->mUnk_0000, x, b, c);
    if (y != 0) {
        p = a->mUnk_2820;
        for (i = 0; i < 512; i++) {
            if (p->mUnk_00 == 0) {
                p->mUnk_00 = y;
                return p;
            }
            p++;
        }
    } else {
        func_02095b14((Unk020b51f8 *) a);
    }
    AllocHeapBlockFromStart(&a->mUnk_0010, x, 1, 1);
    return 0;
}

void func_02095b54(Unk02095b54 *a, Unk020b5214B **b) {
    if (b != 0) {
        if (*b != 0) {
            RemoveHeapBlock(*b);
            AllocHeapBlockFromStart(&a->mUnk_0010, *b, 1, 1);
        }
        *b = 0;
    }
}
#pragma thumb on

#pragma thumb off

void func_02095b20(Unk020b51f8 *a, u32 b) {
    if (a->mUnk_08 != 0) {
        NopBlockHeap(a);
    }
    a->mUnk_00 = 0;
    a->mUnk_04 = b;
}
#pragma thumb on

#pragma thumb off

void func_02095b14(Unk020b51f8 *a) {
    NopBlockHeap(a);
}
#pragma thumb on
