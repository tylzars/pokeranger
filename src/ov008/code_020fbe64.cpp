#include "ov008/code_020fbe64.h"
#include "main/code_020b46d8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b46fc.h"
#include "code_020c52ec.h"
#include "file_archive_access_7.h"
#include "main/code_020a9470.h"
#include "main/code_020b6508.h"
#include "main/code_020b1064.h"
#include "main/code_0209b2f0.h"
#include "main/code_020d93b4.h"
#include "code_020c39b8.h"
#include "cpu_copy_fill.h"
#include "registers.h"
#include "ov008/code_020fa3a0_ov008.h"
#include "main/code_02096248.h"
#include "code_020d2b04.h"
#include "code_020d3544.h"
#include "code_020d3510.h"
#include "fixed_arctangent.h"
#include "code_020c1734.h"
#include "code_020c1504.h"

static const StaffrollKomaTable gStaffrollKomaTable = {
    {{-47, -25}, {-50, -22}, {-53, -18}, {-57, -14}, {-60, -11}, {-64, -7},  {-69, -4},  {-74, -4},  {-77, -6},
     {-77, -11}, {-75, -14}, {-74, -16}, {-73, -17}, {-72, -17}, {-71, -18}, {-71, -18}, {-70, -18}, {-69, -19},
     {-66, -19}, {-61, -19}, {-54, -17}, {-47, -14}, {-40, -14}, {-34, -16}, {-30, -18}, {-27, -19}, {-25, -21},
     {-21, -26}, {-18, -32}, {-17, -34}, {-17, -35}, {-17, -36}, {-17, -37}, {-17, -38}, {-19, -39}, {-22, -39},
     {-25, -35}, {-29, -29}, {-36, -21}, {-44, -11}, {-52, 0},   {-58, 10},  {-63, 20},  {-70, 23},  {-71, 22},
     {-71, 22},  {-71, 22},  {-72, 21},  {-73, 20},  {-73, 18},  {-71, 15},  {-67, 11},  {-60, 7},   {-52, 2},
     {-45, -1},  {-39, -6},  {-35, -9},  {-35, -10}, {-36, -10}, {-36, -10}, {-37, -9},  {-39, -6},  {-43, -2},
     {-46, 3},   {-49, 9},   {-52, 16},  {-55, 23},  {-54, 24},  {-50, 18},  {-46, 12},  {-41, 6},   {-36, 3},
     {-34, 8},   {-36, 12},  {-37, 13},  {-37, 14},  {-38, 14},  {-38, 15},  {-40, 18},  {-41, 23},  {-35, 20},
     {-28, 15},  {-21, 10},  {-20, 4},   {-24, 5},   {-30, 10},  {-31, 16},  {-28, 22},  {-20, 20},  {-10, 15},
     {4, 6},     {22, -4},   {40, -17},  {54, -27},  {61, -33},  {63, -36},  {62, -37},  {60, -37},  {58, -36},
     {57, -36},  {56, -36},  {56, -35},  {55, -35},  {55, -35},  {54, -35},  {54, -34},  {53, -34},  {52, -34},
     {51, -33},  {49, -32},  {48, -31},  {45, -30},  {42, -28},  {38, -25},  {33, -23},  {27, -20},  {20, -18},
     {16, -13},  {19, -7},   {24, -5},   {29, -5},   {33, -7},   {34, -8},   {35, -9},   {35, -10},  {34, -13},
     {29, -13},  {23, -10},  {19, -7},   {14, -3},   {10, 0},    {6, 5},     {3, 10},    {3, 17},    {7, 23},
     {15, 23},   {22, 19},   {28, 14},   {35, 7},    {38, 5},    {39, 4},    {40, 3},    {40, 3},    {40, 3},
     {41, 3},    {42, 5},    {39, 9},    {37, 13},   {34, 19},   {33, 21},   {36, 15},   {39, 10},   {43, 5},
     {46, 2},    {49, 3},    {49, 3},    {49, 3},    {51, 6},    {50, 11},   {47, 16},   {44, 23},   {50, 19},
     {55, 15},   {60, 10},   {65, 7},    {65, 7},    {65, 6},    {65, 3},    {60, 3},    {55, 8},    {53, 14},
     {54, 21},   {60, 24},   {66, 20},   {70, 14},   {73, 9},    {75, 3},    {76, -1},   {77, -6},   {77, -9},
     {78, -10},  {78, -10},  {78, -10},  {78, -10},  {78, -10},  {77, -12},  {76, -10},  {74, -5},   {72, 0},
     {69, 8},    {67, 16},   {69, 23},   {75, 17},   {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},
     {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},
     {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},
     {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},
     {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},
     {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},
     {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},   {81, 11},
     {81, 11},   {81, 11}},
    189860689};

#pragma thumb on

static inline BOOL IsStaffrollEndFileOpen(CompressibleFile *f) {
    return (f->mStat & 0x10) != 0 ? TRUE : FALSE;
}

void *InitStaffrollEnd(void *end) {
    CompressibleFile endTexFile;
    CompressibleFile endPlttFile;
    CompressibleFile komaTexFile;
    CompressibleFile komaPlttFile;
    u8 *pixels;
    u16 *palette;
    u32 i;
    u8 *pixel;
    u32 value;
    u32 count = 1;
    InitAndOpenFile(&endTexFile, "/staffroll/staffroll_end_t");
    pixels = (u8 *) AllocBlock(GetFileDataSize(&endTexFile) * count);
    ReadFileData(&endTexFile, pixels, 0);
    InitAndOpenFile(&endPlttFile, "/staffroll/staffroll_end_p");
    palette = (u16 *) AllocBlock(((GetFileDataSize(&endPlttFile) >> 1) + 1) << 1);
    ReadFileData(&endPlttFile, palette, 0);
    for (i = 0; i < GetFileDataSize(&endTexFile); i++) {
        pixel = pixels + i;
        value = pixels[i];
        if (value < GetFileDataSize(&endPlttFile)) {
            s32 v = palette[*pixel];
            *pixel = ((v & 0x3c0) >> 2) | ((v & 0x1e) >> 1);
        }
    }
    FreeBlock(palette);
    DC_FlushRange(pixels, GetFileDataSize(&endTexFile));
    GX_BeginLoadTex();
    GX_LoadTex(pixels, 0x10000, GetFileDataSize(&endTexFile));
    GX_EndLoadTex();
    FreeBlock(pixels);
    if (IsStaffrollEndFileOpen(&endPlttFile) != 0) {
        FS_CloseFile(&endPlttFile);
    }
    if (IsStaffrollEndFileOpen(&endTexFile) != 0) {
        FS_CloseFile(&endTexFile);
    }
    InitAndOpenFile(&komaTexFile, "/staffroll/staffroll_koma_t");
    pixels = (u8 *) AllocBlock(GetFileDataSize(&komaTexFile) * count);
    ReadFileData(&komaTexFile, pixels, 0);
    DC_FlushRange(pixels, GetFileDataSize(&komaTexFile));
    GX_BeginLoadTex();
    GX_LoadTex(pixels, 0x14000, GetFileDataSize(&komaTexFile));
    GX_EndLoadTex();
    FreeBlock(pixels);
    InitAndOpenFile(&komaPlttFile, "/staffroll/staffroll_koma_p");
    palette = (u16 *) AllocBlock(((GetFileDataSize(&komaPlttFile) >> 1) + 1) << 1);
    ReadFileData(&komaPlttFile, palette, 0);
    DC_FlushRange(palette, GetFileDataSize(&komaPlttFile));
    GX_BeginLoadTexPltt();
    LoadTexPltt(palette, 0x1200, ((GetFileDataSize(&komaPlttFile) >> 1) + 1) << 1);
    EndLoadTexPltt();
    FreeBlock(palette);
    if (IsStaffrollEndFileOpen(&komaPlttFile) != 0) {
        FS_CloseFile(&komaPlttFile);
    }
    if (IsStaffrollEndFileOpen(&komaTexFile) != 0) {
        FS_CloseFile(&komaTexFile);
    }
    return end;
}

#pragma thumb on

void DrawStaffrollQuad(s32 x, s32 y, s32 depth, s32 width, s32 height) {
    s32 halfHeight;
    s32 halfWidth;
    u32 left;
    u32 texCoord;
    u32 topOrTexT;
    u32 right;
    u32 bottom;
    reg_G3_BEGIN_VTXS = 1;
    reg_G3_TEXCOORD = 0;
    halfHeight = height / 2;
    topOrTexT = (u16) (s16) (((y + halfHeight) << 12) / 96) << 16;
    halfWidth = width / 2;
    left = (u16) (s16) (((x - halfWidth) << 12) / 128);
    reg_G3_VTX_16 = left | topOrTexT;
    reg_G3_VTX_16 = (u16) (s16) depth;
    texCoord = (u16) (s16) (width << 4);
    reg_G3_TEXCOORD = texCoord;
    right = (u16) (s16) (((x + halfWidth) << 12) / 128);
    reg_G3_VTX_XY = right | topOrTexT;
    topOrTexT = (u16) (s16) (height << 4) << 16;
    texCoord |= topOrTexT;
    reg_G3_TEXCOORD = texCoord;
    bottom = (u16) (s16) (((y - halfHeight) << 12) / 96) << 16;
    right |= bottom;
    reg_G3_VTX_XY = right;
    reg_G3_TEXCOORD = topOrTexT;
    left |= bottom;
    reg_G3_VTX_XY = left;
    reg_G3_END_VTXS = 0;
}

void DrawStaffrollEndPicture(u32 a) {
    G3X_InitMtxStack();
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
    reg_G3_COLOR = 0;
    reg_G3_POLYGON_ATTR = 0x001f00c0;
    reg_G3_TEXIMAGE_PARAM = 0x01d00000;
    DrawStaffrollQuad(0, 0, -1, 0x100, 0xc0);
    reg_G3_COLOR = 0x7fff;
    reg_G3_TEXIMAGE_PARAM = 0x51d02000;
    reg_G3_TEXPLTT_BASE = 0x100;
    reg_G3_POLYGON_ATTR = 0x001f00c0;
    DrawStaffrollQuad(0, 0, -1, 0xa0, 0x38);
}

void DrawStaffrollKoma(s32 x, s32 y, s32 alpha, u32 frame) {
    u32 texOffset;
    if (alpha != 0) {
        texOffset = (((frame >> 2) & 3) << 9) + 0x14000;
        reg_G3_TEXIMAGE_PARAM = (texOffset >> 3) | 0x6d200000;
        reg_G3_TEXPLTT_BASE = 0x120;
        reg_G3_POLYGON_ATTR = (alpha << 16) | 0x010000c0;
        reg_G3_COLOR = 0x7fff;
        DrawStaffrollQuad(x - 80, y + 20, -2, 32, 32);
    }
}

void DrawStaffrollEnd(void *end, u32 endFrames) {
    StaffrollKomaTable table = gStaffrollKomaTable;
    StaffrollKomaPos *positions = table.mPositions;
    if (endFrames >= 60 && endFrames < 254) {
        u32 komaFrame = endFrames - 60;
        DrawStaffrollEndPicture(komaFrame);
        DrawStaffrollKoma(positions[komaFrame].mX + 80, -8 - positions[komaFrame].mY, 31, komaFrame);
    } else if (endFrames < 60) {
        DrawStaffrollEndPicture(0);
        DrawStaffrollKoma(positions[0].mX + 80, -8 - positions[0].mY, (s32) (endFrames * 31) / 60, endFrames);
    } else {
        endFrames -= 254;
        if ((s32) endFrames > 60) {
            endFrames = 60;
        }
        DrawStaffrollEndPicture(194);
        DrawStaffrollKoma(positions[0xc3].mX + 80, -8 - positions[0xc3].mY, (s32) ((60 - endFrames) * 31) / 60,
                          endFrames);
    }
}

// Entry i of the palette turns white once the end part is i + 60 frames old
void UploadStaffrollEndPalette(void *end, s32 endFrames) {
    u16 *palette;
    u32 i;
    u16 color;
    palette = (u16 *) AllocBlock(0x200);
    vu32 zero = 0;
    MIi_CpuClearFast(zero, palette, 0x200);
    i = 1;
    s32 visibleCount = endFrames - 60;
    for (; i < 0x100; i++) {
        if (visibleCount < (s32) i) {
            color = 0;
        } else {
            color = 0x7fff;
        }
        palette[i] = color;
    }
    DC_FlushRange(palette, 0x200);
    GX_BeginLoadTexPltt();
    LoadTexPltt(palette, 0x1000, 0x200);
    EndLoadTexPltt();
    FreeBlock(palette);
}

void func_ov008_020fc83c(Unk020fc4f4A *a, u32 b, Unk020fc4f4G c) {
    u8 *d = (u8 *) ::operator new(b);
    if (d == 0) {
        func_020af4c8_inline("Memory allocation failure");
    }
    a->mUnk_00 = d;
    a->mUnk_08 = b;
}

Unk020fc4f4A *func_ov008_020fc814(Unk020fc4f4A *a) {
    u32 b;
    u8 e;
    b = a->mUnk_04;
    __clear(&e, 1);
    a->mUnk_04 = a->mUnk_04 - b;
    if (a->mUnk_00 != 0) {
        ::operator delete(a->mUnk_00);
    }
    return a;
}

Unk020fc4f4A *func_ov008_020fc804(Unk020fc4f4A *a) {
    a->mUnk_04 = 0;
    func_ov008_020fc814(a);
    return a;
}

u32 func_ov008_020fc790(Unk020fc4f4A *a, u32 b) {
    u32 c = a->mUnk_08;
    u32 d;
    u32 f;
    u32 *e;
    if (b > 0xffffffff - c) {
        Unk020af4c8<true>::func_t9();
    }
    if (c < 0x55555555) {
        d = (c + 1) * 3 / 5;
        e = d < b ? &b : &d;
        return c + *e;
    }
    if (c < 0xaaaaaaaa) {
        f = (c + 1) >> 1;
        e = f < b ? &b : &f;
        return c + *e;
    }
    return 0xffffffff;
}

void func_ov008_020fc6bc(Unk020fc4f4A *a, u32 b) {
    Unk020fc4f4G m[5];
    Unk020fc4f4E e;
    u32 h;
    u32 j;
    u8 *k;
    u8 *l;
    e.mUnk_00 = 0;
    e.mUnk_04 = 0;
    e.mUnk_08 = 0;
    e.mUnk_0c = &a->mUnk_08;
    e.mUnk_10 = 0;
    h = func_ov008_020fc790(a, a->mUnk_04 + b - a->mUnk_08);
    m[4] = *(Unk020fc4f4G *) __clear(&m[0], 1);
    func_ov008_020fc83c(&e, h, m[4]);
    e.mUnk_10 = a->mUnk_04;
    __clear(&m[1], 1);
    func_020d342c(e.mUnk_00 + e.mUnk_10 + e.mUnk_04, 0, b);
    e.mUnk_04 += b;
    k = a->mUnk_00;
    l = k + a->mUnk_04;
    __clear(&m[2], 1);
    j = l - k;
    e.mUnk_10 -= j;
    func_020d3440(e.mUnk_00 + e.mUnk_10, k, j);
    e.mUnk_04 += j;
    __clear(&m[3], 1);
    a->mUnk_04 = 0;
    {
        u32 *p = &e.mUnk_08;
        u32 n = a->mUnk_08;
        a->mUnk_08 = *p;
        *p = n;
    }
    {
        u8 *n = a->mUnk_00;
        a->mUnk_00 = e.mUnk_00;
        e.mUnk_00 = n;
    }
    {
        u32 n = a->mUnk_04;
        a->mUnk_04 = e.mUnk_04;
        e.mUnk_04 = n;
    }
    func_ov008_020fc804(&e);
}

void func_ov008_020fc5d8(PtrTable *a, u32 b) {
    Unk020af4e4<Com *> e(&a->mUnk_08);
    u32 h;
    u32 j;
    Com **k;
    Com **l;
    h = a->func_t4(a->mUnk_04 + b - a->mUnk_08);
    e.func_t7_inline(h, Unk020a9b4cG());
    e.mUnk_10 = a->mUnk_04;
    Unk020a9b4cG();
    func_020d342c(e.mUnk_00 + e.mUnk_10 + e.mUnk_04, 0, b * 4);
    e.mUnk_04 += b;
    k = a->mUnk_00;
    l = k + a->mUnk_04;
    Unk020a9b4cG();
    j = l - k;
    e.mUnk_10 -= j;
    func_020d3440(e.mUnk_00 + e.mUnk_10, k, j * 4);
    e.mUnk_04 += j;
    Unk020a9b4cG();
    a->mUnk_04 = 0;
    {
        u32 *p = &e.mUnk_08;
        u32 n = a->mUnk_08;
        a->mUnk_08 = *p;
        *p = n;
    }
    {
        Com **n = a->mUnk_00;
        a->mUnk_00 = e.mUnk_00;
        e.mUnk_00 = n;
    }
    {
        u32 n = a->mUnk_04;
        a->mUnk_04 = e.mUnk_04;
        e.mUnk_04 = n;
    }
}

void func_ov008_020fc588(Unk020fc4f4A *a, u32 b, Unk020fc4f4G c) {
    u8 e[4];
    u32 f;
    if (b > a->mUnk_08 || a->mUnk_04 > a->mUnk_08 - b) {
        f = a->mUnk_04 + b - a->mUnk_08;
        __clear(&e[0], 1);
        func_ov008_020fc790(a, f);
    } else {
        func_020d342c(a->mUnk_00 + a->mUnk_04, 0, b);
        a->mUnk_04 += b;
        return;
    }
    func_ov008_020fc6bc(a, b);
}

Unk020fc4f4A *func_ov008_020fc560(Unk020fc4f4A *a) {
    u32 b;
    u8 e;
    b = a->mUnk_04;
    __clear(&e, 1);
    a->mUnk_04 = a->mUnk_04 - b;
    if (a->mUnk_00 != 0) {
        ::operator delete(a->mUnk_00);
    }
    return a;
}

void func_ov008_020fc510(PtrTable *a, u32 b, Unk020fc4f4G c) {
    u8 e[4];
    u32 f;
    if (b > a->mUnk_08 || a->mUnk_04 > a->mUnk_08 - b) {
        f = a->mUnk_04 + b - a->mUnk_08;
        __clear(&e[0], 1);
        a->func_t4(f);
    } else {
        func_020d342c(a->mUnk_00 + a->mUnk_04, 0, b * 4);
        a->mUnk_04 += b;
        return;
    }
    func_ov008_020fc5d8(a, b);
}

u32 RoundDownToWord(u32 a) {
    return a & ~3;
}

u32 RoundUpToWord(u32 a) {
    return RoundDownToWord(a + 3);
}

s32 GetAbsoluteValue(s32 a) {
    if (a <= 0) {
        a = -a;
    }
    return a;
}

extern s16 gSinCosTable[];

static inline BOOL IsStaffrollBackFileOpen(CompressibleFile *f) {
    return (f->mStat & 0x10) != 0 ? TRUE : FALSE;
}

#pragma thumb off

// Springs a glyph back to its place; a touch nearby pushes it away and the microphone sets it turning
void UpdateStaffrollGlyph(StaffrollGlyph *glyph, s32 touchX, s32 touchY, u32 isPressed, bool isHeld, s32 centerX,
                          s32 centerY, s32 micStrength) {
    s32 r7;
    s32 r8;
    s32 r1;
    s32 r2;
    s32 r5;
    s32 i;
    s32 j;
    if (isHeld != 0) {
        r7 = 5;
        r7 += glyph->mX;
        r5 = glyph->mOffsetX + (r7 << 12) - (touchX << 12);
        i = (glyph->mY + 5 << 12) + glyph->mOffsetY - (touchY << 12);
        if (GetAbsoluteValue(r5) < 0x40000 && GetAbsoluteValue(i) < 0x40000) {
            r7 = FX_Sqrt(MUL_FIXED12_ROUNDED(r5, r5) + MUL_FIXED12_ROUNDED(i, i));
            if (r7 > 0) {
                i = FX_Atan2Idx(i, r5) >> 4 << 1;
                r1 = r7;
                j = gSinCosTable[i + 1];
                r7 = gSinCosTable[i];
                i = j;
                r1 >>= isPressed + 5;
                if (r1 < 0x1000) {
                    r2 = DivideFixed(0x1000 - r1, 0x1000 + r1) >> 2;
                    if (isPressed != 0) {
                        r2 <<= 1;
                    }
                    glyph->mVelocityX += MUL_FIXED12_ROUNDED(i, r2) << 8;
                    glyph->mVelocityY += MUL_FIXED12_ROUNDED(r7, r2) << 8;
                }
            }
        }
    }
    glyph->mVelocityX = glyph->mVelocityX - (glyph->mOffsetX >> 3);
    glyph->mVelocityY = glyph->mVelocityY - (glyph->mOffsetY >> 3);
    glyph->mVelocityX = glyph->mVelocityX >> 1;
    glyph->mVelocityY = glyph->mVelocityY >> 1;
    glyph->mOffsetX = glyph->mOffsetX + glyph->mVelocityX;
    glyph->mOffsetY = glyph->mOffsetY + glyph->mVelocityY;
    r5 = 0x1000;
    r8 = (glyph->mX + 5 << 12) + glyph->mOffsetX - (centerX << 12);
    r7 = (glyph->mY + 5 << 12) + glyph->mOffsetY - (centerY << 12);
    if (GetAbsoluteValue(r8) < 0x1000 && GetAbsoluteValue(r7) < 0x1000) {
        r5 = FX_Sqrt(MUL_FIXED12_ROUNDED(r8, r8) + MUL_FIXED12_ROUNDED(r7, r7));
    }
    r1 = r5;
    r1 >>= 7;
    if (r1 >= 0x1000) {
        micStrength = 0;
    } else {
        micStrength = MUL_FIXED12_ROUNDED(micStrength, DivideFixed(0x1000 - r1, 0x1000 + r1));
    }
    glyph->mAngleSpeed = glyph->mAngleSpeed + (micStrength >> 2);
    glyph->mAngleSpeed = glyph->mAngleSpeed - (gSinCosTable[((glyph->mAngle << 4 & 0xffff) >> 4) * 2] >> 4);
    glyph->mAngleSpeed = glyph->mAngleSpeed >> 2;
    if (glyph->mAngleSpeed > 512) {
        glyph->mAngleSpeed = 512;
    }
    if (glyph->mAngleSpeed < -512) {
        glyph->mAngleSpeed = -512;
    }
    glyph->mAngle = glyph->mAngle + glyph->mAngleSpeed;
    if (GetAbsoluteValue(glyph->mAngle << 20 >> 20) < 128 && GetAbsoluteValue(glyph->mAngleSpeed) < 128) {
        glyph->mAngleSpeed = 0;
        glyph->mAngle = glyph->mAngleSpeed;
    }
}

StaffrollBack *InitStaffrollBack(StaffrollBack *back, u32 numberOrSize) {
    Unk020fc4f4G m[9];
    char path[67];
    Unk020fc4f4A *p;
    Unk020fc4f4A *q;
    CompressibleFile f1;
    CompressibleFile f2;
    CompressibleFile f3;
    u32 size;
    u32 oldSize;
    back->mChars.mUnk_00 = 0;
    back->mChars.mUnk_04 = 0;
    back->mChars.mUnk_08 = 0;
    back->mScreenMap.mUnk_00 = 0;
    p = &back->mScreenMap;
    p->mUnk_04 = 0;
    p->mUnk_08 = 0;
    back->mPalette.mUnk_00 = 0;
    q = &back->mPalette;
    q->mUnk_04 = 0;
    q->mUnk_08 = 0;
    sprintf(path, "/staffroll/staffroll_back%02d_c", numberOrSize);
    InitAndOpenFile(&f1, path);
    size = RoundUpToWord(GetFileDataSize(&f1));
    m[3] = *(Unk020fc4f4G *) __clear(&m[0], 1);
    oldSize = back->mChars.mUnk_04;
    if (size > oldSize) {
        func_ov008_020fc588(&back->mChars, size - oldSize, m[3]);
    } else if (size < oldSize) {
        __clear(&m[6], 1);
        back->mChars.mUnk_04 = back->mChars.mUnk_04 - (oldSize - size);
    }
    ReadFileData(&f1, back->mChars.mUnk_00, 0);
    DC_FlushRange(back->mChars.mUnk_00, back->mChars.mUnk_04);
    sprintf(path, "/staffroll/staffroll_back%02d_p", numberOrSize);
    InitAndOpenFile(&f2, path);
    size = RoundUpToWord(GetFileDataSize(&f2));
    m[4] = *(Unk020fc4f4G *) __clear(&m[1], 1);
    oldSize = back->mPalette.mUnk_04;
    if (size > oldSize) {
        func_ov008_020fc588(&back->mPalette, size - oldSize, m[4]);
    } else if (size < oldSize) {
        __clear(&m[7], 1);
        back->mPalette.mUnk_04 = back->mPalette.mUnk_04 - (oldSize - size);
    }
    ReadFileData(&f2, back->mPalette.mUnk_00, 0);
    DC_FlushRange(back->mPalette.mUnk_00, back->mPalette.mUnk_04);
    sprintf(path, "/staffroll/staffroll_back%02d_s", numberOrSize);
    InitAndOpenFile(&f3, path);
    numberOrSize = RoundUpToWord(GetFileDataSize(&f3));
    m[5] = *(Unk020fc4f4G *) __clear(&m[2], 1);
    size = back->mScreenMap.mUnk_04;
    if (numberOrSize > size) {
        func_ov008_020fc588(&back->mScreenMap, numberOrSize - size, m[5]);
    } else if (numberOrSize < size) {
        __clear(&m[8], 1);
        back->mScreenMap.mUnk_04 = back->mScreenMap.mUnk_04 - (size - numberOrSize);
    }
    ReadFileData(&f3, back->mScreenMap.mUnk_00, 0);
    DC_FlushRange(back->mScreenMap.mUnk_00, back->mScreenMap.mUnk_04);
    if (IsStaffrollBackFileOpen(&f3) != 0) {
        FS_CloseFile(&f3);
    }
    if (IsStaffrollBackFileOpen(&f2) != 0) {
        FS_CloseFile(&f2);
    }
    if (IsStaffrollBackFileOpen(&f1) != 0) {
        FS_CloseFile(&f1);
    }
    return back;
}

void QueueStaffrollBack(StaffrollBack *back) {
    QueueCallThreeArgs(gCallQueue, 63, (s32) back->mChars.mUnk_00, 0, back->mChars.mUnk_04);
    QueueCallThreeArgs(gCallQueue, 54, (s32) back->mPalette.mUnk_00, 0, back->mPalette.mUnk_04);
    QueueCallThreeArgs(gCallQueue, 57, (s32) back->mScreenMap.mUnk_00, 0, back->mScreenMap.mUnk_04);
}

void ConstructStaffrollGlyph(StaffrollGlyph *glyph) {
    glyph->mX = 0;
    glyph->mY = 0;
    glyph->mOffsetX = 0;
    glyph->mOffsetY = 0;
    glyph->mVelocityX = 0;
    glyph->mVelocityY = 0;
    glyph->mAngle = 0;
    glyph->mAngleSpeed = 0;
    glyph->mCharCode = 0;
    glyph->mIsPinned = 0;
}
#pragma thumb on
