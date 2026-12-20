#include "main/code_0208c954.h"
#include "main/code_0208c1e0.h"
#include "main/code_02074ad4.h"
#include "main/code_02088c34.h"
#include "main/code_0200140c.h"
#include "main/code_02006e80.h"
#include "main/code_020200cc.h"
#include "main/code_02020470.h"
#include "main/code_02065c30.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b688.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b708.h"
#include "main/code_0202c2e0.h"
#include "main/code_0207107c.h"
#include "main/code_0208e8bc.h"
#include "main/code_020179d8.h"
#include "main/code_02017b34.h"
#include "main/code_02016f20.h"
#include "main/code_020901d4.h"
#include "main/code_02001af4.h"
#include "main/code_0208ea0c.h"
#include "main/code_0208ea70.h"
#include "main/code_0208e938.h"
#include "main/code_0208ee74.h"
#include "main/code_020878ac.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b6714.h"
#include "main/code_02096248.h"
#include "registers.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_0206facc.h"
#include "main/code_02077398.h"
#include "main/code_020147d4.h"
#include "main/code_02047c6c.h"
#include "main/code_02007bc4.h"
#include "main/code_02001afc.h"

#pragma thumb on

// non-matching: size: the constructor calls at +0x4, +0x848 and +0x870 are each preceded by cmp r0, #0 / beq.n, and the
// call at +0x4 by an extra adds r1, r4, #0; 16 bytes larger
Unk020f4724B *func_0208c954(Unk020f4724B *a, s32 *b) {
    UnkStruct_0208c8b4 *t = (UnkStruct_0208c8b4 *) a;
    func_02020474(a);
    *(void **) a = data_020eb7b8;
    new (OFFSET_PTR(UnkStruct_020b7ac8, a, 4)) UnkStruct_020b7ac8();
    *OFFSET_PTR(Unk02077980B, a, 0x14) = *(Unk02077980B *) b;
    t->mUnk_0038 = 0;
    t->mUnk_003c = 0;
    t->mUnk_0040 = 0;
    *(void **) a = data_020e98a8;
    t->mUnk_0844 = 0;
    new (OFFSET_PTR(Unk0202c330, a, 0x848)) Unk0202c330(0);
    new (OFFSET_PTR(UnkStruct_0208eebc, a, 0x870)) UnkStruct_0208eebc(0, 2);
    t->mUnk_08e0 = -1;
    t->mUnk_08e4 = 0;
    return a;
}

// non-matching: size: the address of data_020f18ac is kept in r3 for the whole function (ldr r3, [pc] / ldr r4,
// [r3, #0]), here each use loads it again (ldr r5, [pc] / ldr r7, [r5, #0]); the loop counter is r5 where r4 is used
// here; 20 bytes smaller
void func_0208c9d4(UnkStruct_02071058 *a, s32 b) {
    Unk020f18ac **g = &data_020f18ac;
    s32 n = (*g)->mUnk_60dc[0].mUnk_20;
    s32 i;
    switch (b) {
        case 0:
            a->mUnk_0040 = 0;
            for (i = 0; i < n; i++) {
                if ((*g)->mUnk_60dc[0].mUnk_24[a->mUnk_0040].mUnk_00 == 1) {
                    return;
                }
                a->mUnk_0040 = a->mUnk_0040 + 1;
                if (a->mUnk_0040 > n) {
                    a->mUnk_0040 = b;
                }
            }
            break;
        case 1:
            a->mUnk_0040 = a->mUnk_0040 + 1;
            if (a->mUnk_0040 >= n) {
                a->mUnk_0040 = 0;
            }
            for (i = 0; i < n; i++) {
                if ((*g)->mUnk_60dc[0].mUnk_24[a->mUnk_0040].mUnk_00 == 1) {
                    return;
                }
                a->mUnk_0040 = a->mUnk_0040 + 1;
                if (a->mUnk_0040 >= n) {
                    a->mUnk_0040 = 0;
                }
            }
            break;
        case 2:
            if (a->mUnk_0040 != 0) {
                a->mUnk_0040 = a->mUnk_0040 - 1;
            } else {
                a->mUnk_0040 = (u8) (n - 1);
            }
            for (i = 0; i < n; i++) {
                u16 t = a->mUnk_0040;
                if ((*g)->mUnk_60dc[0].mUnk_24[t].mUnk_00 == 1) {
                    return;
                }
                if (t != 0) {
                    a->mUnk_0040 = a->mUnk_0040 - 1;
                } else {
                    a->mUnk_0040 = (u8) (n - 1);
                }
            }
            break;
    }
}

s32 func_0208cb18(void *a) {
    s32 r = func_0208cb44();
    if (func_02017a04(data_020f18ac->mUnk_60dc) != -1) {
        r--;
    }
    return r;
}

s32 func_0208cb44() {
    s32 r;
    if (func_02017b34(data_020f18ac->mUnk_60dc) == 0) {
        return 0;
    }
    r = func_02017984(data_020f18ac->mUnk_60dc);
    if (func_020179d8(data_020f18ac->mUnk_60dc) != -1) {
        r--;
    }
    return r;
}

s32 func_0208cb8c(void *a) {
    s32 r = func_0208cbb8();
    if (func_02017a04(data_020f18ac->mUnk_60dc) != -1) {
        r--;
    }
    return r;
}

s32 func_0208cbb8() {
    Unk02017a30 *p = data_020f18ac->mUnk_60dc;
    s32 r;
    s32 n;
    s32 i;
    if (func_02017b34(p) == 0) {
        return 0;
    }
    r = 0;
    p = data_020f18ac->mUnk_60dc;
    n = p->mUnk_20;
    i = r;
    if (n > 0) {
        for (; i < n; i++) {
            if (p->mUnk_24[i].mUnk_00 == 1) {
                r++;
            }
        }
    }
    if (func_020179d8(p) != -1) {
        r--;
    }
    return r;
}

s32 func_0208cc18(void *a, s32 b, u16 *c) {
    return func_020901d4(b, c, func_020178c4(data_020f18ac->mUnk_60dc), 2, 0, 0);
}
