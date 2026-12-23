#include "ov008/code_020fa3a0_ov008.h"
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
#include "main/code_02096248.h"
#include "code_020d2b04.h"
#include "code_020d3544.h"
#include "code_020d3510.h"
#include "fixed_arctangent.h"
#include "code_020c1734.h"
#include "code_020c1504.h"
#include "main/code_02006e80.h"
#include "main/code_02001af4.h"
#include "main/code_02001184.h"
#include "main/code_02001650.h"
#include "main/code_0201f034.h"
#include "main/code_0201dba4.h"
#include "main/code_020e89dc.h"
#include "main/code_02096af4.h"
#include "main/code_0201f8d4.h"
#include "main/code_020b45b8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020dac8c.h"
#include "code_020c1f28.h"
#include "code_020c5034.h"
#include "code_020c4fd4.h"
#include "display_blend_affine_setup.h"
#include "code_020cbe2c.h"
#include "main/code_0209b0fc.h"
#include "main/code_020b7ce0.h"
#include "main/code_020a5584.h"
#include "code_020c5094.h"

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

// Loads the textures and palettes of the staff roll's end picture and small animated picture.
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
    // The palette colors are baked into the texels, four bits each of green and red.
    for (i = 0; i < GetFileDataSize(&endTexFile); i++) {
        pixel = pixels + i;
        value = pixels[i];
        if (value < GetFileDataSize(&endPlttFile)) {
            s32 color = palette[*pixel];
            *pixel = ((color & 0x3c0) >> 2) | ((color & 0x1e) >> 1);
        }
    }
    FreeBlock(palette);
    DC_FlushRange(pixels, GetFileDataSize(&endTexFile));
    GX_BeginLoadTex();
    GX_LoadTex(pixels, 0x10000, GetFileDataSize(&endTexFile));
    GX_EndLoadTex();
    FreeBlock(pixels);
    if (IsFileOpen(&endPlttFile) != FALSE) {
        FS_CloseFile(&endPlttFile);
    }
    if (IsFileOpen(&endTexFile) != FALSE) {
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
    if (IsFileOpen(&komaPlttFile) != FALSE) {
        FS_CloseFile(&komaPlttFile);
    }
    if (IsFileOpen(&komaTexFile) != FALSE) {
        FS_CloseFile(&komaTexFile);
    }
    return end;
}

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

void DrawStaffrollEndPicture(u32 entryIndex) {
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

void InitByteTableStorage(ByteTable *vector, u32 capacity, ByteTableTag tag) {
    u8 *memory = (u8 *) ::operator new(capacity);
    if (memory == NULL) {
        ReportFatalError("Memory allocation failure");
    }
    vector->mItems = memory;
    vector->mCapacity = capacity;
}

ByteTable *DestructByteTable(ByteTable *vector) {
    u32 size;
    u8 tag;
    size = vector->mCount;
    __clear(&tag, 1);
    vector->mCount = vector->mCount - size;
    if (vector->mItems != NULL) {
        ::operator delete(vector->mItems);
    }
    return vector;
}

ByteTable *ClearAndDestructByteTable(ByteTable *vector) {
    vector->mCount = 0;
    DestructByteTable(vector);
    return vector;
}

u32 ComputeByteTableCapacity(ByteTable *vector, u32 extraSize) {
    u32 capacity = vector->mCapacity;
    u32 growth;
    u32 halfGrowth;
    u32 *larger;
    if (extraSize > 0xffffffff - capacity) {
        ArrayLengthError<true>::Report();
    }
    if (capacity < 0x55555555) {
        growth = (capacity + 1) * 3 / 5;
        larger = growth < extraSize ? &extraSize : &growth;
        return capacity + *larger;
    }
    if (capacity < 0xaaaaaaaa) {
        halfGrowth = (capacity + 1) >> 1;
        larger = halfGrowth < extraSize ? &extraSize : &halfGrowth;
        return capacity + *larger;
    }
    return 0xffffffff;
}

// Appends zero bytes by building a larger buffer and swapping it with the vector's own.
void ReallocateAndAppendBytes(ByteTable *vector, u32 count) {
    ByteTableTag tags[5];
    ByteTableGrowBuffer buffer;
    u32 newCapacity;
    u32 j;
    u8 *k;
    u8 *end;
    buffer.mItems = NULL;
    buffer.mCount = 0;
    buffer.mCapacity = 0;
    buffer.mOwnerCapacity = &vector->mCapacity;
    buffer.mFrontOffset = 0;
    newCapacity = ComputeByteTableCapacity(vector, vector->mCount + count - vector->mCapacity);
    tags[4] = *(ByteTableTag *) __clear(&tags[0], 1);
    InitByteTableStorage(&buffer, newCapacity, tags[4]);
    buffer.mFrontOffset = vector->mCount;
    __clear(&tags[1], 1);
    memset(buffer.mItems + buffer.mFrontOffset + buffer.mCount, 0, count);
    buffer.mCount += count;
    k = vector->mItems;
    end = k + vector->mCount;
    __clear(&tags[2], 1);
    j = end - k;
    buffer.mFrontOffset -= j;
    memcpy(buffer.mItems + buffer.mFrontOffset, k, j);
    buffer.mCount += j;
    __clear(&tags[3], 1);
    vector->mCount = 0;
    {
        u32 *capacityPtr = &buffer.mCapacity;
        u32 savedCapacity = vector->mCapacity;
        vector->mCapacity = *capacityPtr;
        *capacityPtr = savedCapacity;
    }
    {
        u8 *savedData = vector->mItems;
        vector->mItems = buffer.mItems;
        buffer.mItems = savedData;
    }
    {
        u32 savedSize = vector->mCount;
        vector->mCount = buffer.mCount;
        buffer.mCount = savedSize;
    }
    ClearAndDestructByteTable(&buffer);
}

void ReallocateAndAppendPointers(PtrTable *list, u32 count) {
    GrowBuffer<Com *> buffer(&list->mCapacity);
    u32 newCapacity;
    u32 size;
    Com **data;
    Com **end;
    newCapacity = list->ComputeGrownCapacity(list->mCount + count - list->mCapacity);
    buffer.AllocateBuffer(newCapacity, ArrayTag());
    buffer.mFrontOffset = list->mCount;
    ArrayTag();
    memset(buffer.mItems + buffer.mFrontOffset + buffer.mCount, 0, count * 4);
    buffer.mCount += count;
    data = list->mItems;
    end = data + list->mCount;
    ArrayTag();
    size = end - data;
    buffer.mFrontOffset -= size;
    memcpy(buffer.mItems + buffer.mFrontOffset, data, size * 4);
    buffer.mCount += size;
    ArrayTag();
    list->mCount = 0;
    {
        u32 *capacityPtr = &buffer.mCapacity;
        u32 savedCapacity = list->mCapacity;
        list->mCapacity = *capacityPtr;
        *capacityPtr = savedCapacity;
    }
    {
        Com **savedData = list->mItems;
        list->mItems = buffer.mItems;
        buffer.mItems = savedData;
    }
    {
        u32 savedSize = list->mCount;
        list->mCount = buffer.mCount;
        buffer.mCount = savedSize;
    }
}

void AppendZeroBytes(ByteTable *vector, u32 count, ByteTableTag tag) {
    u8 tagStorage[4];
    u32 extraCount;
    if (count > vector->mCapacity || vector->mCount > vector->mCapacity - count) {
        extraCount = vector->mCount + count - vector->mCapacity;
        __clear(&tagStorage[0], 1);
        ComputeByteTableCapacity(vector, extraCount);
    } else {
        memset(vector->mItems + vector->mCount, 0, count);
        vector->mCount += count;
        return;
    }
    ReallocateAndAppendBytes(vector, count);
}

ByteTable *DestructStaffrollByteTable(ByteTable *vector) {
    u32 size;
    u8 tag;
    size = vector->mCount;
    __clear(&tag, 1);
    vector->mCount = vector->mCount - size;
    if (vector->mItems != NULL) {
        ::operator delete(vector->mItems);
    }
    return vector;
}

void AppendNullPointers(PtrTable *list, u32 count, ByteTableTag tag) {
    u8 tagStorage[4];
    u32 extraCount;
    if (count > list->mCapacity || list->mCount > list->mCapacity - count) {
        extraCount = list->mCount + count - list->mCapacity;
        __clear(&tagStorage[0], 1);
        list->ComputeGrownCapacity(extraCount);
    } else {
        memset(list->mItems + list->mCount, 0, count * 4);
        list->mCount += count;
        return;
    }
    ReallocateAndAppendPointers(list, count);
}

u32 RoundDownToWord(u32 value) {
    return value & ~3;
}

u32 RoundUpToWord(u32 size) {
    return RoundDownToWord(size + 3);
}

s32 GetAbsoluteValue(s32 value) {
    if (value <= 0) {
        value = -value;
    }
    return value;
}

extern s16 gSinCosTable[];

#pragma thumb off

// Springs a glyph back to its place; a touch nearby pushes it away and the microphone sets it turning
void StaffrollGlyph::UpdateStaffrollGlyph(s32 touchX, s32 touchY, u32 isPressed, bool isHeld, s32 centerX, s32 centerY,
                                          s32 micStrength) {
    s32 work;
    s32 centerDeltaX;
    s32 scaledDistance;
    s32 pushStrength;
    s32 workDistance;
    s32 deltaYAngleOrCos;
    s32 cosine;
    if (isHeld != 0) {
        work = 5;
        work += mX;
        workDistance = mOffsetX + (work << 12) - (touchX << 12);
        deltaYAngleOrCos = (mY + 5 << 12) + mOffsetY - (touchY << 12);
        if (GetAbsoluteValue(workDistance) < 0x40000 && GetAbsoluteValue(deltaYAngleOrCos) < 0x40000) {
            work = FX_Sqrt(MUL_FIXED12_ROUNDED(workDistance, workDistance) +
                           MUL_FIXED12_ROUNDED(deltaYAngleOrCos, deltaYAngleOrCos));
            if (work > 0) {
                deltaYAngleOrCos = FX_Atan2Idx(deltaYAngleOrCos, workDistance) >> 4 << 1;
                scaledDistance = work;
                cosine = gSinCosTable[deltaYAngleOrCos + 1];
                work = gSinCosTable[deltaYAngleOrCos];
                deltaYAngleOrCos = cosine;
                scaledDistance >>= isPressed + 5;
                if (scaledDistance < 0x1000) {
                    pushStrength = DivideFixed(0x1000 - scaledDistance, 0x1000 + scaledDistance) >> 2;
                    if (isPressed != 0) {
                        pushStrength <<= 1;
                    }
                    mVelocityX += MUL_FIXED12_ROUNDED(deltaYAngleOrCos, pushStrength) << 8;
                    mVelocityY += MUL_FIXED12_ROUNDED(work, pushStrength) << 8;
                }
            }
        }
    }
    mVelocityX = mVelocityX - (mOffsetX >> 3);
    mVelocityY = mVelocityY - (mOffsetY >> 3);
    mVelocityX = mVelocityX >> 1;
    mVelocityY = mVelocityY >> 1;
    mOffsetX = mOffsetX + mVelocityX;
    mOffsetY = mOffsetY + mVelocityY;
    workDistance = 0x1000;
    centerDeltaX = (mX + 5 << 12) + mOffsetX - (centerX << 12);
    work = (mY + 5 << 12) + mOffsetY - (centerY << 12);
    if (GetAbsoluteValue(centerDeltaX) < 0x1000 && GetAbsoluteValue(work) < 0x1000) {
        workDistance = FX_Sqrt(MUL_FIXED12_ROUNDED(centerDeltaX, centerDeltaX) + MUL_FIXED12_ROUNDED(work, work));
    }
    scaledDistance = workDistance;
    scaledDistance >>= 7;
    if (scaledDistance >= 0x1000) {
        micStrength = 0;
    } else {
        micStrength = MUL_FIXED12_ROUNDED(micStrength, DivideFixed(0x1000 - scaledDistance, 0x1000 + scaledDistance));
    }
    mAngleSpeed = mAngleSpeed + (micStrength >> 2);
    mAngleSpeed = mAngleSpeed - (gSinCosTable[((mAngle << 4 & 0xffff) >> 4) * 2] >> 4);
    mAngleSpeed = mAngleSpeed >> 2;
    if (mAngleSpeed > 512) {
        mAngleSpeed = 512;
    }
    if (mAngleSpeed < -512) {
        mAngleSpeed = -512;
    }
    mAngle = mAngle + mAngleSpeed;
    if (GetAbsoluteValue(mAngle << 20 >> 20) < 128 && GetAbsoluteValue(mAngleSpeed) < 128) {
        mAngleSpeed = 0;
        mAngle = mAngleSpeed;
    }
}

// Loads the tiles, palette and screen map of one staff roll background.
StaffrollBack *InitStaffrollBack(StaffrollBack *back, u32 numberOrSize) {
    ByteTableTag tags[9];
    char path[67];
    ByteTable *screenBuffer;
    ByteTable *paletteBuffer;
    CompressibleFile charFile;
    CompressibleFile paletteFile;
    CompressibleFile screenFile;
    u32 size;
    u32 oldSize;
    back->mChars.mItems = NULL;
    back->mChars.mCount = 0;
    back->mChars.mCapacity = 0;
    back->mScreenMap.mItems = NULL;
    screenBuffer = &back->mScreenMap;
    screenBuffer->mCount = 0;
    screenBuffer->mCapacity = 0;
    back->mPalette.mItems = NULL;
    paletteBuffer = &back->mPalette;
    paletteBuffer->mCount = 0;
    paletteBuffer->mCapacity = 0;
    sprintf(path, "/staffroll/staffroll_back%02d_c", numberOrSize);
    InitAndOpenFile(&charFile, path);
    size = RoundUpToWord(GetFileDataSize(&charFile));
    tags[3] = *(ByteTableTag *) __clear(&tags[0], 1);
    oldSize = back->mChars.mCount;
    if (size > oldSize) {
        AppendZeroBytes(&back->mChars, size - oldSize, tags[3]);
    } else if (size < oldSize) {
        __clear(&tags[6], 1);
        back->mChars.mCount = back->mChars.mCount - (oldSize - size);
    }
    ReadFileData(&charFile, back->mChars.mItems, 0);
    DC_FlushRange(back->mChars.mItems, back->mChars.mCount);
    sprintf(path, "/staffroll/staffroll_back%02d_p", numberOrSize);
    InitAndOpenFile(&paletteFile, path);
    size = RoundUpToWord(GetFileDataSize(&paletteFile));
    tags[4] = *(ByteTableTag *) __clear(&tags[1], 1);
    oldSize = back->mPalette.mCount;
    if (size > oldSize) {
        AppendZeroBytes(&back->mPalette, size - oldSize, tags[4]);
    } else if (size < oldSize) {
        __clear(&tags[7], 1);
        back->mPalette.mCount = back->mPalette.mCount - (oldSize - size);
    }
    ReadFileData(&paletteFile, back->mPalette.mItems, 0);
    DC_FlushRange(back->mPalette.mItems, back->mPalette.mCount);
    sprintf(path, "/staffroll/staffroll_back%02d_s", numberOrSize);
    InitAndOpenFile(&screenFile, path);
    numberOrSize = RoundUpToWord(GetFileDataSize(&screenFile));
    tags[5] = *(ByteTableTag *) __clear(&tags[2], 1);
    size = back->mScreenMap.mCount;
    if (numberOrSize > size) {
        AppendZeroBytes(&back->mScreenMap, numberOrSize - size, tags[5]);
    } else if (numberOrSize < size) {
        __clear(&tags[8], 1);
        back->mScreenMap.mCount = back->mScreenMap.mCount - (size - numberOrSize);
    }
    ReadFileData(&screenFile, back->mScreenMap.mItems, 0);
    DC_FlushRange(back->mScreenMap.mItems, back->mScreenMap.mCount);
    if (IsFileOpen(&screenFile) != FALSE) {
        FS_CloseFile(&screenFile);
    }
    if (IsFileOpen(&paletteFile) != FALSE) {
        FS_CloseFile(&paletteFile);
    }
    if (IsFileOpen(&charFile) != FALSE) {
        FS_CloseFile(&charFile);
    }
    return back;
}

void StaffrollBack::QueueStaffrollBack() {
    QueueCallThreeArgs(gCallQueue, QUEUED_CALL_UPLOAD_MAIN_BG1_CHARS, (s32) mChars.mItems, 0, mChars.mCount);
    QueueCallThreeArgs(gCallQueue, QUEUED_CALL_UPLOAD_MAIN_BG_PALETTE, (s32) mPalette.mItems, 0, mPalette.mCount);
    QueueCallThreeArgs(gCallQueue, QUEUED_CALL_UPLOAD_MAIN_BG1_SCREEN_MAP, (s32) mScreenMap.mItems, 0,
                       mScreenMap.mCount);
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

extern s16 gSinCosTable[];

static ModeStaffroll *gModeStaffroll;

// Frames of the staff roll at which each part begins
#define STAFFROLL_SCROLL_FRAME 240
#define STAFFROLL_BACK_FRAME 540
#define STAFFROLL_END_FRAME 0x1860
#define STAFFROLL_FADE_OUT_FRAME 0x1a4e
#define STAFFROLL_EXIT_FRAME 0x1a8a
// Frames each back picture is shown for, and how many there are
#define STAFFROLL_BACK_FRAME_COUNT 475
#define STAFFROLL_BACK_COUNT 12

#pragma thumb off

static inline FontHolder *LoadStaffrollFont() {
    FontHolder *holder;
    holder = LoadFont(0);
    return holder;
}

static inline u32 GetStaffrollPaddedSize(CompressibleFile *file, s32 count) {
    return RoundUpToWord(GetFileDataSize(file)) * count;
}

static inline void SetStaffrollEndPointer(void **slot, StaffrollEndRef ref) {
    void *end = ref.mStaffrollEnd;
    void *oldEnd = *slot;
    if (oldEnd != ref.mStaffrollEnd) {
        if (oldEnd != NULL) {
            ::operator delete(oldEnd);
        }
        *slot = end;
    }
}

static inline void EnableStaffrollInput(InputState *input) {
    input->mDisabled = 0;
    input->mKeysDisabled = input->mDisabled;
}

static inline void PrintStaffrollChar(TextPrinter *printer, u32 character) {
    if (character == 94) {
        character = 0x1a9;
    }
    PrintChar(printer, (u16) character);
}

// Builds the staff roll screen: character sprites, frame picture, names and their layout.
ModeStaffroll::ModeStaffroll() : mStaffrollFrames(0), mStaffrollEnd(0) {
    ByteTableTag fillValues[3];
    u32 *data;
    void *nameData;
    u16 **postTable;
    u16 **nameTable;
    u32 length;
    u32 i;
    u32 j;
    u32 k;
    s32 outlineX;
    s32 outlineY;
    s32 sine;
    s32 cosine;
    s32 lineWidth;
    s32 partWidth;
    s32 glyphCount;
    s16 x;
    s16 y;
    s16 partX;
    u16 charCode;
    mBottomOam = (OamEntry *) AllocBlock(0x400);
    mTopOam = (OamEntry *) AllocBlock(0x400);
    gModeStaffroll = this;
    reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
    QueueClearVideoMemory(*this);
    SetBgBank(*this, 4);
    SetObjBank(*this, 2);
    SetSubObjBank(*this, 8);
    SetTexBank(*this, 1);
    SetTexPlttBank(*this, 16);
    GX_SetGraphicsMode(1, 0, 1);
    QueueCallOneArg(gCallQueue, 50, 0x00200010);
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffcfffef) | 0x00200010;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 0x84;
    reg_G2_BG0CNT = reg_G2_BG0CNT & ~3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
    reg_GX_DISPCNT = reg_GX_DISPCNT & ~0xe000;
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & ~0xe000;
    data = (u32 *) AllocBlock(0x9880);
    FontHolder fontHolder;
    TextPrinter printer;
    DataFile dataFile;
    u32 glyphPixels[32];
    CompressibleFile frameFile;
    CompressibleFile framePlttFile;
    CompressibleFile nameFile;
    FontHolder *defaultFont = LoadStaffrollFont();
    SetTextFont(&printer, defaultFont->mFont);
    // Each character is drawn once, then copies shifted to its neighbours are added as an outline.
    for (i = 0; i < 0x131; i++) {
        SetTextBuffer(&printer, 1, 2, data + i * 32);
        ClearTextBuffer(&printer);
        SetTextPos(&printer, 1, 1);
        PrintStaffrollChar(&printer, i + 32);
        SetTextBuffer(&printer, 1, 2, glyphPixels);
        ClearTextBuffer(&printer);
        for (j = 0; j < 32; j++) {
            s32 angleIndex = (s32) ((j << 12) & 0xffff) >> 4;
            outlineX = gSinCosTable[angleIndex * 2 + 1];
            outlineY = gSinCosTable[angleIndex * 2];
            if (outlineX > 0x800) {
                outlineX = 1;
            } else if (outlineX < -0x800) {
                outlineX = -1;
            } else {
                outlineX = 0;
            }
            if (outlineY > 0x800) {
                outlineY = 1;
            } else if (outlineY < -0x800) {
                outlineY = -1;
            } else {
                outlineY = 0;
            }
            SetTextPos(&printer, outlineX + 1, outlineY + 1);
            PrintStaffrollChar(&printer, i + 32);
            for (k = 0; k < 128; k++) {
                ((u8(*)[128]) data)[i][k] |= (((u8 *) glyphPixels)[k] << 1) & 0xff;
            }
        }
    }
    DC_FlushRange(data, 0x9880);
    GX_LoadOBJ(data, 0, 0x9880);
    GXS_LoadOBJ(data, 0, 0x9880);
    FreeBlock(data);
    u16 palette[4] = {0, 0x7fff, 0x318c, 0x7fff};
    QueueCallThreeArgs(gCallQueue, QUEUED_CALL_UPLOAD_MAIN_OBJ_PALETTE, (s32) palette, 0, 8);
    QueueCallThreeArgs(gCallQueue, QUEUED_CALL_UPLOAD_SUB_OBJ_PALETTE, (s32) palette, 0, 8);
    // Fill the sprite rotation matrices for both screens, each one a step further round.
    for (i = 0; i < 128; i += 4) {
        s32 angleIndex = (s32) (i << 9) >> 4;
        sine = gSinCosTable[angleIndex * 2];
        cosine = gSinCosTable[angleIndex * 2 + 1];
        s32 scaledCos = cosine >> 4;
        s32 negatedSin = -sine >> 4;
        s32 scaledSin = sine >> 4;
        OamEntry *oam = mBottomOam + i;
        oam[0].mAffineParam = scaledCos;
        oam[1].mAffineParam = negatedSin;
        oam[2].mAffineParam = scaledSin;
        oam[3].mAffineParam = scaledCos;
        oam = mTopOam + i;
        oam[0].mAffineParam = scaledCos;
        oam[1].mAffineParam = negatedSin;
        oam[2].mAffineParam = scaledSin;
        oam[3].mAffineParam = scaledCos;
    }
    VBlankIntrWait();
    InitAndOpenFile(&frameFile, "/staffroll/staffroll_frame_t");
    data = (u32 *) AllocBlock(GetFileTotalSize(&frameFile, 1));
    ReadFileData(&frameFile, data, 0);
    DC_FlushRange(data, GetFileDataSize(&frameFile));
    GX_BeginLoadTex();
    GX_LoadTex(data, 0, GetFileDataSize(&frameFile));
    GX_EndLoadTex();
    FreeBlock(data);
    InitAndOpenFile(&framePlttFile, "/staffroll/staffroll_frame_p");
    data = (u32 *) AllocBlock(GetStaffrollPaddedSize(&framePlttFile, 1));
    ReadFileData(&framePlttFile, data, 0);
    DC_FlushRange(data, GetFileDataSize(&framePlttFile));
    GX_BeginLoadTexPltt();
    LoadTexPltt(data, 0, RoundUpToWord(GetFileDataSize(&framePlttFile)));
    EndLoadTexPltt();
    FreeBlock(data);
    if (IsFileOpen(&framePlttFile) != FALSE) {
        FS_CloseFile(&framePlttFile);
    }
    if (IsFileOpen(&frameFile) != FALSE) {
        FS_CloseFile(&frameFile);
    }
    InitAndOpenFile(&nameFile, "/staffroll/staffroll_name");
    nameData = AllocBlock(GetFileTotalSize(&nameFile, 1));
    ReadFileData(&nameFile, nameData, 0);
    length = GetFileDataSize(&nameFile);
    ClearDataFile(&dataFile);
    LoadDataFileData(&dataFile, nameData, length);
    // Two tables: the job titles and the names under each.
    postTable = (u16 **) FindDataFileEntry(&dataFile, "table_post");
    nameTable = (u16 **) FindDataFileEntry(&dataFile, "table_name");
    // Count the visible characters first, so their objects can be made in one go.
    glyphCount = 0;
    i = 0;
    while (postTable[i] != 0 && *postTable[i] != 0) {
        u16 *text = postTable[i];
        for (j = 0; text[j] != 0; j++) {
            if (text[j] != 32) {
                glyphCount++;
            }
        }
        text = nameTable[i];
        for (j = 0; text[j] != 0; j++) {
            if (text[j] != 32 && text[j] != 10) {
                glyphCount++;
            }
        }
        i++;
    }
    mGlyphCount = glyphCount;
    mGlyphs = (StaffrollGlyph *) __cxa_vec_new(glyphCount, 0x24, 0, (void (*)(void *)) ConstructStaffrollGlyph, 0);
    k = 0;
    y = 0;
    i = 0;
    while (postTable[i] != 0 && *postTable[i] != 0) {
        lineWidth = 0;
        for (j = 0; postTable[i][j] != 0; j++) {
            lineWidth += GetGlyphWidth(&printer, postTable[i][j]) + 1;
        }
        x = (256 - lineWidth) / 2;
        for (j = 0; postTable[i][j] != 0; j++) {
            charCode = postTable[i][j];
            // An underscore is a space that does not split text; the last title's letters are flagged.
            if (charCode != 32 && charCode != 95) {
                u8 isPinned = 1;
                if ((postTable + i)[1] != 0 && *(postTable + i)[1] != 0) {
                    isPinned = 0;
                }
                StaffrollGlyph *glyph = &mGlyphs[k++];
                if (charCode == 95) {
                    charCode = 32;
                }
                new (glyph) StaffrollGlyph(x, y, charCode, isPinned);
                x += GetGlyphWidth(&printer, charCode) + 1;
            } else {
                x += 10;
            }
        }
        u16 *text = nameTable[i];
        y += 30;
        while (*text != 0) {
            partWidth = 0;
            for (j = 0; text[j] != 10 && text[j] != 32 && text[j] != 0; j++) {
                partWidth += GetGlyphWidth(&printer, text[j]) + 1;
            }
            // A space in a name splits it into two columns meeting at the middle.
            if (text[j] == 32) {
                partX = 123 - partWidth;
                for (j = 0; text[j] != 32; j++) {
                    charCode = text[j];
                    StaffrollGlyph *glyph = &mGlyphs[k++];
                    if (charCode == 95) {
                        charCode = 32;
                    }
                    new (glyph) StaffrollGlyph(partX, y, charCode, 0);
                    partX += GetGlyphWidth(&printer, charCode) + 1;
                }
                text = text + (j + 1);
                x = 133;
            } else {
                x = (256 - partWidth) / 2;
            }
            for (j = 0; text[j] != 10 && text[j] != 0; j++) {
                charCode = text[j];
                StaffrollGlyph *glyph = &mGlyphs[k++];
                if (charCode == 95) {
                    charCode = 32;
                }
                new (glyph) StaffrollGlyph(x, y, charCode, 0);
                x += GetGlyphWidth(&printer, charCode) + 1;
            }
            while (*text != 10 && *text != 0) {
                text++;
            }
            while (*text == 10) {
                y += 24;
                text++;
            }
        }
        y += 88;
        i++;
    }
    mTextHeight = y;
    FreeBlock(nameData);
    if (IsFileOpen(&nameFile) != FALSE) {
        FS_CloseFile(&nameFile);
    }
    // Set the list of backgrounds to its fixed size and fill it.
    fillValues[1] = *(ByteTableTag *) __clear(&fillValues[0], 1);
    length = mBacks.mCount;
    if (length < STAFFROLL_BACK_COUNT) {
        AppendNullPointers(&mBacks, STAFFROLL_BACK_COUNT - length, fillValues[1]);
    } else if (length > STAFFROLL_BACK_COUNT) {
        __clear(&fillValues[2], 1);
        mBacks.mCount = mBacks.mCount - (length - STAFFROLL_BACK_COUNT);
    }
    for (i = 0; i < STAFFROLL_BACK_COUNT; i++) {
        StaffrollBack *back = new StaffrollBack;
        if (back != NULL) {
            back = InitStaffrollBack(back, i);
        }
        mBacks.mItems[i] = (Com *) back;
    }
    VBlankIntrWait();
    GX_DispOn();
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT | 0x10000;
    G3X_InitMtxStack();
    G2x_SetBlendBrightnessExt_(&reg_G2_BLDCNT, 1, 2, 25, 10, 0);
    reg_G3_SWAP_BUFFERS = 2;
    G3X_SetClearColor(0, 0, 0x7fff, 0, 0);
    reg_G3_VIEWPORT = 0xbfff0000;
    {
        void *end = ::operator new(1);
        if (end != NULL) {
            end = InitStaffrollEnd(end);
        }
        StaffrollEndPointer endPointer(end);
        SetStaffrollEndPointer(&mStaffrollEnd.mStaffrollEnd, endPointer.Detach());
    }
    FadeInMainScreen(this, 60);
    FadeInSubScreen(this, 60);
    SetIntrHandler(1, ModeStaffrollVBlank);
    UpdateInputStateEmpty(&gInputMgr->mInput);
    EnableStaffrollInput(&gInputMgr->mInput);
}

ModeStaffroll::~ModeStaffroll() {
    u32 i;
    StaffrollBack *back;
    for (i = 0; i < STAFFROLL_BACK_COUNT; i++) {
        back = (StaffrollBack *) mBacks.mItems[i];
        if (back != 0) {
            DestructStaffrollByteTable(&back->mPalette);
            DestructStaffrollByteTable(&back->mScreenMap);
            DestructStaffrollByteTable(&back->mChars);
            ::operator delete(back);
        }
    }
    FreeBlock(mBottomOam);
    FreeBlock(mTopOam);
    FreeBlock(mGlyphs);
    QueueCall(gCallQueue, QUEUED_CALL_DISABLE_MAIN_OBJ_BANKS);
    QueueCall(gCallQueue, QUEUED_CALL_DISABLE_MAIN_BG_BANKS);
    QueueCall(gCallQueue, QUEUED_CALL_DISABLE_SUB_OBJ_BANKS);
    QueueCall(gCallQueue, QUEUED_CALL_DISABLE_TEXTURE_BANKS);
    QueueCall(gCallQueue, QUEUED_CALL_DISABLE_TEXTURE_PALETTE_BANKS);
    StopSoundSeq(gSound, 0);
    SetIntrHandler(1, 0);
    gModeStaffroll = 0;
}

// Runs the staff roll: music, scroll, the letters' answer to input, then the fade out.
FactoryBase *ModeStaffroll::UpdateMode() {
    InputState *input;
    s32 scrollY;
    s32 loudness;
    s32 touchX;
    u32 i;
    s32 touchY;
    s32 micStrength;
    u32 isPressed;
    bool isHeld;
    u32 prevFrames = mStaffrollFrames;
    u32 frames;
    mStaffrollFrames = prevFrames + 1;
    frames = mStaffrollFrames;
    if (prevFrames < 120 && frames >= 120) {
        StartSoundSeqById(SOUND_SEQ_ID(GROUP_STAFFROLL, SEQ_STAFFROLL), 0);
    }
    if (mStaffrollFrames >= STAFFROLL_SCROLL_FRAME && mStaffrollFrames < STAFFROLL_END_FRAME) {
        input = &gInputMgr->mInput;
        scrollY = MUL_FIXED12_ROUNDED(mTextHeight + 0x180,
                                      DivideFixed((mStaffrollFrames - STAFFROLL_SCROLL_FRAME) << 12, 0x01770000));
        // Finds the highest level that the recent microphone input reaches.
        for (loudness = 100; loudness > 0; loudness--) {
            if (IsMicrophoneLoud(gMicrophoneHistory, loudness) != FALSE) {
                break;
            }
        }
        micStrength = (loudness << 12) / 100;
        isPressed = GetPressedKeys(input) != 0;
        isHeld = GetHeldKeys(input) != 0;
        // Near the end, a new press no longer pushes harder and the microphone is ignored.
        if (mStaffrollFrames > 0x17e8) {
            isPressed = 0;
            micStrength = 0;
        }
        touchY = input->mTouchY + (scrollY - 192);
        touchX = input->mTouchX;
        for (i = 0; i < mGlyphCount; i++) {
            mGlyphs[i].UpdateStaffrollGlyph(touchX, touchY, isPressed, isHeld, 128, scrollY - 96, micStrength);
        }
    }
    if (mStaffrollFrames == STAFFROLL_FADE_OUT_FRAME) {
        StartMainFadeToBlack(this, 60);
        StartSubFadeToBlack(this, 60);
    }
    return mStaffrollFrames >= STAFFROLL_EXIT_FRAME ? gFactoryModeSaveComplete : 0;
}

// Draws the background pictures behind the scrolling staff roll, then the end picture.
void ModeStaffroll::DrawMode() {
    u32 backFrames;
    u32 alpha;
    u32 frames = mStaffrollFrames;
    if (frames < STAFFROLL_END_FRAME) {
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
        QueueCallOneArg(gCallQueue, QUEUED_CALL_SET_MAIN_VISIBLE_PLANES, 19);
        QueueCallOneArg(gCallQueue, QUEUED_CALL_SET_SUB_VISIBLE_PLANES, 16);
        frames = mStaffrollFrames;
    }
    if (frames >= STAFFROLL_BACK_FRAME && frames < STAFFROLL_END_FRAME) {
        G3X_InitMtxStack();
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
        reg_G3_COLOR = 0;
        reg_G3_TEXIMAGE_PARAM = 0x7ad00000;
        reg_G3_TEXPLTT_BASE = 0;
        reg_G3_POLYGON_ATTR = 0x001f00c0;
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_TEXCOORD = 0;
        reg_G3_VTX_16 = 0x1000f000;
        reg_G3_VTX_16 = 0;
        reg_G3_TEXCOORD = 0x1000;
        reg_G3_VTX_XY = 0x10001000;
        reg_G3_TEXCOORD = 0x0c001000;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_TEXCOORD = 0x0c000000;
        reg_G3_VTX_XY = 0xf000f000;
        reg_G3_END_VTXS = 0;
        // A black quad over the picture fades it in and out at the ends of its turn.
        alpha = (mStaffrollFrames - STAFFROLL_BACK_FRAME) % STAFFROLL_BACK_FRAME_COUNT;
        alpha = alpha > 0x1bd ? ((alpha - 0x1bd) * 31) / 30 : (alpha >= 30 ? 0 : 31 - (alpha * 31) / 30);
        reg_G3_TEXIMAGE_PARAM = 0x20000000;
        reg_G3_POLYGON_ATTR = 0x010000c0 | (alpha << 16);
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_VTX_16 = 0x1000f000;
        reg_G3_VTX_16 = 0;
        reg_G3_VTX_XY = 0x10001000;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_VTX_XY = 0xf000f000;
        reg_G3_END_VTXS = 0;
    }
    if (mStaffrollFrames >= STAFFROLL_BACK_FRAME && mStaffrollFrames < STAFFROLL_END_FRAME) {
        backFrames = mStaffrollFrames - STAFFROLL_BACK_FRAME;
        if (backFrames % STAFFROLL_BACK_FRAME_COUNT == 0) {
            ((StaffrollBack *) mBacks.mItems[backFrames / STAFFROLL_BACK_FRAME_COUNT])->QueueStaffrollBack();
        }
    }
    if (mStaffrollFrames >= STAFFROLL_END_FRAME && mStaffrollFrames < STAFFROLL_EXIT_FRAME) {
        reg_G2_BLDCNT = 0;
        QueueCallOneArg(gCallQueue, QUEUED_CALL_SET_MAIN_VISIBLE_PLANES, 1);
        DrawStaffrollEnd(mStaffrollEnd.mStaffrollEnd, mStaffrollFrames - STAFFROLL_END_FRAME);
    }
}

s32 StaffrollGlyph::GetDrawX() {
    return mX + (mOffsetX >> 12);
}

s32 StaffrollGlyph::GetDrawY() {
    return mY + (mOffsetY >> 12);
}

void OamEntry::SetOamEntry(s16 x, s16 y, u32 attr2Bits, u32 attr0Bits, u32 flag2Set, u32 attrBits, u32 sizeBits,
                           u32 flag13Set, u32 tile, u32 palette, u32 matrixIndex) {
    if (attrBits == 0x100 || attrBits == 0x300) {
        if (attr0Bits == 3) {
            mAttrs =
                attrBits | ((sizeBits | ((((y & 0xff) | (matrixIndex << 25)) | (attr0Bits << 10)) | (flag2Set << 12))) |
                            ((x & 0x1ff) << 16));
        } else {
            mAttrs = attrBits |
                     ((sizeBits | ((((y & 0xff) | ((matrixIndex << 25) | (flag13Set << 13))) | (attr0Bits << 10)) |
                                   (flag2Set << 12))) |
                      ((x & 0x1ff) << 16));
        }
    } else {
        if (attr0Bits == 3) {
            mAttrs =
                attrBits | ((sizeBits | ((((y & 0xff) | (attr0Bits << 10))) | (flag2Set << 12))) | ((x & 0x1ff) << 16));
        } else {
            mAttrs =
                attrBits | ((sizeBits | ((((y & 0xff) | (flag13Set << 13)) | (attr0Bits << 10)) | (flag2Set << 12))) |
                            ((x & 0x1ff) << 16));
        }
    }
    mTileAndPalette = tile | (attr2Bits << 10) | (palette << 12);
}

// Builds the sprites of the visible letters for both screens and loads them.
void ModeStaffrollVBlank() {
    u32 frames;
    u32 i;
    StaffrollGlyph *glyph;
    u32 topCount;
    u32 bottomCount;
    s32 scrollY;
    s32 y;
    topCount = 0;
    frames = gModeStaffroll->mStaffrollFrames;
    bottomCount = 0;
    scrollY = MUL_FIXED12_ROUNDED(gModeStaffroll->mTextHeight + 0x180,
                                  DivideFixed((frames - STAFFROLL_SCROLL_FRAME) << 12, 0x01770000));
    for (i = 0; i < gModeStaffroll->mGlyphCount; i++) {
        glyph = &gModeStaffroll->mGlyphs[i];
        if (glyph->mIsPinned == 0) {
            y = glyph->mY + (glyph->mOffsetY >> 12);
            if (416 - scrollY + y >= 0 && 384 - scrollY + y <= 192 && topCount < 128) {
                OamEntry *oamEntry = &gModeStaffroll->mTopOam[topCount++];
                s32 glyphX = glyph->GetDrawX();
                s32 glyphY = glyph->GetDrawY();
                oamEntry->SetOamEntry(glyphX, 384 - scrollY + glyphY, 0, 0, 0, 0x300, 0x8000, 0, glyph->mCharCode - 32,
                                      0, (glyph->mAngle >> 7) & 31);
            }
        } else {
            // A pinned letter stops at a fixed height near the top instead of scrolling off.
            y = glyph->mY + (glyph->mOffsetY >> 12);
            if (384 - scrollY + y <= 192 && topCount < 128) {
                if (y + 384 - scrollY > 66) {
                    OamEntry *oamEntry = &gModeStaffroll->mTopOam[topCount++];
                    s32 glyphX = glyph->GetDrawX();
                    s32 glyphY = glyph->GetDrawY();
                    oamEntry->SetOamEntry(glyphX, 384 - scrollY + glyphY, 0, 0, 0, 0x300, 0x8000, 0,
                                          glyph->mCharCode - 32, 0, (glyph->mAngle >> 7) & 31);
                } else {
                    OamEntry *oamEntry = &gModeStaffroll->mTopOam[topCount++];
                    s32 glyphX = glyph->GetDrawX();
                    s32 glyphY = glyph->GetDrawY();
                    oamEntry->SetOamEntry(glyphX, 66 - y + glyphY, 0, 0, 0, 0x300, 0x8000, 0, glyph->mCharCode - 32, 0,
                                          (glyph->mAngle >> 7) & 31);
                }
            }
        }
        y = glyph->mY + (glyph->mOffsetY >> 12);
        if (408 - scrollY + y >= 192 && 384 - scrollY + y <= 384 && bottomCount < 128) {
            OamEntry *oamEntry = &gModeStaffroll->mBottomOam[bottomCount++];
            s32 glyphX = glyph->GetDrawX();
            s32 glyphY = glyph->GetDrawY();
            oamEntry->SetOamEntry(glyphX, 192 - scrollY + glyphY, 0, 0, 0, 0x300, 0x8000, 0, glyph->mCharCode - 32, 0,
                                  (glyph->mAngle >> 7) & 31);
        }
    }
    for (; bottomCount < 128; bottomCount++) {
        gModeStaffroll->mBottomOam[bottomCount].mAttrs =
            (gModeStaffroll->mBottomOam[bottomCount].mAttrs & 0xc1fffcff) | 0x200;
    }
    for (; topCount < 128; topCount++) {
        gModeStaffroll->mTopOam[topCount].mAttrs = (gModeStaffroll->mTopOam[topCount].mAttrs & 0xc1fffcff) | 0x200;
    }
    // From the end picture on the engines swap screens, so each sprite list goes to the other engine.
    if (frames == STAFFROLL_END_FRAME) {
        reg_GX_POWCNT = reg_GX_POWCNT & 0xffff7fff;
    }
    DC_FlushRange(gModeStaffroll->mBottomOam, 0x400);
    if (frames < STAFFROLL_END_FRAME) {
        GXS_LoadOAM(gModeStaffroll->mBottomOam, 0, 0x400);
    } else {
        GX_LoadOAM(gModeStaffroll->mBottomOam, 0, 0x400);
    }
    DC_FlushRange(gModeStaffroll->mTopOam, 0x400);
    if (frames < STAFFROLL_END_FRAME) {
        GX_LoadOAM(gModeStaffroll->mTopOam, 0, 0x400);
    } else {
        GXS_LoadOAM(gModeStaffroll->mTopOam, 0, 0x400);
    }
    ((u32 *) data_027c0000 + 0xc00)[0x3fe] |= 1;
    UploadStaffrollEndPalette(gModeStaffroll->mStaffrollEnd.mStaffrollEnd, frames - STAFFROLL_END_FRAME);
}

#pragma thumb on
