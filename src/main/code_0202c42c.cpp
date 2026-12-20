#include "main/code_0202c42c.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020878ac.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_0202d20c.h"
#include "main/code_0202dbec.h"
#include "main/code_0203f27c.h"
#include "main/code_02016f20.h"
#include "main/code_020935ec.h"
#include "main/code_0202c408.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static inline s32 func_0202c47c_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_0202c47c_inline2(FSFile *f, s32 n) {
    return func_020b4554(f) * n;
}

s32 func_0202c630() {
    return 1;
}

s32 func_0202c628() {
    return 0x1000;
}

void UnkStruct_0202dbec::func_0202c618() {
    func_0202dcd4();
}

s32 UnkStruct_0202d034::func_02002348() {
    return mUnk_4b8->mUnk_30->mUnk_0e;
}

s32 UnkStruct_0202d034::func_02002344() {
    return mUnk_4b8->mUnk_30->mUnk_0d;
}

s32 UnkStruct_0202d034::func_02002304() {
    return mUnk_4b8->mUnk_2c->mUnk_09;
}

s32 UnkStruct_0202d034::func_02002300(s32 a) {
    return mUnk_4b8->mUnk_2c->mUnk_08;
}

void UnkStruct_0202d034::func_02002494(s32 a) {
    mUnk_3cc = a;
    mUnk_6bc = a;
}

s32 UnkStruct_0202d034::func_020024a0() {
    return mUnk_6bc;
}

s32 UnkStruct_0202d034::func_020023fc() {
    return (s32) mUnk_4bc;
}

s32 UnkStruct_0202d034::func_020022ec() {
    return mUnk_4ae;
}

s32 UnkStruct_0202d034::func_020022e4(s32 a, s32 b, s32 c) {
    return mUnk_4ac;
}

s32 UnkStruct_0202d034::func_020022f4() {
    return mUnk_4b0;
}

s32 UnkStruct_0202d034::func_020022f0(s32 a, s32 b) {
    if (mUnk_4b8 != 0) {
        return mUnk_4b8->mUnk_22;
    }
    return 1;
}

s32 UnkStruct_0202d034::func_020022cc() {
    if (mUnk_4b8 != 0) {
        return mUnk_4b8->mUnk_22;
    }
    return 0;
}

s32 UnkStruct_0202d034::func_02002290() {
    if (mUnk_4a0 == 0) {
        return 3;
    }
    if (mUnk_4a0 == 1) {
        return 4;
    }
    return 0;
}

Unk020f398c *func_0202c47c(Unk020f398c *a) {
    FSFile f;
    Unk020b4f84 u;
    u32 s;
    u32 t;
    data_020f398c = a;
    func_020b46d8(&f, data_020e651c);
    a->mUnk_04 = func_020b20e8(func_0202c47c_inline2(&f, 1));
    func_020b44a0(&f, a->mUnk_04, 0);
    s = func_020b4554(&f);
    t = (u32) a->mUnk_04;
    func_020b5124(&u);
    func_020b5148(&u, t, s);
    a->mUnk_00 = (Unk020f398cB *) func_020b4fb0(&u, data_020e6530);
    func_020b45b8(&f, data_020e6538);
    a->mUnk_08 = (u8 *) func_020b20e8(func_0202c47c_inline2(&f, 1));
    func_020b44a0(&f, a->mUnk_08, 0);
    func_020b45b8(&f, data_020e6554);
    a->mUnk_0c = func_020b20e8(func_0202c47c_inline2(&f, 1));
    func_020b44a0(&f, a->mUnk_0c, 0);
    if (func_0202c47c_inline(&f)) {
        FS_CloseFile(&f);
    }
    return a;
}

Unk020f398c *func_0202c454(Unk020f398c *a) {
    data_020f398c = 0;
    func_020b20b0(a->mUnk_0c);
    func_020b20b0(a->mUnk_08);
    func_020b20b0(a->mUnk_04);
    a->mUnk_00 = 0;
    return a;
}

BOOL func_0202c43c(Unk020f398c *a, s32 b) {
    if (func_0202c42c(a, b) == 0) {
        return 1;
    }
    return 0;
}

BOOL func_0202c42c(void *a, s32 b) {
    if (b == 191 || b == 193) {
        return 1;
    }
    return 0;
}
