#include "main/code_0206f520.h"
#include "main/code_0206f618.h"
#include "main/code_02069c40.h"
#include "main/code_0206fd84.h"
#include "main/code_020b46d8.h"
#include "main/code_020b5148.h"
#include "main/code_020b4f84.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "file_archive_access_7.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static inline u32 func_0206f56c_inline(FSFile *f, s32 n) {
    return func_020b4554(f) * n;
}

static inline s32 func_0206f56c_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

Unk02048accF::Unk02048accF() {
    FSFile f;
    Unk020b4f84 *p;
    mUnk_e4 = 0;
    data_020f471c = this;
    func_020b46d8(&f, "ef/effect_sequence_csv.dat");
    mUnk_e4 = func_020b20e8(func_0206f56c_inline(&f, 1));
    func_020b44a0(&f, mUnk_e4, 0);
    p = (Unk020b4f84 *) ::operator new(60);
    if (p != 0) {
        u32 s = func_020b4554(&f);
        void *t = mUnk_e4;
        func_020b5124(p);
        func_020b5148(p, t, s);
    }
    mUnk_e0 = p;
    if (func_0206f56c_inline2(&f)) {
        FS_CloseFile(&f);
    }
}

Unk02048accF::~Unk02048accF() {
    if (mUnk_e0 != 0) {
        ::operator delete(mUnk_e0);
    }
    func_020b20b0(mUnk_e4);
    data_020f471c = 0;
}

void func_0206f520(Unk0206f4cc *a, Unk020519ccH *b) {
    u32 i;
    for (i = 0; i < 4; i++) {
        func_0206f618(&a->mUnk_00[i], b);
    }
}
