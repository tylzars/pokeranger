#include "main/code_0208fde8.h"
#include "main/code_0208fcd0.h"
#include "main/code_02074ad4.h"
#include "main/code_02029ee4.h"

#pragma thumb on

// non-matching: size, frame: the load of the stack word into r1 is followed by lsls r1, r1, #16 and lsrs r1, r1, #16
// before the base constructor call; 4 bytes larger
Unk0208fc40::Unk0208fc40(u8 a, s32 b, s32 c, s32 d, s32 e, u32 g) : Unk020295fc(g) {
    mUnk_5c = 0;
    mUnk_5e = 0;
    mUnk_60 = 0;
    mUnk_61 = 0;
    mUnk_62 = 0;
    mUnk_63 = 0;
    mUnk_64 = 0;
    mUnk_65 = 0;
    mUnk_66 = 0;
    mUnk_67 = 0;
    mUnk_68 = 0;
    mUnk_69 = 0;
    mUnk_6a = 0;
    func_0208fdb4(this, a, b, c, d, e);
}

Unk0208fc40::Unk0208fc40(Unk0208fc40 &a) : Unk020295fc(a) {
    mUnk_4c = a.mUnk_4c;
    mUnk_50 = a.mUnk_50;
    mUnk_54 = a.mUnk_54;
    mUnk_58 = a.mUnk_58;
    mUnk_5c = a.mUnk_5c;
    mUnk_5e = a.mUnk_5e;
    mUnk_60 = a.mUnk_60;
    mUnk_61 = a.mUnk_61;
    mUnk_62 = a.mUnk_62;
    mUnk_63 = a.mUnk_63;
    mUnk_64 = a.mUnk_64;
    mUnk_65 = a.mUnk_65;
    mUnk_66 = a.mUnk_66;
    mUnk_67 = a.mUnk_67;
    mUnk_68 = a.mUnk_68;
    mUnk_69 = a.mUnk_69;
    mUnk_6a = a.mUnk_6a;
}

void func_0208fde8(Unk0208fc40 *p) {
    if (p->mUnk_64 != 0) {
        if (p->mUnk_6a == 0 || p->mUnk_64 > p->mUnk_65) {
            p->mUnk_64--;
        }
        if (p->mUnk_62 != 0 || p->mUnk_63 != 0) {
            s32 v = p->mUnk_64;
            if (v == 0) {
                p->mUnk_60 = 0;
                p->mUnk_61 = 0;
            } else {
                s32 x = 0;
                s32 y = 0;
                if (v >= p->mUnk_65) {
                    x = p->mUnk_62;
                    y = p->mUnk_63;
                }
                if (p->mUnk_60 < x) {
                    p->mUnk_60 = p->mUnk_60 + 1;
                } else if (p->mUnk_60 > x) {
                    p->mUnk_60 = p->mUnk_60 - 1;
                }
                if (p->mUnk_61 < y) {
                    p->mUnk_61 = p->mUnk_61 + 1;
                } else if (p->mUnk_61 > y) {
                    p->mUnk_61 = p->mUnk_61 - 1;
                }
            }
            func_02029f10(p, p->mUnk_5c + p->mUnk_60, p->mUnk_5e + p->mUnk_61);
        }
    }
    if (p->mUnk_66 != 0) {
        p->mUnk_66 = p->mUnk_66 - 1;
        if (p->mUnk_66 == 0) {
            p->mUnk_2d = p->mUnk_67;
        }
    }
}
