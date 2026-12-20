#include "ov013/code_02101b54.h"
#include "main/code_020295fc.h"
#include "main/code_0208fc40.h"
#include "main/code_02096248.h"
#include "main/code_020b4f84.h"
#include "ov013/code_020fa440.h"
#include "main/code_02097f74.h"
#include "ov013/code_02103cf8.h"
#include "ov013/code_020fa3a0_ov013.h"
#include "main/code_0202a088.h"
#include "main/code_0208e140.h"
#include "main/code_0208fcd0.h"
#include "ov013/code_02100398.h"
#include "main/code_02001afc.h"
#include "main/code_02029ee4.h"
#include "main/code_020b5148.h"
#include "code_020cbe2c.h"
#include "main/code_02006e80.h"

void func_ov013_021023dc(UnkStruct_021033d4 *a) {
    Unk0208fc40 *p;
    if (a->mUnk_b5d8[0] == 0) {
        p = (Unk0208fc40 *) func_020b2118(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        a->mUnk_b5d8[0] = p;
        func_0208e074(a->mUnk_b5d8[0], a->mUnk_b630, 0, 0, 3, 1, 0);
        func_0208e140(a->mUnk_b5d8[0], 0xd2, 13);
        func_0208e160(a->mUnk_b5d8[0], 0);
        func_0208e114(a->mUnk_b5d8[0], 2, 1);
        func_0208fdb4(a->mUnk_b5d8[0], 1, -112, -16, 112, 16);
        a->mUnk_b5d8[0]->mUnk_69 = 1;
        func_0208e020(a->mUnk_b5d8[0], 1);
        a->func_ov013_021016b4(0, func_02097f74(data_020f474c, 17, 0x00d50002), 0);
    }
    if (a->mUnk_bda2 != 0 && func_02015280(data_020f18ac) != 0 && func_02015244(data_020f18ac) == 0) {
        if (a->mUnk_b5d8[1] == 0) {
            p = (Unk0208fc40 *) func_020b2118(0xa4);
            if (p != 0) {
                func_0208e5cc(p, a->mUnk_b5d8[0]);
                p->mUnk_80 = 0;
            }
            a->mUnk_b5d8[1] = p;
            func_0208e140(a->mUnk_b5d8[1], 0, 0xe0);
            func_0208e160(a->mUnk_b5d8[1], 1);
            func_0208e114(a->mUnk_b5d8[1], 2, 1);
            func_0208fdb4(a->mUnk_b5d8[1], 1, -112, -16, 112, 16);
            a->mUnk_b5d8[1]->mUnk_69 = 1;
            func_0208e020(a->mUnk_b5d8[1], 1);
            a->func_ov013_021016b4(1, func_02097f74(data_020f474c, 17, 0x00d5004d), 0);
        }
    } else {
        a->mUnk_b5d8[1] = 0;
    }
    a->mUnk_b5d8[2] = 0;
}

void func_ov013_02102278(UnkStruct_021033d4 *a) {
    Unk0208fc40 *p;
    if (a->mUnk_b5d8[0] == 0) {
        p = (Unk0208fc40 *) func_020b2118(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        a->mUnk_b5d8[0] = p;
        func_0208e074(a->mUnk_b5d8[0], a->mUnk_b630, 0, 0, 3, 1, 0);
        func_0208e140(a->mUnk_b5d8[0], 0xd2, 13);
        func_0208e160(a->mUnk_b5d8[0], 0);
        func_0208e114(a->mUnk_b5d8[0], 2, 1);
        func_0208fdb4(a->mUnk_b5d8[0], 1, -112, -16, 112, 16);
        a->mUnk_b5d8[0]->mUnk_69 = 1;
        func_0208e020(a->mUnk_b5d8[0], 1);
        a->func_ov013_021016b4(0, func_02097f74(data_020f474c, 17, 0x00d50002), 0);
    }
    if (a->mUnk_b5d8[1] == 0) {
        p = (Unk0208fc40 *) func_020b2118(0xa4);
        if (p != 0) {
            func_0208e5cc(p, a->mUnk_b5d8[0]);
            p->mUnk_80 = 0;
        }
        a->mUnk_b5d8[1] = p;
        func_0208e140(a->mUnk_b5d8[1], 0, 0xe0);
        func_0208e160(a->mUnk_b5d8[1], 1);
        func_0208e114(a->mUnk_b5d8[1], 2, 1);
        func_0208fdb4(a->mUnk_b5d8[1], 1, -112, -16, 112, 16);
        a->mUnk_b5d8[1]->mUnk_69 = 1;
        func_0208e020(a->mUnk_b5d8[1], 1);
        a->func_ov013_021016b4(1, func_02097f74(data_020f474c, 17, 0x00d5001b), 0);
    }
    a->mUnk_b5d8[2] = 0;
}

void UnkStruct_021033d4::func_ov013_0210214c() {
    s32 i;
    Unk0208fc40 *p;
    if (mUnk_b5e4[0] == 0) {
        p = (Unk0208fc40 *) func_020b2118(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        mUnk_b5e4[0] = p;
        func_0208e074(mUnk_b5e4[0], mUnk_b634, 0, 0, 3, 1, 0);
        func_0208e140(mUnk_b5e4[0], 0xd2, 13);
        func_0208e160(mUnk_b5e4[0], 0);
        func_0208e114(mUnk_b5e4[0], 2, 1);
        func_0208fdb4(mUnk_b5e4[0], 1, -104, -10, 104, 10);
        mUnk_b5e4[0]->mUnk_69 = 1;
        func_0208e020(mUnk_b5e4[0], 1);
    }
    for (i = 1; i < 5; i++) {
        if (mUnk_b5e4[i] == 0) {
            p = (Unk0208fc40 *) func_020b2118(0xa4);
            if (p != 0) {
                func_0208e5cc(p, mUnk_b5e4[0]);
                p->mUnk_80 = 0;
            }
            mUnk_b5e4[i] = p;
            func_0208e140(mUnk_b5e4[i], 0, 0xe0);
            func_0208e160(mUnk_b5e4[i], i);
            func_0208e114(mUnk_b5e4[i], 2, 1);
            func_0208fdb4(mUnk_b5e4[i], 1, -104, -10, 104, 10);
            mUnk_b5e4[i]->mUnk_69 = 1;
            func_0208e020(mUnk_b5e4[i], 1);
        }
    }
}

// non-matching: regs, order: ldrb from sp #168 through add r1, sp, #152 at +0xfc vs ldr r1, [sp, #168]; 2 bytes larger
void func_ov013_02101ff8(UnkStruct_021033d4 *a, u32 b, s32 c, s32 d, u8 e) {
    Unk020b4f84 u;
    FSFile f;
    Unk0208fc40 *p;
    if (a->mUnk_b5c0 == 0) {
        func_020b5124(&u);
        func_020cbe2c(&f);
        func_020b45b8(&f, data_ov013_02107f94);
        a->mUnk_b5c0 = func_020b20e8(func_ov013_02101c6c_inline(&f, 1));
        func_020b44a0(&f, a->mUnk_b5c0, 0);
        DC_FlushRange(a->mUnk_b5c0, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_b5c0, func_020b4554(&f));
        a->mUnk_b638 = (s32) func_020b4f84(&u, 0);
        if (func_ov013_02100398_inline2(&f) != 0) {
            FS_CloseFile(&f);
        }
    }
    if (a->mUnk_b5f8 == 0) {
        p = (Unk0208fc40 *) func_020b2118(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        a->mUnk_b5f8 = p;
        func_0208e074(a->mUnk_b5f8, a->mUnk_b638, 0, 2, 2, 1, 1);
        func_0208df64(a->mUnk_b5f8, 2, 2, -1);
        func_0208e140(a->mUnk_b5f8, c, d);
        func_0208e160(a->mUnk_b5f8, 0);
        func_0208e114(a->mUnk_b5f8, e, 0);
        func_0208fdb4(a->mUnk_b5f8, 1, -40, -10, 40, 10);
        a->mUnk_b5f8->mUnk_69 = 1;
        func_0208e020(a->mUnk_b5f8, 0);
    }
    a->func_ov013_021013d0(b);
}

void func_ov013_02101e78(UnkStruct_021033d4 *a) {
    Unk020b4f84 u;
    FSFile f;
    Unk0208fc40 *p;
    if (a->mUnk_b5c4 == 0) {
        func_020b5124(&u);
        func_020cbe2c(&f);
        func_020b45b8(&f, data_ov013_02107f7c);
        a->mUnk_b5c4 = func_020b20e8(func_ov013_02101c6c_inline(&f, 1));
        func_020b44a0(&f, a->mUnk_b5c4, 0);
        DC_FlushRange(a->mUnk_b5c4, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_b5c4, func_020b4554(&f));
        a->mUnk_b63c = (s32) func_020b4f84(&u, 0);
        if (func_ov013_02100398_inline2(&f) != 0) {
            FS_CloseFile(&f);
        }
    }
    if (a->mUnk_b5fc == 0) {
        p = (Unk0208fc40 *) func_020b2118(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        a->mUnk_b5fc = p;
        func_0208e074(a->mUnk_b5fc, a->mUnk_b63c, 0, 2, 2, 1, 1);
        func_0208df64(a->mUnk_b5fc, 2, 2, -1);
        func_0208e140(a->mUnk_b5fc, 0x80, 0x58 - a->mUnk_bd64);
        func_0208e160(a->mUnk_b5fc, 0);
        func_0208e114(a->mUnk_b5fc, 1, 0);
        func_0208fdb4(a->mUnk_b5fc, 1, -48, -24, 48, 24);
        a->mUnk_b5fc->mUnk_69 = 1;
        func_0208e020(a->mUnk_b5fc, 0);
    }
    a->func_ov013_02101260();
    if (a->mUnk_b620 != 0) {
        func_02029f5c(a->mUnk_b620, 0);
        func_02029ee4(a->mUnk_b620, 1);
        func_0208e448(a->mUnk_b5fc, a->mUnk_b620, 31, 7);
    }
}

void func_ov013_02101d70(UnkStruct_021033d4 *a) {
    Unk020b4f84 u;
    FSFile f;
    Unk020295fc *p;
    if (a->mUnk_b5d0 == 0) {
        func_020b5124(&u);
        func_020cbe2c(&f);
        func_020b45b8(&f, data_ov013_02107f64);
        a->mUnk_b5d0 = func_020b20e8(func_ov013_02101c6c_inline(&f, 1));
        func_020b44a0(&f, a->mUnk_b5d0, 0);
        DC_FlushRange(a->mUnk_b5d0, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_b5d0, func_020b4554(&f));
        a->mUnk_b640 = (s32) func_020b4f84(&u, 0);
        if (func_ov013_02100398_inline2(&f) != 0) {
            FS_CloseFile(&f);
        }
    }
    if (a->mUnk_b624 == 0) {
        p = new Unk020295fc(0);
        a->mUnk_b624 = p;
        func_0202a088(a->mUnk_b624, a->mUnk_b640, 0, 1);
        func_02029f10(a->mUnk_b624, 0xa1, 0x84 - a->mUnk_bd64);
        func_0202a148(a->mUnk_b624, 0);
        func_02029ee4(a->mUnk_b624, 1);
        func_02029f5c(a->mUnk_b624, 0);
    }
    a->func_ov013_02100f94();
}

void func_ov013_02101c6c(UnkStruct_021033d4 *a) {
    Unk020b4f84 u;
    FSFile f;
    Unk020295fc *p;
    if (a->mUnk_b5d4 == 0) {
        func_020b5124(&u);
        func_020cbe2c(&f);
        func_020b45b8(&f, data_ov013_02107f48);
        a->mUnk_b5d4 = func_020b20e8(func_ov013_02101c6c_inline(&f, 1));
        func_020b44a0(&f, a->mUnk_b5d4, 0);
        DC_FlushRange(a->mUnk_b5d4, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_b5d4, func_020b4554(&f));
        a->mUnk_b644 = (s32) func_020b4f84(&u, 0);
        if (func_ov013_02100398_inline2(&f) != 0) {
            FS_CloseFile(&f);
        }
    }
    if (a->mUnk_b628 == 0) {
        p = new Unk020295fc(32);
        a->mUnk_b628 = p;
        func_0202a088(a->mUnk_b628, a->mUnk_b644, 0, 1);
        func_02029f10(a->mUnk_b628, 0x80 - a->mUnk_bd66, 0x7c);
        func_0202a148(a->mUnk_b628, 0);
        func_02029ee4(a->mUnk_b628, 0);
        func_02029f5c(a->mUnk_b628, 0);
    }
}

void func_ov013_02101c38(UnkStruct_021033d4 *a, s32 b, s32 c) {
    Unk0208fc40 *p = a->mUnk_b5f8;
    if (p != 0) {
        c = c - a->mUnk_bd64;
        if (c < 0) {
            c += 0x200;
        }
        if (c > 0xc0) {
            c = 0xc0;
        }
        func_0208e140(p, b, c);
    }
}

void func_ov013_02101c04(UnkStruct_021033d4 *a) {
    Unk0208fc40 *p = a->mUnk_b5fc;
    s32 c;
    if (p != 0) {
        c = 0x58 - a->mUnk_bd64;
        if (c < 0) {
            c += 0x200;
        }
        func_0208e140(p, 0x80, c);
    }
}

void func_ov013_02101bc8(UnkStruct_021033d4 *a) {
    Unk020295fc *p = a->mUnk_b624;
    s32 c;
    if (p != 0) {
        c = 0x84 - a->mUnk_bd64;
        if (c < 0) {
            c += 0x200;
        }
        if (c > 0xc0) {
            c = 0xc0;
        }
        func_02029f10(p, 0xa1, c);
    }
}

void func_ov013_02101b94(UnkStruct_021033d4 *a) {
    Unk020295fc *p = a->mUnk_b628;
    s32 c;
    if (p != 0) {
        c = 0x80 - a->mUnk_bd66;
        if (c < 0) {
            c += 0x200;
        }
        func_02029f10(p, c, 0x7c);
    }
}

void func_ov013_02101b54(UnkStruct_021033d4 *a) {
    UnkStruct_ov013_020fa3a0 *p = a->mUnk_b618;
    s32 c;
    if (p != 0 && p->mUnk_4d != 0) {
        c = 0xe4 - a->mUnk_bd66;
        if (c < 0) {
            c += 0x200;
        }
        func_02029f10(p, c, 0x14);
    }
}
