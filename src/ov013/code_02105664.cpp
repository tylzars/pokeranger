#include "ov013/code_02105664.h"
#include "main/code_01ff8000.h"
#include "main/code_02007010.h"
#include "main/code_02006fb8.h"
#include "main/code_020b7ac8.h"
#include "main/code_02002274.h"
#include "main/code_02006f38.h"
#include "main/code_02007574.h"
#include "main/code_020b6494.h"
#include "main/code_020b6480.h"
#include "ov013/code_020fa3a0_ov013.h"
#include "main/code_020071f8.h"
#include "main/code_02007484.h"
#include "main/code_02007048.h"
#include "main/code_020070c8.h"
#include "main/code_020021e8.h"
#include "main/code_02073eb8.h"
#include "main/code_0206a318.h"
#include "main/code_0206a390.h"
#include "main/code_020020d4.h"
#include "main/code_020b20e8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_020519cc.h"
#include "ov013/code_02104588.h"
#include "main/code_020b20b0.h"
#include "main/code_0200568c.h"

inline Billboard::Billboard() {
    func_020b6494(&mUnk_3c);
    func_02007574((Unk020b6494 *) &mUnk_8c);
    func_02002274(&mUnk_2a0);
    func_02006f38(this);
}

UnkStruct_0210570c::UnkStruct_0210570c(u8 a) : mUnk_2b0(0), mUnk_2b4(0), mUnk_2b8(0) {
    mUnk_2cc = 0;
    mUnk_2d0 = 0;
    mUnk_2d4 = 0x1000;
    mUnk_2d8 = 0x1000;
    mUnk_2dc = 0x1000;
    mUnk_2e0 = 0x1000;
    mUnk_2e4 = 0;
    mUnk_2e8 = 0;
    mUnk_2ec = 0;
    mUnk_2f0 = 0;
    mUnk_2f4 = 0;
    mUnk_2f8 = 0;
    mUnk_2fc = 0;
    mUnk_300 = 0;
    mUnk_302 = 0;
    mUnk_304 = a;
    mUnk_305 = 0;
    *(u32 *) func_02006fb8((Unk02006fb8 *) this) |= 0x20;
}

void UnkStruct_0210570c::func_ov013_02105b1c() {
    func_ov013_02105858();
    func_01ff8b04(this);
    if (mUnk_305 != 0) {
        Vec3 v = *vfunc_08();
        if (v.y != mUnk_2cc) {
            if (v.y > mUnk_2cc) {
                v.y -= mUnk_2d0;
                if (v.y <= mUnk_2cc) {
                    v.y = mUnk_2cc;
                    mUnk_305 = 0;
                }
            } else if (v.y < mUnk_2cc) {
                v.y += mUnk_2d0;
                if (v.y >= mUnk_2cc) {
                    v.y = mUnk_2cc;
                    mUnk_305 = 0;
                }
            }
        }
        func_0200702c(this, &v);
    }
    if (mUnk_2e4 != 0) {
        s32 q = (mUnk_2e0 - mUnk_2d8) / mUnk_2e4;
        mUnk_2d4 += (mUnk_2dc - mUnk_2d4) / mUnk_2e4;
        mUnk_2d8 += q;
        mUnk_2e4--;
        s32 t = mUnk_2d8;
        mUnk_70 = mUnk_2d4;
        mUnk_74 = t;
        mUnk_78 = 0x1000;
    }
    if (mUnk_2f0 != 0) {
        mUnk_2e8 += (mUnk_2ec - mUnk_2e8) / mUnk_2f0;
        mUnk_2f0--;
    }
    if (mUnk_2fc != 0) {
        mUnk_2f4 += (mUnk_2f8 - mUnk_2f4) / mUnk_2fc;
        mUnk_2fc--;
        mUnk_80 = mUnk_2f4;
    }
}

void UnkStruct_0210570c::func_ov013_02105adc() {
    s32 a = mUnk_2e8 >> 12;
    if (a != 0) {
        func_020071f8(this, 0, 0, 3, 21, a, 0);
        func_02007484(this, vfunc_08()->z, 3);
    }
}

void UnkStruct_0210570c::func_ov013_02105aac(Unk02007048B *a) {
    func_02007048(this);
    func_020070c8(this, a);
    func_020021e8(&mUnk_2a0, (u32) mUnk_30, mUnk_304);
}

void UnkStruct_0210570c::func_ov013_02105a88(s32 a) {
    mUnk_2cc = a;
    mUnk_2d0 = 0x140;
    mUnk_305 = 1;
}

void UnkStruct_0210570c::func_ov013_02105a68(s32 a, s32 b) {
    s32 c = a << 12;
    mUnk_2ec = c;
    mUnk_2f0 = b;
    if (b == 0) {
        mUnk_2e8 = c;
    }
}

void UnkStruct_0210570c::func_ov013_02105a24(s32 a, s32 b, s32 c) {
    mUnk_2dc = a;
    mUnk_2e0 = b;
    mUnk_2e4 = c;
    if (c == 0) {
        mUnk_2d4 = a;
        mUnk_2d8 = b;
        s32 d = mUnk_2d8;
        mUnk_70 = mUnk_2d4;
        mUnk_74 = d;
        mUnk_78 = 0x1000;
    }
}

void UnkStruct_0210570c::func_ov013_021059fc(s32 a, s32 b) {
    mUnk_2f8 = a;
    mUnk_2fc = b;
    if (b == 0) {
        mUnk_2f4 = a;
        mUnk_80 = mUnk_2f4;
    }
}

void UnkStruct_0210570c::func_ov013_021059c8(s32 a) {
    if (a == -1) {
        mUnk_2b0 = 0;
    } else {
        mUnk_2b0 = data_ov013_02107260[a];
    }
    mUnk_300 = 0;
    mUnk_302 = 0;
}

static inline u32 func_ov013_02105784_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_ov013_02105784_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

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
                    mUnk_302 = mUnk_2b0[(u32) i].mUnk_02;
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

UnkStruct_02105784::~UnkStruct_02105784() {
    u8 i;
    for (i = 0; i < 2; i++) {
        if (mUnk_0c[i] != 0) {
            delete mUnk_0c[i];
        }
    }
    if (mUnk_00 != 0) {
        func_020b20b0(mUnk_00);
    }
}

inline Billboard::~Billboard() {
    func_020b6480(&mUnk_8c);
    func_020b6480((Unk02007558 *) &mUnk_3c);
}

UnkStruct_0210570c::~UnkStruct_0210570c() {}

void UnkStruct_02105784::func_ov013_02105680() {
    s32 i;
    s32 a = 0;
    s32 b = 0;
    s32 c = -1;
    for (i = 0; i < 2; i++) {
        mUnk_0c[i]->func_ov013_02105b1c();
        switch (mUnk_14[i]) {
            case 1:
                if (mUnk_0c[i]->mUnk_305 == 0) {
                    func_ov013_02105500(9, i);
                }
                break;
            case 7: {
                UnkStruct_0210570c *q = mUnk_0c[i];
                if (func_020020d4(&q->mUnk_2a0, q->mUnk_30) != 0) {
                    func_ov013_02105500(a, i);
                }
                break;
            }
            case 8:
                if (mUnk_0c[i]->mUnk_305 == 0) {
                    func_ov013_02105500(b, i);
                    func_ov013_021054e4(c);
                }
                break;
        }
    }
}

void UnkStruct_02105784::func_ov013_02105664() {
    s32 i;
    for (i = 0; i < 2; i++) {
        mUnk_0c[i]->func_ov013_02105adc();
    }
}
