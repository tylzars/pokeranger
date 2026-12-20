#include "ov000/code_02100b68.h"
#include "main/code_020b46d8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b46fc.h"
#include "code_020c54f0.h"
#include "code_020c5678.h"
#include "vram_load_3d_graphics.h"
#include "file_archive_access_7.h"
#include "main/code_02001184.h"
#include "main/code_02068fa4.h"
#include "registers.h"
#include "main/code_0209b118.h"
#include "main/code_0209b1a4.h"
#include "ov000/code_020fcc28.h"
#include "main/code_020a2fb4.h"

#pragma thumb on

s16 func_ov000_02100f84(s32 a) {
    return data_020df688[((a & 0xffff) >> 4) * 2 + 1];
}

s16 func_ov000_02100f6c(s32 a) {
    return data_020df688[((a & 0xffff) >> 4) * 2];
}

Unk02101820B *func_ov000_02100ebc(Unk02101820B *g, s32 a, void *b, s32 c, s32 d, void *e, s32 f) {
    u32 i;
    g->mUnk_00 = a;
    g->mUnk_04 = c;
    g->mUnk_08 = d;
    g->mUnk_0c = data_ov000_02101ec4->mUnk_00;
    g->mUnk_10 = e != 0 ? data_ov000_02101ec4->mUnk_04 : -1;
    VBlankIntrWait();
    s32 h[8] = {0, 4, 1, 2, 4, 0, 4, 8};
    i = (u32) (h[a] * (d * (2 << func_ov000_02100fa0(c - 1)))) >> 2;
    GX_BeginLoadTex();
    GX_LoadTex(b, data_ov000_02101ec4->mUnk_00, i);
    GX_EndLoadTex();
    if (e != 0) {
        GX_BeginLoadTexPltt();
        func_020c5548(e, data_ov000_02101ec4->mUnk_04, f);
        func_020c54f0();
        data_ov000_02101ec4->mUnk_04 += f;
    }
    data_ov000_02101ec4->mUnk_00 += i;
    return g;
}

static inline s32 func_ov000_02100d68_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

Unk02101820B *func_ov000_02100d68(Unk02101820B *g, s32 a, const u8 *b, s32 c, s32 d, const u8 *e, s32 f) {
    FSFile h;
    FSFile i;
    void *j;
    void *k;
    u32 m;
    g->mUnk_00 = a;
    g->mUnk_04 = c;
    g->mUnk_08 = d;
    g->mUnk_0c = data_ov000_02101ec4->mUnk_00;
    g->mUnk_10 = e != 0 ? data_ov000_02101ec4->mUnk_04 : -1;
    VBlankIntrWait();
    s32 t[8] = {0, 4, 1, 2, 4, 0, 4, 8};
    m = (u32) (t[a] * (d * (2 << func_ov000_02100fa0(c - 1)))) >> 2;
    func_020b46d8(&h, b);
    j = func_020b20e8(((func_020b4554(&h) >> 2) + 1) << 2);
    func_020b44a0(&h, j, 0);
    DC_FlushRange(j, func_020b4554(&h));
    GX_BeginLoadTex();
    GX_LoadTex(j, data_ov000_02101ec4->mUnk_00, m);
    GX_EndLoadTex();
    if (e != 0) {
        func_020b46d8(&i, e);
        k = func_020b20e8(((func_020b4554(&i) >> 2) + 1) << 2);
        func_020b44a0(&i, k, 0);
        DC_FlushRange(k, func_020b4554(&i));
        GX_BeginLoadTexPltt();
        func_020c5548(k, data_ov000_02101ec4->mUnk_04, f);
        func_020c54f0();
        data_ov000_02101ec4->mUnk_04 += f;
        func_020b20b0(k);
        if (func_ov000_02100d68_inline(&i) != 0) {
            FS_CloseFile(&i);
        }
    }
    data_ov000_02101ec4->mUnk_00 += m;
    func_020b20b0(j);
    if (func_ov000_02100d68_inline(&h) != 0) {
        FS_CloseFile(&h);
    }
    return g;
}

// non-matching: size, frame: first division result stored at sp+8 vs sp+4; the first packed word built with lsrs
// r1,r0,#16 and lsls r0,r1,#16 vs lsrs r0,r0,#16 and lsls r1,r0,#16; the second packed word with adds r3,r0,#0 at +0x54
// and orrs r3,r6 at +0x58 vs adds r6,r0,#0 at +0x54 and orrs r6,r1 at +0x56; one packed word spilled to sp+4 vs kept in
// a register; 8 bytes larger
void func_ov000_02100c84(Unk02101820B *a, s32 b, s32 c, s32 d) {
    s32 e = _s32_div_f(b - 0x80000, 0x80);
    s32 f = _s32_div_f(-(c - 0x60000), 0x60);
    u32 g = (u32) (a->mUnk_04 << 12) >> 8;
    s32 h = _u32_div_f(a->mUnk_08 << 12, 0xc0);
    reg_G3_TEXCOORD = 0;
    u32 n = (u16) (s16) (f + h);
    u32 i = n << 16;
    reg_G3_VTX_16 = (u16) (s16) (e - g) | i;
    reg_G3_VTX_16 = (u16) (s16) d;
    reg_G3_TEXCOORD = (u16) (a->mUnk_04 << 20 >> 16);
    u32 o = (u16) (s16) (e + g);
    reg_G3_VTX_XY = o | i;
    reg_G3_TEXCOORD = (u16) (a->mUnk_04 << 20 >> 16) | (u16) (a->mUnk_08 << 20 >> 16) << 16;
    u32 j = (u16) (s16) (f - h) << 16;
    reg_G3_VTX_XY = o | j;
    reg_G3_TEXCOORD = (u16) (a->mUnk_08 << 20 >> 16) << 16;
    reg_G3_VTX_XY = n | j;
}

// non-matching: size, frame: first division result stored at sp+16 vs sp+12; the first packed word built with lsrs
// r1,r0,#16 and lsls r0,r1,#16 vs lsrs r0,r0,#16 and lsls r1,r0,#16; the second packed word with adds r3,r0,#0 at +0x88
// and orrs r3,r6 at +0x8c vs adds r6,r0,#0 at +0x88 and orrs r6,r1 at +0x8a; one subtract result spilled to sp+12 vs
// kept in a register; 8 bytes larger
void func_ov000_02100b68(Unk02101820B *a, s32 b, s32 c, s32 d, s32 e) {
    s32 f = _s32_div_f(b - 0x80000, 0x80);
    s32 g = _s32_div_f(-(c - 0x60000), 0x60);
    s64 h = e;
    s32 i = (s32) (((s64) (s32) ((u32) (a->mUnk_04 << 12) >> 8) * h + 0x800) >> 12);
    s64 m = _u32_div_f(a->mUnk_08 << 12, 0xc0);
    s32 j = (s32) ((m * h + 0x800) >> 12);
    reg_G3_TEXCOORD = 0;
    u32 n = (u16) (s16) (g + j);
    u32 k = n << 16;
    reg_G3_VTX_16 = (u16) (s16) (f - i) | k;
    reg_G3_VTX_16 = (u16) (s16) d;
    reg_G3_TEXCOORD = (u16) (a->mUnk_04 << 20 >> 16);
    u32 o = (u16) (s16) (f + i);
    reg_G3_VTX_XY = o | k;
    reg_G3_TEXCOORD = (u16) (a->mUnk_04 << 20 >> 16) | (u16) (a->mUnk_08 << 20 >> 16) << 16;
    u32 l = (u16) (s16) (g - j) << 16;
    reg_G3_VTX_XY = o | l;
    reg_G3_TEXCOORD = (u16) (a->mUnk_08 << 20 >> 16) << 16;
    reg_G3_VTX_XY = n | l;
}
