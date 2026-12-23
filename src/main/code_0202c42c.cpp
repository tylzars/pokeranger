#include "main/code_0202c42c.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_0206fd84.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_0202cb30.h"
#include "main/code_0203f27c.h"
#include "main/code_020148d4.h"
#include "main/code_020935ec.h"
#include "main/code_0202c408.h"
#include "main/code_020b44a0.h"

Unk020f398c *data_020f398c;

#pragma thumb on

static inline s32 func_0202c47c_inline(CompressibleFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_0202c47c_inline2(CompressibleFile *f, s32 n) {
    return GetFileDataSize(f) * n;
}

s32 Pokemon::vfunc_3() {
    return 1;
}

s32 Pokemon::vfunc_7() {
    return 0x1000;
}

template <> void HSN::ObjLink<Pokemon>::func_v5() {
    func_v7();
}

s32 Pokemon::func_02002348() {
    return mUnk_4b8->mUnk_30->mUnk_0e;
}

s32 Pokemon::func_02002344() {
    return mUnk_4b8->mUnk_30->mUnk_0d;
}

s32 Pokemon::func_02002304() {
    return mUnk_4b8->mUnk_2c->mUnk_09;
}

s32 Pokemon::func_02002300(s32 a) {
    return mUnk_4b8->mUnk_2c->mUnk_08;
}

void Pokemon::func_02002494(s32 a) {
    mUnk_3cc = a;
    mUnk_6bc = a;
}

s32 Pokemon::func_020024a0() {
    return mUnk_6bc;
}

Unk02007048B **Pokemon::func_020023fc() {
    return (Unk02007048B **) mUnk_4bc;
}

s32 Pokemon::func_020022ec() {
    return mUnk_4ae;
}

s32 Pokemon::func_020022e4() {
    return mUnk_4ac;
}

s32 Pokemon::func_020022f4() {
    return mUnk_4b0;
}

s32 Pokemon::func_020022f0() {
    if (mUnk_4b8 != 0) {
        return mUnk_4b8->mUnk_22;
    }
    return 1;
}

s32 Pokemon::func_020022cc() {
    if (mUnk_4b8 != 0) {
        return mUnk_4b8->mUnk_22;
    }
    return 0;
}

s32 Pokemon::func_02002290() {
    if (mUnk_4a0 == 0) {
        return 3;
    }
    if (mUnk_4a0 == 1) {
        return 4;
    }
    return 0;
}

Unk020f398c *func_0202c47c(Unk020f398c *a) {
    CompressibleFile f;
    DataFile u;
    u32 s;
    void *t;
    data_020f398c = a;
    InitAndOpenFile(&f, "pokemon/pokemon_csv");
    a->mUnk_04 = func_020b20e8(func_0202c47c_inline2(&f, 1));
    ReadFileData(&f, a->mUnk_04, 0);
    s = GetFileDataSize(&f);
    t = a->mUnk_04;
    ClearDataFile(&u);
    LoadDataFileData(&u, t, s);
    a->mUnk_00 = (Unk020f398cB *) FindDataFileEntry(&u, "pokemon");
    OpenCompressibleFile(&f, "pokemon/typeline_csv.dat");
    a->mUnk_08 = (u8 *) func_020b20e8(func_0202c47c_inline2(&f, 1));
    ReadFileData(&f, a->mUnk_08, 0);
    OpenCompressibleFile(&f, "pokemon/experience_csv.dat");
    a->mUnk_0c = func_020b20e8(func_0202c47c_inline2(&f, 1));
    ReadFileData(&f, a->mUnk_0c, 0);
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
