#include "main/code_02089174.h"
#include "main/code_02088c34.h"
#include "main/code_020883b0.h"
#include "main/code_02089a2c.h"
#include "main/code_020899f4.h"
#include "main/code_02074ad4.h"
#include "main/code_020346f0.h"
#include "main/code_0201c21c.h"
#include "main/code_02018fcc.h"
#include "main/code_020147d4.h"
#include "file_archive_access_7.h"
#include "main/code_0202b6cc.h"
#include "main/code_02097b48.h"
#include "main/code_02097ef0.h"
#include "main/code_0209a708.h"
#include "main/code_02085d20.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b688.h"
#include "main/code_0202b708.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "code_020cbe2c.h"

static inline u32 func_02089290_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_02089290_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

UnkStruct_02089174::UnkStruct_02089174(s32 *a)
    : UnkStruct_0208a0b4(a), mUnk_4d18(0), mUnk_4d1c(0), mUnk_4d44(0), mUnk_4d48(0), mUnk_4d4c(0, 9) {
    Unk020b4f84 c;
    FSFile d;
    Unk0202ba08B *e;
    mUnk_4dbc = 0;
    mUnk_4dbd = 0;
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, data_020eb550);
    mUnk_4d18 = func_020b20e8(func_02089290_inline(&d, 1));
    func_020b44a0(&d, mUnk_4d18, 0);
    DC_FlushRange(mUnk_4d18, func_020b4554(&d));
    func_020b5148(&c, mUnk_4d18, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, data_020eb568);
    func_0202b6f4((Unk0202ba08 *) &mUnk_4d1c, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_4d1c, OFFSET_PTR(u8, this, 0x4516));
    func_0202b5c8((Unk0202ba08 *) &mUnk_4d1c, 1, 0x2c00, 0x20, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_4d1c, e, 1, 0, 0);
    func_0208a028(this);
    func_02089a2c(this, mUnk_001c, mUnk_001e, 8);
    func_02088a1c(this);
    if (func_02089290_inline2(&d)) {
        FS_CloseFile(&d);
    }
}

UnkStruct_02089174::~UnkStruct_02089174() {
    if (mUnk_4d18 != 0) {
        func_020b20b0(mUnk_4d18);
    }
    if (mUnk_4d44 != 0) {
        delete mUnk_4d44;
    }
    if (func_02098a3c(data_020f4754, mUnk_4d48) != 0) {
        UnkStruct_0209a610 *p = mUnk_4d48;
        if (p != 0) {
            p->UnkStruct_0209a610::~UnkStruct_0209a610();
            func_020b20cc(p);
        }
    }
}
