#include "main/code_020697bc.h"
#include "main/code_020d580c.h"
#include "main/code_020d59ac.h"
#include "main/code_0206fd84.h"
#include "file_command_handlers.h"
#include "file_archive_access_7.h"
#include "main/code_02068fa4.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "code_020cbe2c.h"

#pragma thumb on

Unk020f46b4 *data_020f46b4;

static inline void *func_02069824_inline(FSFile *f, s32 n) {
    return func_020b20e8(func_020b4554(f) * n);
}

static inline BOOL func_02069824_inline2(FSFile *f) {
    return (f->mStat & FILE_STATUS_BIT_IS_FILE) ? 1 : 0;
}

Unk020f46b4 *func_02069824(Unk020f46b4 *p) {
    FSFile f0;
    FSFile f1;

    data_020f46b4 = p;
    func_020cbe2c(&f0);
    func_020cbe2c(&f1);
    func_020b45b8(&f0, "ef/effect_csv.dat");
    func_020b45b8(&f1, "ef/effect_req_csv.dat");
    p->mUnk_00 = (Unk020f46b4A *) func_02069824_inline(&f1, 1);
    func_020b44a0(&f1, p->mUnk_00, 0);
    DC_FlushRange(p->mUnk_00, 4);
    p->mUnk_04 = (Unk020f46b4B *) func_02069824_inline(&f0, 1);
    func_020b44a0(&f0, p->mUnk_04, 0);
    DC_FlushRange(p->mUnk_04, 4);
    if (func_02069824_inline2(&f1)) {
        FS_CloseFile(&f1);
    }
    if (func_02069824_inline2(&f0)) {
        FS_CloseFile(&f0);
    }
    return p;
}

Unk020f46b4 *func_02069804(Unk020f46b4 *p) {
    func_020b20b0(p->mUnk_04);
    func_020b20b0(p->mUnk_00);
    data_020f46b4 = 0;
    return p;
}

Unk020697bc_Y *func_020697f8(Unk020697bc_X *p, const char *q) {
    return func_020697bc(p, q + 12);
}

Unk020f46b4B *func_020697ec(Unk020f46b4 *p, s32 q) {
    return p->mUnk_04 + q;
}

Unk020f46b4A *func_020697e4(Unk020f46b4 *p, s32 q) {
    return p->mUnk_00 + q;
}

Unk020697bc_Y *func_020697bc(Unk020697bc_X *p, const char *q) {
    func_020d59ac(p->mUnk_08.mUnk_00, "ef/");
    func_020d5918(p->mUnk_08.mUnk_00, q);
    return &p->mUnk_08;
}

#pragma thumb off
