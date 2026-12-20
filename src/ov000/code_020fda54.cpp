#include "ov000/code_020fda54.h"
#include "ov000/code_02100910.h"
#include "ov000/code_02100b68.h"
#include "ov000/code_02100d68.h"
#include "ov000/code_02100ebc.h"
#include "ov000/code_02100f6c.h"
#include "ov000/code_02100f84.h"
#include "ov000/code_02100fa0.h"
#include "main/code_02006e80.h"
#include "main/code_020b20b0.h"
#include "main/code_020b6714.h"
#include "main/code_020b46fc.h"
#include "registers.h"
#include "code_020c39b8.h"
#include "ov000/code_020fc400.h"
#include "main/code_020b0be8.h"
#include "ov000/code_020ff6f0.h"

// non-matching: regs, order: the word at +0x16c is loaded through r6 after the shifts, not through r0 before them with
// its address kept in r2; the compare against 2 loads it again through r0, not [r2,#0]; 17 words differ
void UnkStruct_021017fc::func_ov000_020fdf3c(s32 a, s32 b, s32 c, s32 d) {
    reg_G3_MTX_MODE = 3;
    reg_G3_MTX_TRANS = 0xd0000;
    reg_G3_MTX_TRANS = 0xb0000;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(func_ov000_02100f6c(d), func_ov000_02100f84(d));
    reg_G3_MTX_TRANS = 0xfff30000;
    reg_G3_MTX_TRANS = 0xfff50000;
    reg_G3_MTX_TRANS = 0;
    func_ov000_020fdf3c_inline(mUnk_16c.mUnk_00, func_ov000_02100fa0(mUnk_16c.mUnk_04 - 1) - 2,
                               func_ov000_02100fa0(mUnk_16c.mUnk_08 - 1) - 2, mUnk_16c.mUnk_0c, 0xf);
    if (mUnk_16c.mUnk_10 != -1) {
        s32 z = 0;
        if (mUnk_16c.mUnk_00 == 2) {
            z = 1;
        }
        reg_G3_TEXPLTT_BASE = mUnk_16c.mUnk_10 >> (4 - z);
    }
    reg_G3_BEGIN_VTXS = 1;
    func_ov000_02100b68(&mUnk_16c, a << 12, b << 12, (-c * 5) / 0x1000, c);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();
}

// non-matching: size, frame: the first parameter is stored at [sp,#20], the second at [sp,#24], the third at [sp,#28]
// and the word at +0x1a0 is held in r7; the first parameter should be in r7, the second and third at [sp,#20] and
// [sp,#24] and the word at +0x1a0 at [sp,#28]; the stack parameter at [sp,#60] is not copied to r4; 4 bytes smaller
void UnkStruct_021017fc::func_ov000_020fde14(s32 a, s32 b, s32 c, s16 d, s32 e, u8 f) {
    s16 g = 6 - e % 7;
    func_ov000_020fdf3c_inline(mUnk_194.mUnk_00, func_ov000_02100fa0(mUnk_194.mUnk_04 - 1) - 2,
                               func_ov000_02100fa0(mUnk_194.mUnk_08 - 1) - 2, mUnk_194.mUnk_0c, 0xf);
    if (mUnk_194.mUnk_10 != -1) {
        s32 z = 0;
        if (mUnk_194.mUnk_00 == 2) {
            z = 1;
        }
        reg_G3_TEXPLTT_BASE = mUnk_194.mUnk_10 >> (4 - z);
    }
    reg_G3_BEGIN_VTXS = 1;
    if (f == 0) {
        func_ov000_02100910(&mUnk_194, 0, (s16) (g * 27), 0x23, (s16) ((g + 1) * 27), a << 12, b << 12, c, d);
    } else {
        func_ov000_02100910(&mUnk_194, 0x23, (s16) (g * 27), 0, (s16) ((g + 1) * 27), a << 12, b << 12, c, d);
    }
    reg_G3_END_VTXS = 0;
}

UnkStruct_02101820::UnkStruct_02101820() {
    func_ov000_02100d68(OFFSET_PTR(Unk02101820B, this, 4), 1, data_ov000_02101e34, 0xc4, 0x66, data_ov000_02101e14,
                        0x200);
    func_ov000_02100d68(OFFSET_PTR(Unk02101820B, this, 0x18), 1, data_ov000_02101df0, 0xb5, 0x73, data_ov000_02101dcc,
                        0x200);
    func_ov000_02100d68(OFFSET_PTR(Unk02101820B, this, 0x2c), 1, data_ov000_02101dac, 0x82, 0x5a, data_ov000_02101d8c,
                        0x40);
    func_ov000_02100d68(OFFSET_PTR(Unk02101820B, this, 0x40), 6, data_ov000_02101d6c, 0xfd, 0x32, data_ov000_02101d4c,
                        0x40);
    func_ov000_02100ebc(OFFSET_PTR(Unk02101820B, this, 0x54), 6, data_ov000_02101008, 0x10, 8, data_ov000_02100fc4,
                        0x10);
    func_ov000_02100d68(OFFSET_PTR(Unk02101820B, this, 0x68), 3, data_ov000_02101d34, 0x100, 0x20, data_ov000_02101d1c,
                        0x20);
}

// non-matching: size, frame: the constructor of the member at +0x20 follows cmp r0, #0 / beq.n, which is absent; 4
// bytes larger
UnkStruct_020fdb7c *UnkStruct_020fdb7c::func_ov000_020fdb7c() {
    mUnk_08 = 0;
    mUnk_0c = 0;
    mUnk_0e = 1;
    mUnk_0f = 0;
    mUnk_14 = 0;
    mUnk_18 = 0;
    mUnk_1c = 0;
    new (&mUnk_20) UnkStruct_020b7ac8();
    G3X_InitMtxStack();
    reg_G2_BLDCNT = 0;
    reg_G3_SWAP_BUFFERS = 2;
    G3X_SetClearColor(0, 31, 0x7fff, 63, 0);
    reg_G3_VIEWPORT = 0xbfff0000;
    Unk020fdb7cB *a = new Unk020fdb7cB;
    if (a != 0) {
        a->mUnk_00 = 0;
        a->mUnk_04 = 0;
        data_ov000_02101ec4 = a;
        func_ov000_02100d68(&a->mUnk_08, 1, data_ov000_02101e94, 0x80, 0x80, data_ov000_02101e7c, 0x40);
        func_ov000_02100d68(&a->mUnk_1c, 1, data_ov000_02101e68, 0x20, 0x20, data_ov000_02101e54, 0x40);
    }
    mUnk_00 = a;
    mUnk_04 = (UnkStruct_021017fc *) UnkStruct_021017fc::operator new(0x1a8);
    UnkStruct_021017fc *b = mUnk_04;
    if (b != 0) {
        *(void **) b = data_ov000_02101820;
        func_ov000_02100d68(OFFSET_PTR(Unk02101820B, b, 4), 1, data_ov000_02101e34, 0xc4, 0x66, data_ov000_02101e14,
                            0x200);
        func_ov000_02100d68(OFFSET_PTR(Unk02101820B, b, 0x18), 1, data_ov000_02101df0, 0xb5, 0x73, data_ov000_02101dcc,
                            0x200);
        func_ov000_02100d68(OFFSET_PTR(Unk02101820B, b, 0x2c), 1, data_ov000_02101dac, 0x82, 0x5a, data_ov000_02101d8c,
                            0x40);
        func_ov000_02100d68(OFFSET_PTR(Unk02101820B, b, 0x40), 6, data_ov000_02101d6c, 0xfd, 0x32, data_ov000_02101d4c,
                            0x40);
        func_ov000_02100ebc(OFFSET_PTR(Unk02101820B, b, 0x54), 6, data_ov000_02101008, 0x10, 8, data_ov000_02100fc4,
                            0x10);
        func_ov000_02100d68(OFFSET_PTR(Unk02101820B, b, 0x68), 3, data_ov000_02101d34, 0x100, 0x20, data_ov000_02101d1c,
                            0x20);
        *(void **) b = data_ov000_021017fc;
        func_ov000_02100d68(OFFSET_PTR(Unk02101820B, b, 0x7c), 4, data_ov000_02101d04, 0x100, 0xc0, data_ov000_02101cec,
                            0x200);
        func_ov000_02100d68(OFFSET_PTR(Unk02101820B, b, 0x90), 1, data_ov000_02101cd8, 0x6c, 0x2f, data_ov000_02101cc4,
                            0x40);
        func_ov000_02100d68(OFFSET_PTR(Unk02101820B, b, 0xa4), 1, data_ov000_02101cb0, 0x6c, 0x2f, data_ov000_02101c9c,
                            0x40);
        func_ov000_02100d68(OFFSET_PTR(Unk02101820B, b, 0xb8), 1, data_ov000_02101c88, 0x6c, 0x2f, data_ov000_02101c74,
                            0x40);
        func_ov000_02100d68(OFFSET_PTR(Unk02101820B, b, 0xcc), 1, data_ov000_02101c60, 0x12, 0x17, data_ov000_02101c4c,
                            0x40);
        func_ov000_02100d68(OFFSET_PTR(Unk02101820B, b, 0xe0), 1, data_ov000_02101c38, 6, 7, data_ov000_02101c24, 0x40);
        func_ov000_02100d68(OFFSET_PTR(Unk02101820B, b, 0xf4), 1, data_ov000_02101c0c, 0x24, 0xb4, data_ov000_02101bf4,
                            0x40);
    }
    return this;
}

UnkStruct_020fdb7c *UnkStruct_020fdb7c::func_ov000_020fdb38() {
    func_020b20b0(mUnk_04);
    Unk020fdb7cB *a = mUnk_00;
    if (a != 0) {
        data_ov000_02101ec4 = 0;
        func_020b20cc(a);
    }
    func_020b6750(data_020f5008, 30);
    func_020b6750(data_020f5008, 31);
    mUnk_20.UnkStruct_020b7ac8::~UnkStruct_020b7ac8();
    return this;
}
