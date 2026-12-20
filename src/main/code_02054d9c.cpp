#include "main/code_02054d9c.h"
#include "main/code_02053f70.h"
#include "main/code_0201c968.h"
#include "main/code_0201c9a8.h"
#include "main/code_0201cf50.h"
#include "main/code_0201d5c4.h"
#include "main/code_02065b34.h"
#include "main/code_020b20b0.h"
#include "main/code_020b6714.h"
#include "main/code_020555a8.h"
#include "main/code_020878ac.h"
#include "main/code_0201dba4.h"
#include "main/code_0201ce4c.h"
#include "main/code_02055b0c.h"

#pragma thumb off

UnkStruct_020555a8::~UnkStruct_020555a8() {
    if (mUnk_78 != 0) {
        func_020b20b0(mUnk_78);
    }
    if (mUnk_7c != 0) {
        func_020b20b0(mUnk_7c);
    }
    if (mUnk_80 != 0) {
        func_020b20b0(mUnk_80);
    }
    if (mUnk_74 != 0) {
        func_020b20b0(mUnk_74);
    }
    if (mUnk_60 != 0) {
        func_020b20b0(mUnk_60);
    }
    if (mUnk_64 != 0) {
        func_020b20b0(mUnk_64);
    }
    if (mUnk_68 != 0) {
        func_020b20b0(mUnk_68);
    }
    if (mUnk_dc != 0) {
        func_020b20b0(mUnk_dc);
    }
    if (mUnk_0c != 0) {
        func_0201c970((Unk0201c9c4 *) data_020f18bc, (Unk020b5214B **) mUnk_0c);
        mUnk_0c = 0;
    }
    Unk020f458c *d = data_020f458c;
    func_02065bc8(d, func_02055b0c(mUnk_46));
}

void func_0205539c(UnkStruct_020555a8 *a, s32 b, s32 c, s32 d, s32 e) {
    a->mUnk_46 = b;
    a->mUnk_48 = c;
    a->mUnk_4a = d;
    a->mUnk_4c = e;
    func_0201d5e0(*a, a->mUnk_46);
}

s32 func_020552dc(UnkStruct_020555a8 *a) {
    u32 b = a->mUnk_4c;
    u32 c = a->mUnk_10.mUnk_0c;
    if (c >= b) {
        c = b;
    }
    if (a->mUnk_0c == 0) {
        a->mUnk_0c = (s32) func_0201c9b8((Unk0201c9c4 *) data_020f18bc, a->mUnk_46, b, 64);
    }
    if (a->mUnk_0c != 0) {
        if (a->mUnk_46 == 2) {
            func_020b6674(data_020f5008, 64, (s32) a->mUnk_6c, func_0201cf50((Unk0201cf50 *) a->mUnk_0c), c);
        } else if (a->mUnk_46 == 3) {
            func_020b6674(data_020f5008, 65, (s32) a->mUnk_6c, func_0201cf50((Unk0201cf50 *) a->mUnk_0c), c);
        }
        return 1;
    }
    return 0;
}

// non-matching: regs, order: the two halfword loads feeding smulbb use r2, r1 where r1, r0 are used; the s16 array
// pointer and the inner index in the second branch are lr and ip where ip and lr are used
s32 func_02055080(UnkStruct_020555a8 *a, s32 b) {
    void (*f)(s32, s32, s32);
    s32 m = a->mUnk_46;
    s32 i;
    s32 o;
    s32 n;
    s32 j;
    s32 p;
    s32 q;
    s32 r;
    if (m == 2) {
        f = func_02055050;
    } else if (m == 3) {
        f = func_02055020;
    } else {
        return 0;
    }
    q = a->mUnk_10.mUnk_28;
    n = a->mUnk_84 * a->mUnk_86;
    o = (q * q) << 6;
    p = a->mUnk_4c;
    if (n * o + 64 > p) {
        n = p / o;
    }
    if (a->mUnk_0c == 0) {
        a->mUnk_0c = (s32) func_0201c9b8((Unk0201c9c4 *) data_020f18bc, m, p, 64);
    }
    if (a->mUnk_0c == 0) {
        return 0;
    }
    r = func_0201cf50((Unk0201cf50 *) a->mUnk_0c);
    f((s32) a->mUnk_98, 0, 64);
    if (b != 0) {
        for (i = 0; i < n; i++) {
            s32 x = a->mUnk_10.mUnk_08 + o * ((s16 *) a->mUnk_7c)[i];
            s32 y = r + 64 + i * o;
            s32 z = o;
            j = i;
            while (j < n - 1 && ((s16 *) a->mUnk_7c)[j] + 1 == ((s16 *) a->mUnk_7c)[j + 1]) {
                z += o;
                i++;
                j++;
            }
            f(x, y, z);
        }
    } else {
        for (i = 0; i < n; i++) {
            if (((s16 *) a->mUnk_7c)[i] != -1 && ((s16 *) a->mUnk_78)[i] != ((s16 *) a->mUnk_7c)[i]) {
                s32 x = a->mUnk_10.mUnk_08 + o * ((s16 *) a->mUnk_7c)[i];
                s32 y = r + 64 + i * o;
                s32 z = o;
                j = i;
                while (j < n - 1 && ((s16 *) a->mUnk_7c)[j] + 1 == ((s16 *) a->mUnk_7c)[j + 1]) {
                    if (((s16 *) a->mUnk_78)[i] == ((s16 *) a->mUnk_7c)[i]) {
                        break;
                    }
                    z += o;
                    i++;
                    j++;
                }
                f(x, y, z);
            }
        }
        for (i = 0; i < n; i++) {
            if (((s16 *) a->mUnk_7c)[i] != -1) {
                if (((s16 *) a->mUnk_78)[i] != ((s16 *) a->mUnk_7c)[i]) {
                    a->mUnk_80[((s16 *) a->mUnk_78)[i]] = -1;
                }
                ((s16 *) a->mUnk_78)[i] = ((s16 *) a->mUnk_7c)[i];
            }
        }
    }
    return 1;
}

void func_02055050(s32 a, s32 b, s32 c) {
    func_020b6674(data_020f5008, 64, a, b, c);
}

void func_02055020(s32 a, s32 b, s32 c) {
    func_020b6674(data_020f5008, 65, a, b, c);
}

s32 func_02054fd0(UnkStruct_020555a8 *a) {
    void (*f)(s32, s32, s32);
    if (a->mUnk_46 == 2) {
        f = func_02055050;
    } else if (a->mUnk_46 == 3) {
        f = func_02055020;
    } else {
        return 0;
    }
    f((s32) a->mUnk_98, 0, 0x40);
    return 1;
}

s32 func_02054f8c(UnkStruct_020555a8 *a) {
    if (a->mUnk_10.mUnk_01 != 0) {
        return func_02054fd0(a);
    }
    if (a->mUnk_10.mUnk_28 == 0) {
        return func_020552dc(a);
    }
    return func_02055080(a, func_02054d94(a));
}

void func_02054efc(UnkStruct_020555a8 *a) {
    func_020b6750(data_020f5008, 66);
    if (a->mUnk_46 == 2) {
        func_020b6674(data_020f5008, 67, (s32) a->mUnk_dc, 0x4000, a->mUnk_10.mUnk_18);
    } else if (a->mUnk_46 == 3) {
        func_020b6674(data_020f5008, 67, (s32) a->mUnk_dc, 0x6000, a->mUnk_10.mUnk_18);
    }
    func_020b6750(data_020f5008, 68);
}

void func_02054e6c(UnkStruct_020555a8 *a) {
    func_020b6750(data_020f5008, 66);
    if (a->mUnk_46 == 2) {
        func_020b6674(data_020f5008, 67, (s32) a->mUnk_dc, 0x4000, a->mUnk_10.mUnk_18);
    } else if (a->mUnk_46 == 3) {
        func_020b6674(data_020f5008, 67, (s32) a->mUnk_dc, 0x6000, a->mUnk_10.mUnk_18);
    }
    func_020b6750(data_020f5008, 68);
}

void func_02054ddc(UnkStruct_020555a8 *a) {
    func_020b6750(data_020f5008, 66);
    if (a->mUnk_46 == 2) {
        func_020b6674(data_020f5008, 67, (s32) a->mUnk_dc, 0x4000, a->mUnk_10.mUnk_18);
    } else if (a->mUnk_46 == 3) {
        func_020b6674(data_020f5008, 67, (s32) a->mUnk_dc, 0x6000, a->mUnk_10.mUnk_18);
    }
    func_020b6750(data_020f5008, 68);
}

s32 func_02054d9c(UnkStruct_020555a8 *a) {
    if (a->mUnk_10.mUnk_01 != 0) {
        func_02054ddc(a);
    } else if (a->mUnk_10.mUnk_28 == 0) {
        func_02054efc(a);
    } else {
        func_02054e6c(a);
    }
    return 1;
}
