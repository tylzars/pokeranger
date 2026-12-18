#include "main/code_0208e160.h"
#include "main/code_0208f8c8.h"
#include "main/code_0207107c.h"
#include "main/code_0207dae0.h"
#include "main/code_0208cca4.h"
#include "main/code_02074ad4.h"
#include "main/code_02029ee4.h"
#include "main/code_02029f5c.h"
#include "main/code_0202a140.h"
#include "main/code_0202a088.h"
#include "main/code_0208fcd0.h"
#include "main/code_0208fde8.h"
#include "main/code_0208fdcc.h"
#include "main/code_020b20b0.h"

#pragma thumb on

void func_0208e448(Unk0208fc40 *a, Unk020295fc *b, s32 c, s32 d) {
    a->mUnk_6c = (s32) b;
    *OFFSET_PTR(s16, a, 0x70) = c;
    *OFFSET_PTR(s16, a, 0x72) = d;
}

void func_0208e458(Unk0208fc40 *a) {
    a->mUnk_7b = 0;
    a->mUnk_7c = 0;
}

void func_0208e468(Unk0208fc40 *a, s16 b, s16 c, u8 d, s16 e) {
    *OFFSET_PTR(s16, a, 0x74) = b;
    *OFFSET_PTR(s16, a, 0x76) = c;
    *OFFSET_PTR(s16, a, 0x78) = e;
    a->mUnk_7b = 1;
    if (d != 0) {
        *OFFSET_PTR(u8, a, 0x7a) = d;
        a->mUnk_7c = 1;
    } else {
        a->mUnk_7c = 0;
    }
}

void func_0208e4a8(Unk0208fc40 *a) {
    s16 b;
    s16 c;
    s32 d;
    s32 e;
    func_0208fde8(a);
    if (a->mUnk_7c == 1) {
        if (*OFFSET_PTR(u8, a, 0x7a) != 0) {
            (*OFFSET_PTR(u8, a, 0x7a))--;
            if (*OFFSET_PTR(u8, a, 0x7a) == 0) {
                a->mUnk_7c = 0;
            }
        } else {
            a->mUnk_7c = 0;
        }
    } else if (a->mUnk_7b == 1) {
        b = func_02029ef4(a);
        c = func_02029eec(a);
        if (*OFFSET_PTR(s16, a, 0x74) != b || *OFFSET_PTR(s16, a, 0x76) != c) {
            if (*OFFSET_PTR(s16, a, 0x74) > b) {
                b = b + *OFFSET_PTR(s16, a, 0x78);
                if (*OFFSET_PTR(s16, a, 0x74) < b) {
                    b = *OFFSET_PTR(s16, a, 0x74);
                }
            } else if (*OFFSET_PTR(s16, a, 0x74) < b) {
                b = b - *OFFSET_PTR(s16, a, 0x78);
                if (*OFFSET_PTR(s16, a, 0x74) > b) {
                    b = *OFFSET_PTR(s16, a, 0x74);
                }
            }
            if (*OFFSET_PTR(s16, a, 0x76) > c) {
                c = c + *OFFSET_PTR(s16, a, 0x78);
                if (*OFFSET_PTR(s16, a, 0x76) < c) {
                    c = *OFFSET_PTR(s16, a, 0x76);
                }
            } else if (*OFFSET_PTR(s16, a, 0x76) < c) {
                c = c - *OFFSET_PTR(s16, a, 0x78);
                if (*OFFSET_PTR(s16, a, 0x76) > c) {
                    c = *OFFSET_PTR(s16, a, 0x76);
                }
            }
            func_02029f10(a, b, c);
            if (*OFFSET_PTR(s16, a, 0x74) == b && *OFFSET_PTR(s16, a, 0x76) == c) {
                a->mUnk_7b = 0;
            }
        } else {
            a->mUnk_7b = 0;
        }
    }
    if (a->mUnk_6c != 0) {
        d = func_02029ef4(a);
        e = func_02029eec(a);
        func_02029f10((void *) a->mUnk_6c, *OFFSET_PTR(s16, a, 0x70) + d, *OFFSET_PTR(s16, a, 0x72) + e);
    }
}

Unk0208fc40 *func_0208e5cc(Unk0208fc40 *a, Unk0208fc40 *b) {
    func_0208fec8(a, b);
    *(void **) a = data_020e8fec;
    a->mUnk_6c = b->mUnk_6c;
    *OFFSET_PTR(s16, a, 0x70) = *OFFSET_PTR(s16, b, 0x70);
    *OFFSET_PTR(s16, a, 0x72) = *OFFSET_PTR(s16, b, 0x72);
    *OFFSET_PTR(s16, a, 0x74) = *OFFSET_PTR(s16, b, 0x74);
    *OFFSET_PTR(s16, a, 0x76) = *OFFSET_PTR(s16, b, 0x76);
    *OFFSET_PTR(s16, a, 0x78) = *OFFSET_PTR(s16, b, 0x78);
    *OFFSET_PTR(u8, a, 0x7a) = *OFFSET_PTR(u8, b, 0x7a);
    a->mUnk_7b = b->mUnk_7b;
    a->mUnk_7c = b->mUnk_7c;
    return a;
}

Unk0208fc40 *func_0208e640(Unk0208fc40 *a, u8 b, s32 c, s32 d, s32 e, s32 f, u32 g) {
    func_0208ff78(a, b, c, d, e, f, g);
    *(void **) a = data_020e8fec;
    a->mUnk_6c = 0;
    *OFFSET_PTR(s16, a, 0x70) = 0;
    *OFFSET_PTR(s16, a, 0x72) = 0;
    *OFFSET_PTR(s16, a, 0x74) = 0;
    *OFFSET_PTR(s16, a, 0x76) = 0;
    *OFFSET_PTR(s16, a, 0x78) = 0;
    *OFFSET_PTR(u8, a, 0x7a) = 0;
    a->mUnk_7b = 0;
    a->mUnk_7c = 0;
    return a;
}

Unk0208fc40 *func_0208e698(Unk0208fc40 *a, s32 b) {
    func_02090068(a, b);
    *(void **) a = data_020e8fec;
    a->mUnk_6c = 0;
    *OFFSET_PTR(s16, a, 0x70) = 0;
    *OFFSET_PTR(s16, a, 0x72) = 0;
    *OFFSET_PTR(s16, a, 0x74) = 0;
    *OFFSET_PTR(s16, a, 0x76) = 0;
    *OFFSET_PTR(s16, a, 0x78) = 0;
    *OFFSET_PTR(u8, a, 0x7a) = 0;
    a->mUnk_7b = 0;
    a->mUnk_7c = 0;
    return a;
}

void func_0208e6e0(UnkStruct_0208e818 *a, s16 b, s16 c) {
    a->mUnk_0e54 = b;
    a->mUnk_0e56 = c;
}
