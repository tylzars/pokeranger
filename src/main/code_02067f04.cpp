#include "main/code_02067f04.h"
#include "main/code_02067a20.h"
#include "main/code_02066e28.h"
#include "main/code_020b2bb8.h"
#include "main/code_020b2bd4.h"
#include "registers.h"
#include "main/geometry_commands.h"

#pragma thumb off

static const s16 gBeamJitterByVariant[8] = {
    0x0400, 0x0800, 0x0000, 0x1000, 0x1400, 0x1400, 0x1400, 0x0000,
};

static inline void WriteBeamTexCoord(s32 texS, s32 texT) {
    reg_G3_TEXCOORD = PACK_HALFWORDS_S16(texS >> 8, texT >> 8);
}

static inline void WriteBeamVertex(s16 x, s16 y, s16 z) {
    reg_G3_VTX_16 = PACK_HALFWORDS_S16(x, y);
    reg_G3_VTX_16 = (u16) z;
}

static inline void WriteBeamVertexXZ(s16 x, s16 z) {
    reg_G3_VTX_XZ = PACK_HALFWORDS_S16(x, z);
}

static inline s32 MultiplyBeamFixed(s32 value, s32 factor) {
    return MUL_FIXED12_ROUNDED(value, factor);
}

static inline s16 GetBeamSin(s32 angle) {
    return gSinCosTable[(angle >> 4) * 2];
}

static inline s16 GetBeamCos(s32 angle) {
    return gSinCosTable[(angle >> 4) * 2 + 1];
}

static inline void WriteBeamMatrixPush() {
    reg_G3_MTX_PUSH = 0;
}

static inline void WriteBeamBeginVertices(s32 primitive) {
    reg_G3_BEGIN_VTXS = primitive;
}

static inline void WriteBeamEndVertices() {
    reg_G3_END_VTXS = 0;
}

static inline void WriteBeamMatrixPop(s32 count) {
    reg_G3_MTX_POP = count;
}

// Draws a beam as a chain of textured pieces with randomly offset, jagged joints.
void DrawJaggedBeamEffect(PolygonEffect *effect) {
    JaggedBeamParams *params = &effect->mParams;
    // Seeded from the effect, so the shape stays the same until the seed changes.
    RandomState random(params->mRandomSeed);
    u32 texAddress;
    s32 stepZ;
    s32 lowField;
    u32 plttAddress;
    s32 posX;
    s32 textureIndex;
    s32 one;
    s32 texHeight;
    s32 angle;
    s32 texT;
    s32 posZ;
    s32 midField;
    s32 stepX;
    s16 sideZ;
    s32 highField;
    PolygonEffectMgr *effects;

    lowField = 1;
    texHeight = 16;
    midField = 0;
    highField = 0;
    effects = gPolygonEffectMgr;
    one = 1;

    // Each kind picks its texture and the texture's size settings.
    switch (params->mTextureKind) {
        case 0:
            textureIndex = one;
            break;
        case 2:
            textureIndex = 3;
            break;
        case 1:
            textureIndex = 2;
            texHeight = 32;
            lowField = textureIndex;
            midField = textureIndex;
            highField = one;
            break;
        case 3:
            textureIndex = 4;
            lowField = 2;
            midField = one;
            break;
        case 4:
            textureIndex = 5;
            lowField = 3;
            midField = 2;
            texHeight = 32;
            highField = one;
            break;
        case 5:
        case 6:
            textureIndex = 6;
            highField = one;
            lowField = 3;
            midField = 2;
            texHeight = 32;
            break;
        case 7:
            textureIndex = 8;
            break;
    }
    FindOrLoadEffectTexture(effects, textureIndex, &texAddress, &plttAddress);

    reg_G3_TEXIMAGE_PARAM =
        (texAddress >> 3) | 0xc000000 | (lowField << 20) | (midField << 23) | 0xb0000 | (highField << 29);
    if (params->mFlashing == 0) {
        reg_G3_TEXPLTT_BASE = plttAddress >> 4;
    } else if (params->mTextureKind == 1) {
        reg_G3_TEXPLTT_BASE = GetFlashPlttAddress(effects, 1) >> 4;
    } else {
        reg_G3_TEXPLTT_BASE = GetFlashPlttAddress(effects, 0) >> 4;
    }
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff;
    reg_G3_POLYGON_ATTR = 0x140000c0 | (params->mAlpha << 16);

    s32 texS;
    s16 width;
    s32 length;
    s32 segmentZ;
    s32 dirX;
    s16 sideX;
    s32 rest;
    s32 dirZ;
    u32 roll;
    s32 stepLength;
    s16 jitterZ;
    s16 jitterX;
    posX = params->mStart.x;
    posZ = params->mStart.z;
    jitterX = 0;
    jitterZ = 0;
    width = params->mHalfWidth;
    // The texture scrolls along the beam as time passes.
    texS = ((params->mElapsedFrames << 2) & 0x3f) << 12;
    sideX = MUL_FIXED12_ROUNDED(GetBeamSin(params->mHeading), width);
    sideZ = MultiplyBeamFixed(width, (s16) -GetBeamCos(params->mHeading));
    length = 0x1000;
    dirX = MultiplyBeamFixed(length, GetBeamCos(params->mHeading));
    dirZ = MultiplyBeamFixed(length, GetBeamSin(params->mHeading));
    texT = (texHeight << 12) + 0x800;
    // The first piece narrows to a point at the start.
    WriteBeamMatrixPush();
    WriteBeamBeginVertices(1);
    WriteTranslation(posX, params->mStart.y, posZ);
    WriteBeamTexCoord(texS, -0x800);
    s32 edgeX = sideX;
    s32 edgeZ = sideZ;
    WriteBeamVertex(dirX + edgeX, 0, dirZ + edgeZ);
    WriteBeamTexCoord(texS, texT);
    segmentZ = posZ + dirZ;
    posX += dirX;
    texS -= 0x8000;
    edgeX = -edgeX;
    edgeZ = -edgeZ;
    WriteBeamVertexXZ(dirX + edgeX, dirZ + edgeZ);
    WriteBeamTexCoord(texS, texT);
    WriteBeamVertexXZ(0, 0);
    WriteBeamTexCoord(texS, -0x800);
    WriteBeamVertexXZ(0, 0);
    WriteBeamEndVertices();
    WriteBeamMatrixPop(1);
    // Middle pieces have random lengths.
    while (length < *(s32 *) &params->mLength - 0x2000) {
        roll = RandomBelow(&random, 16);
        stepLength = (roll << 11 >> 4) + 0x1000;
        stepX = MultiplyBeamFixed(GetBeamCos(params->mHeading), stepLength);
        stepZ = MultiplyBeamFixed(GetBeamSin(params->mHeading), stepLength);
        WriteBeamMatrixPush();
        WriteBeamBeginVertices(1);
        WriteTranslation(posX, params->mStart.y, segmentZ);
        WriteBeamTexCoord(texS, -0x800);
        WriteBeamVertex(sideX + jitterX, 0, sideZ + jitterZ);
        WriteBeamTexCoord(texS, texT);
        WriteBeamVertexXZ(jitterX - sideX, jitterZ - sideZ);
        texS -= stepLength << 3;
        s16 jitter = (gBeamJitterByVariant[params->mTextureKind] * RandomSigned(&random, 16)) >> 4;
        length += stepLength;
        jitterX = MultiplyBeamFixed(jitter, GetBeamSin(params->mHeading));
        jitterZ = MultiplyBeamFixed(jitter, -GetBeamCos(params->mHeading));
        WriteBeamTexCoord(texS, texT);
        WriteBeamVertexXZ(stepX + (jitterX - sideX), stepZ + (jitterZ - sideZ));
        WriteBeamTexCoord(texS, -0x800);
        posX += stepX;
        WriteBeamVertexXZ(stepX + (sideX + jitterX), stepZ + (sideZ + jitterZ));
        segmentZ += stepZ;
        WriteBeamEndVertices();
        WriteBeamMatrixPop(1);
    }
    // The last piece narrows to a point at the end.
    rest = params->mLength - length;
    if (rest > 0) {
        angle = params->mHeading;
        stepZ = MultiplyBeamFixed(GetBeamSin(angle), rest);
        WriteBeamMatrixPush();
        WriteBeamBeginVertices(1);
        WriteTranslation(posX, params->mStart.y, segmentZ);
        WriteBeamTexCoord(texS, -0x800);
        WriteBeamVertex(sideX + jitterX, 0, sideZ + jitterZ);
        WriteBeamTexCoord(texS, texT);
        texS -= rest << 3;
        WriteBeamVertexXZ(jitterX - sideX, jitterZ - sideZ);
        stepX = MultiplyBeamFixed(GetBeamCos(angle), rest);
        WriteBeamTexCoord(texS, texT);
        WriteBeamVertexXZ(stepX, stepZ);
        WriteBeamTexCoord(texS, -0x800);
        WriteBeamVertexXZ(stepX, stepZ);
        WriteBeamEndVertices();
        WriteBeamMatrixPop(1);
    }
}
