#include "ov001/code_020fb59c.h"
#include "registers.h"
#include "main/code_02006e80.h"
#include "code_020c39b8.h"
#include "main/code_020b6714.h"
#include "main/code_02074ad4.h"
#include "ov001/code_020fe6b8.h"
#include "main/code_020a604c.h"
#include "ov001/code_020fd240.h"
#include "ov001/code_020feaf0.h"

#pragma thumb on
#pragma auto_inline on

inline Unk020fb6ccB::Unk020fb6ccB() : mUnk_00(0), mUnk_04(0) {
    data_ov001_020ff620 = this;
    func_ov001_020fe8b8(&mUnk_08, 1, data_ov001_020ff604, 0x80, 0x80, data_ov001_020ff5ec, 0x40);
    func_ov001_020fe8b8(&mUnk_1c, 1, data_ov001_020ff5d8, 0x20, 0x20, data_ov001_020ff5c4, 0x40);
}

inline Unk020fb6ccB::~Unk020fb6ccB() {
    data_ov001_020ff620 = 0;
}

// non-matching: regs, order: the word at +0x16c loaded after the three shifts via r0 and r6 vs before them with the
// address in r2; the compare against 2 and the later shift in r0/r1/r2 vs r2/r0/r1
void func_ov001_020fba8c(UnkStruct_020fb6ccC *a, s32 b, s32 c, s32 d, s32 e) {
    s32 v;
    s32 u;
    u32 t;
    reg_G3_MTX_MODE = 3;
    reg_G3_MTX_TRANS = 0xd0000;
    reg_G3_MTX_TRANS = 0xb0000;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(func_ov001_020feabc(e), func_ov001_020fead4(e));
    reg_G3_MTX_TRANS = 0xfff30000;
    reg_G3_MTX_TRANS = 0xfff50000;
    reg_G3_MTX_TRANS = 0;
    t = a->mUnk_16c.mUnk_0c;
    u = func_ov001_020feaf0(a->mUnk_16c.mUnk_08 - 1) - 2;
    v = func_ov001_020feaf0(a->mUnk_16c.mUnk_04 - 1) - 2;
    reg_G3_TEXIMAGE_PARAM =
        (u << 23) | ((v << 20) | (((t >> 3) | (a->mUnk_16c.mUnk_00 << 26)) | 0x40000000)) | 0x200f0000;
    if (a->mUnk_16c.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) a->mUnk_16c.mUnk_10 >> (4 - (a->mUnk_16c.mUnk_00 == 2 ? 1 : 0));
    }
    reg_G3_BEGIN_VTXS = 1;
    func_ov001_020fe6b8(&a->mUnk_16c, b << 12, c << 12, (-d * 5) / 0x1000, d);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();
}

// non-matching: size, frame: 4 bytes smaller; the +0x1a0 word in r6 and the second call result spilled at sp+32 vs
// both call results in r6 and r2 and the +0x1a0 word spilled at sp+28; the shift left by 12 of the second parameter
// reads sp+20 vs r7
void func_ov001_020fb964(UnkStruct_020fb6ccC *a, s32 b, s32 c, s32 d, s16 e, s32 f, u8 g) {
    s16 h = 6 - f % 7;
    s32 v;
    s32 u;
    u32 t;
    t = a->mUnk_194.mUnk_0c;
    u = func_ov001_020feaf0(a->mUnk_194.mUnk_08 - 1) - 2;
    v = func_ov001_020feaf0(a->mUnk_194.mUnk_04 - 1) - 2;
    reg_G3_TEXIMAGE_PARAM =
        (u << 23) | ((v << 20) | (((t >> 3) | (a->mUnk_194.mUnk_00 << 26)) | 0x40000000)) | 0x200f0000;
    if (a->mUnk_194.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) a->mUnk_194.mUnk_10 >> (4 - (a->mUnk_194.mUnk_00 == 2 ? 1 : 0));
    }
    reg_G3_BEGIN_VTXS = 1;
    if (g == 0) {
        func_ov001_020fe460(&a->mUnk_194, 0, (s16) (h * 27), 0x23, (s16) ((h + 1) * 27), b << 12, c << 12, d, e);
    } else {
        func_ov001_020fe460(&a->mUnk_194, 0x23, (s16) (h * 27), 0, (s16) ((h + 1) * 27), b << 12, c << 12, d, e);
    }
    reg_G3_END_VTXS = 0;
}

UnkStruct_020fb59c::UnkStruct_020fb59c() {
    func_ov001_020fe8b8(&mUnk_04, 1, data_ov001_020ff5a4, 0xc4, 0x66, data_ov001_020ff584, 0x200);
    func_ov001_020fe8b8(&mUnk_18, 1, data_ov001_020ff560, 0xb5, 0x73, data_ov001_020ff53c, 0x200);
    func_ov001_020fe8b8(&mUnk_2c, 1, data_ov001_020ff51c, 0x82, 0x5a, data_ov001_020ff4fc, 0x40);
    func_ov001_020fe8b8(&mUnk_40, 6, data_ov001_020ff4dc, 0xfd, 0x32, data_ov001_020ff4bc, 0x40);
    func_ov001_020fea0c(&mUnk_54, 6, data_ov001_020feb40, 0x10, 8, data_ov001_020feafc, 0x10);
    func_ov001_020fe8b8(&mUnk_68, 3, data_ov001_020ff4a4, 0x100, 0x20, data_ov001_020ff48c, 0x20);
}

inline UnkStruct_020fb6ccC::UnkStruct_020fb6ccC() {
    func_ov001_020fe8b8(&mUnk_7c, 4, data_ov001_020ff474, 0x100, 0xc0, data_ov001_020ff45c, 0x200);
    func_ov001_020fe8b8(&mUnk_90, 1, data_ov001_020ff448, 0x6c, 0x2f, data_ov001_020ff434, 0x40);
    func_ov001_020fe8b8(&mUnk_a4, 1, data_ov001_020ff420, 0x6c, 0x2f, data_ov001_020ff40c, 0x40);
    func_ov001_020fe8b8(&mUnk_b8, 1, data_ov001_020ff3f8, 0x6c, 0x2f, data_ov001_020ff3e4, 0x40);
    func_ov001_020fe8b8(&mUnk_cc, 1, data_ov001_020ff3d0, 0x12, 0x17, data_ov001_020ff3bc, 0x40);
    func_ov001_020fe8b8(&mUnk_e0, 1, data_ov001_020ff3a8, 6, 7, data_ov001_020ff394, 0x40);
    func_ov001_020fe8b8(&mUnk_f4, 1, data_ov001_020ff37c, 0x24, 0xb4, data_ov001_020ff364, 0x40);
}

UnkStruct_020fb6cc::UnkStruct_020fb6cc()
    : mUnk_08(0), mUnk_0c(0), mUnk_0e(1), mUnk_0f(0), mUnk_14(0), mUnk_18(0), mUnk_1c(0) {
    G3X_InitMtxStack();
    reg_G2_BLDCNT = 0;
    reg_G3_SWAP_BUFFERS = 2;
    G3X_SetClearColor(0, 31, 0x7fff, 0x3f, 0);
    reg_G3_VIEWPORT = 0xbfff0000;
    mUnk_00 = new Unk020fb6ccB;
    mUnk_04 = (UnkStruct_020fb6ccC *) func_020b20e8(0x1a8);
    new (mUnk_04) UnkStruct_020fb6ccC;
}

UnkStruct_020fb6cc::~UnkStruct_020fb6cc() {
    func_020b20b0(mUnk_04);
    delete mUnk_00;
    func_020b6750(data_020f5008, 30);
    func_020b6750(data_020f5008, 31);
    func_020a60cc(&mUnk_10, 10);
}

#pragma thumb off
