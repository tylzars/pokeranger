#include "main/code_0208de18.h"
#include "main/code_0208f8c8.h"
#include "main/code_0208cca4.h"
#include "main/code_02074ad4.h"
#include "main/code_0200140c.h"
#include "main/code_02029ee4.h"
#include "main/code_02029f5c.h"
#include "main/code_0202a088.h"
#include "main/code_0202a140.h"
#include "main/code_0208fc84.h"
#include "main/code_0208fcd0.h"
#include "main/code_0208fdcc.h"
#include "main/code_020b44a0.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b6714.h"
#include "file_archive_access_7.h"
#include "main/code_0208ddd4.h"

#pragma thumb on

static inline s32 func_0208de18_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void func_0208de18(UnkStruct_0208ddd4 *a, const u8 *b, s32 c) {
    Unk020b4f84 d;
    FSFile e;
    func_020b5124(&d);
    a->mUnk_54 = 1;
    func_020b46d8(&e, b);
    if (func_020b4554(&e) <= a->mUnk_58) {
        func_020b44a0(&e, a->mUnk_4c, 0);
        DC_FlushRange(a->mUnk_4c, func_020b4554(&e));
        func_020b5148(&d, a->mUnk_4c, func_020b4554(&e));
        a->mUnk_50 = (s32) func_020b4f84(&d, 0);
    }
    func_0202a088(a, a->mUnk_50, c, 1);
    if (func_0208de18_inline(&e)) {
        FS_CloseFile(&e);
    }
}

void func_0208dea0(UnkStruct_0208ddd4 *a, const u8 *b, const u8 *c, s32 d) {
    Unk020b4f84 e;
    FSFile f;
    func_020b5124(&e);
    a->mUnk_54 = 1;
    func_020b46d8(&f, b);
    if (func_020b4554(&f) <= a->mUnk_58) {
        func_020b44a0(&f, a->mUnk_4c, 0);
        DC_FlushRange(a->mUnk_4c, func_020b4554(&f));
        func_020b5148(&e, a->mUnk_4c, func_020b4554(&f));
        a->mUnk_50 = (s32) func_020b4fb0(&e, c);
    }
    func_0202a088(a, a->mUnk_50, d, 1);
    if (func_0208de18_inline(&f)) {
        FS_CloseFile(&f);
    }
}

void func_0208df2c(Unk0208fc40 *a) {
    func_0208fc84(a);
}

void func_0208df34(Unk0208fc40 *a, s32 b) {
    a->mUnk_2d = b;
}

void func_0208df3c(Unk0208fc40 *a, u8 b) {
    func_0208fc8c(a, b);
}

void func_0208df44(Unk0208fc40 *a, s32 b, s32 c, signed char d, signed char e, u8 f) {
    func_0208fc94(a, b, c, 10, 5, d, e, f);
}

void func_0208df64(Unk0208fc40 *a, s32 b, s32 c, s32 d) {
    s32 e;
    s32 f;
    Unk0208f8c8A *p;
    Unk0208f8c8A *q;
    if (a->mUnk_80 == 0) {
        p = new Unk0208f8c8A(*(UnkStruct_0208fffc *) a);
        a->mUnk_80 = p;
        e = func_02029eec(a);
        f = func_02029ef4(a);
        func_02029f10(a->mUnk_80, f + 2, e + 2);
        func_02029ee4(a->mUnk_80, 1);
        if (d == -1) {
            func_0202a148(a->mUnk_80, func_0202a140(a) + 1);
        } else {
            func_0202a148(a->mUnk_80, d);
        }
        q = a->mUnk_80;
        q->mUnk_50 = b;
        q->mUnk_52 = c;
        a->mUnk_80->mUnk_2d = 0;
    }
}

void func_0208e020(Unk0208fc40 *a, s32 b) {
    func_0208fdcc(a, b);
    if (a->mUnk_80 != 0) {
        func_02029f5c(a->mUnk_80, b);
    }
}

void func_0208e040(Unk0208fc40 *a, s32 b, s32 c, s32 d, s32 e, u8 f, u8 g) {
    func_0202a088(a, b, e, f);
    func_02029f1c(a, 1);
    if (g != 0) {
        func_0208df64(a, c, d, -1);
    }
}

void func_0208e074(Unk0208fc40 *a, s32 b, s32 c, s32 d, s32 e, u8 f, u8 g) {
    s32 i;
    func_0208e040(a, b, c, d, e, f, g);
    for (i = 0; i < 16; i++) {
        OFFSET_PTR(u16, a, 0x84)[i] = 0x7fff;
    }
    DC_FlushRange(OFFSET_PTR(u16, a, 0x84), 32);
    if ((a->mUnk_1c != 0 && (a->mUnk_28 & 0x20) != 0 ? 1 : 0) == 0) {
        func_020b6674(data_020f5008, 0x37, (s32) OFFSET_PTR(u16, a, 0x84),
                      ((e - 1) << 5) + *(s32 *) a->mUnk_24->mUnk_04->mUnk_00, 32);
    } else {
        func_020b6674(data_020f5008, 0x68, (s32) OFFSET_PTR(u16, a, 0x84),
                      ((e - 1) << 5) + *(s32 *) a->mUnk_24->mUnk_04->mUnk_00, 32);
    }
}

// non-matching: size: the add of 1 before the last call is followed by lsls #24 / lsrs #24; 4 bytes larger
void func_0208e114(Unk0208fc40 *a, u8 b, s32 c) {
    func_02029ee4(a, b);
    if (a->mUnk_80 != 0) {
        if (c == 0 || b == 3) {
            func_02029ee4(a->mUnk_80, b);
        } else {
            func_02029ee4(a->mUnk_80, b + 1);
        }
    }
}
