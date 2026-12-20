#include "ov001/code_020fe6b8.h"
#include "ov001/code_020feaf0.h"
#include "main/code_020b46d8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_02001184.h"
#include "main/code_020b46fc.h"
#include "code_020c54f0.h"
#include "code_020c5678.h"
#include "vram_load_3d_graphics.h"
#include "file_archive_access_7.h"
#include "registers.h"
#include "ov001/code_020fad9c.h"
#include "main/code_0209b118.h"
#include "main/code_0209b1a4.h"
#include "main/code_020a2fb4.h"

extern s16 data_020df688[];

#pragma thumb on

static inline s32 func_ov001_020fe8b8_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

s16 func_ov001_020fead4(s32 a) {
    return data_020df688[(((a & 0xffff) >> 4) << 1) + 1];
}

s16 func_ov001_020feabc(s32 a) {
    return data_020df688[((a & 0xffff) >> 4) << 1];
}

Unk020fb59cC *func_ov001_020fe8b8(Unk020fb59cC *a, s32 b, const u8 *c, s32 d, s32 e, const u8 *f, s32 g) {
    FSFile f1;
    FSFile f2;
    u32 n;
    u32 m;
    void *p;
    void *q;
    a->mUnk_00 = b;
    a->mUnk_04 = d;
    a->mUnk_08 = e;
    a->mUnk_0c = data_ov001_020ff620->mUnk_00;
    a->mUnk_10 = f != 0 ? data_ov001_020ff620->mUnk_04 : -1;
    VBlankIntrWait();
    s32 t[8] = {0, 4, 1, 2, 4, 0, 4, 8};
    n = (u32) (t[b] * (e * (2 << func_ov001_020feaf0(d - 1)))) >> 2;
    func_020b46d8(&f1, c);
    p = func_020b20e8(((func_020b4554(&f1) >> 2) + 1) << 2);
    func_020b44a0(&f1, p, 0);
    DC_FlushRange(p, func_020b4554(&f1));
    GX_BeginLoadTex();
    GX_LoadTex(p, data_ov001_020ff620->mUnk_00, n);
    GX_EndLoadTex();
    if (f != 0) {
        func_020b46d8(&f2, f);
        q = func_020b20e8(((func_020b4554(&f2) >> 2) + 1) << 2);
        func_020b44a0(&f2, q, 0);
        DC_FlushRange(q, func_020b4554(&f2));
        GX_BeginLoadTexPltt();
        func_020c5548(q, data_ov001_020ff620->mUnk_04, g);
        func_020c54f0();
        data_ov001_020ff620->mUnk_04 += g;
        func_020b20b0(q);
        if (func_ov001_020fe8b8_inline(&f2) != 0) {
            FS_CloseFile(&f2);
        }
    }
    data_ov001_020ff620->mUnk_00 += n;
    func_020b20b0(p);
    if (func_ov001_020fe8b8_inline(&f1) != 0) {
        FS_CloseFile(&f1);
    }
    return a;
}

Unk020fb59cC *func_ov001_020fea0c(Unk020fb59cC *a, s32 b, const void *c, s32 d, s32 e, const void *f, s32 g) {
    u32 n;
    a->mUnk_00 = b;
    a->mUnk_04 = d;
    a->mUnk_08 = e;
    a->mUnk_0c = data_ov001_020ff620->mUnk_00;
    a->mUnk_10 = f != 0 ? data_ov001_020ff620->mUnk_04 : -1;
    VBlankIntrWait();
    s32 t[8] = {0, 4, 1, 2, 4, 0, 4, 8};
    n = (u32) (t[b] * (e * (2 << func_ov001_020feaf0(d - 1)))) >> 2;
    GX_BeginLoadTex();
    GX_LoadTex(c, data_ov001_020ff620->mUnk_00, n);
    GX_EndLoadTex();
    if (f != 0) {
        GX_BeginLoadTexPltt();
        func_020c5548(f, data_ov001_020ff620->mUnk_04, g);
        func_020c54f0();
        data_ov001_020ff620->mUnk_04 += g;
    }
    data_ov001_020ff620->mUnk_00 += n;
    return a;
}

// non-matching: pool, regs, order: the divide by 192 and the shift of the +4 member come before the divides by 128 and
// 96 instead of after them; 49 words differ
void func_ov001_020fe7d4(Unk020fb59cC *a, s32 b, s32 c, s32 d) {
    s32 t1;
    s32 t2;
    u32 r4;
    u32 r2;
    t1 = (b - 0x80000) / 128;
    t2 = -(c - 0x60000) / 96;
    r2 = (u32) (a->mUnk_08 << 12) / 192;
    r4 = (u32) (a->mUnk_04 << 12) >> 8;
    reg_G3_TEXCOORD = 0;
    reg_G3_VTX_16 = (u16) (s16) (t1 - r4) | ((u16) (s16) (t2 + r2) << 16);
    reg_G3_VTX_16 = (u16) (s16) d;
    reg_G3_TEXCOORD = (u16) (s16) (a->mUnk_04 << 4);
    reg_G3_VTX_XY = (u16) (s16) (t1 + r4) | ((u16) (s16) (t2 + r2) << 16);
    reg_G3_TEXCOORD = (u16) (s16) (a->mUnk_04 << 4) | ((u16) (s16) (a->mUnk_08 << 4) << 16);
    reg_G3_VTX_XY = (u16) (s16) (t1 + r4) | ((u16) (s16) (t2 - r2) << 16);
    reg_G3_TEXCOORD = (u16) (s16) (a->mUnk_08 << 4) << 16;
    reg_G3_VTX_XY = (u16) (s16) (t1 - r4) | ((u16) (s16) (t2 - r2) << 16);
}

void func_ov001_020fe6b8(Unk020fb59cC *a, s32 b, s32 c, s32 d, s32 e) {
    s32 t1 = (b - 0x80000) / 128;
    s32 t2 = -(c - 0x60000) / 96;
    s32 r4 = (func_020d8bb4((s32) ((u32) (a->mUnk_04 << 12) >> 8), e) + 0x800) >> 12;
    s32 r2 = (func_020d8bb4((s32) ((u32) (a->mUnk_08 << 12) / 192), e) + 0x800) >> 12;
    reg_G3_TEXCOORD = 0;
    reg_G3_VTX_16 = (u16) (s16) (t1 - r4) | ((u16) (s16) (t2 + r2) << 16);
    reg_G3_VTX_16 = (u16) (s16) d;
    reg_G3_TEXCOORD = (u16) (s16) (a->mUnk_04 << 4);
    reg_G3_VTX_XY = (u16) (s16) (t1 + r4) | ((u16) (s16) (t2 + r2) << 16);
    reg_G3_TEXCOORD = (u16) (s16) (a->mUnk_04 << 4) | ((u16) (s16) (a->mUnk_08 << 4) << 16);
    reg_G3_VTX_XY = (u16) (s16) (t1 + r4) | ((u16) (s16) (t2 - r2) << 16);
    reg_G3_TEXCOORD = (u16) (s16) (a->mUnk_08 << 4) << 16;
    reg_G3_VTX_XY = (u16) (s16) (t1 - r4) | ((u16) (s16) (t2 - r2) << 16);
}
