#include "ov013/code_02105784.h"
#include "main/code_02074ad4.h"
#include "main/code_0206a318.h"
#include "main/code_020b7ac8.h"
#include "main/code_0206a390.h"
#include "main/code_020020d4.h"
#include "main/code_020021e8.h"
#include "main/code_020b20e8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_020519cc.h"
#include "ov013/code_021059c8.h"
#include "ov013/code_02105b1c.h"
#include "ov013/code_0210574c.h"
#include "ov013/code_02104588.h"

static inline u32 func_ov013_02105784_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_ov013_02105784_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

// non-matching: regs, order: the muls at +0x34: r0 vs r1; the adds at +0x38: r1, r0 vs r0, r1; the ldrh at +0x3a: r1 vs
// r0; the loads at +0x5e and +0x64: r1 vs r0
void UnkStruct_0210570c::func_ov013_02105858() {
    Unk0206a318C t;
    if (mUnk_2b0 == 0) {
        return;
    }
    if (mUnk_302 != 0) {
        mUnk_302 = mUnk_302 - 1;
    }
    if (mUnk_302 == 0) {
        while (mUnk_302 == 0) {
            s32 i = mUnk_300;
            Unk0210570cB *r = &mUnk_2b0[i];
            switch (mUnk_2b0[i].mUnk_00) {
                case 0:
                    mUnk_300++;
                    mUnk_302 = mUnk_2b0[i].mUnk_02;
                    break;
                case 1:
                    func_ov013_02105a24(r->mUnk_04, r->mUnk_08, r->mUnk_02);
                    mUnk_300++;
                    break;
                case 2:
                    if (mUnk_304 == 0) {
                        func_ov013_02105a68(r->mUnk_04, r->mUnk_02);
                    } else if (mUnk_304 == 1) {
                        func_ov013_02105a68(r->mUnk_08, r->mUnk_02);
                    }
                    mUnk_300++;
                    break;
                case 3:
                    func_ov013_021059fc(r->mUnk_04, r->mUnk_02);
                    mUnk_300++;
                    break;
                case 4:
                    if (mUnk_304 == r->mUnk_04) {
                        func_0206f048(&t, func_0206a390(data_ov013_021083e4, r->mUnk_08, 0, 0, 0, 0, 0xffff, 0, 0, 6));
                        OFFSET_PTR(Unk0206a318C, this, 0x2b4)->mUnk_00 = t.mUnk_00;
                        OFFSET_PTR(Unk0206a318C, this, 0x2b4)->mUnk_04 = t.mUnk_04;
                    }
                    mUnk_300++;
                    break;
                case 5:
                    if (mUnk_304 == r->mUnk_04) {
                        OFFSET_PTR(UnkStruct_020b7ac8, this, 0x2bc)->func_v2(r->mUnk_08);
                    }
                    mUnk_300++;
                    break;
                case 6:
                    mUnk_300 = 0;
                    break;
                case 7:
                    func_ov013_021059c8(r->mUnk_04);
                    break;
                case 8:
                    mUnk_2b0 = 0;
                    mUnk_302 = -1;
                    break;
            }
        }
    }
}

UnkStruct_02105784::UnkStruct_02105784() {
    Unk020b4f84 u;
    FSFile f;
    u8 i;
    s32 j;
    mUnk_00 = 0;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_ov013_0210811c);
    mUnk_00 = func_020b20e8(func_ov013_02105784_inline(&f, 1));
    func_020b44a0(&f, mUnk_00, 0);
    DC_FlushRange(mUnk_00, func_020b4554(&f));
    func_020b5148(&u, mUnk_00, func_020b4554(&f));
    for (j = 0; j < 2; j++) {
        mUnk_04[j] = (Unk02007048B *) func_020b4fb0(&u, data_ov013_02107064[j]);
    }
    if (func_ov013_02105784_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
    for (i = 0; i < 2; i++) {
        mUnk_0c[i] = new UnkStruct_0210570c(i);
        mUnk_14[i] = 0;
        mUnk_16[i] = 0;
        func_ov013_02105618(i);
    }
}
