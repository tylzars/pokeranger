#include "main/code_020071f8.h"

#pragma thumb off

void SetZSortPolygonAttr(void *self, s32 light, s32 polygonMode, s32 cullMode, s32 polygonId, s32 alpha,
                         s32 miscFlags) {
    Unk020071f8 *zsort = (Unk020071f8 *) self;
    zsort->mLight = light;
    zsort->mPolygonMode = polygonMode;
    zsort->mCullMode = cullMode;
    zsort->mPolygonId = polygonId;
    zsort->mAlpha = alpha;
    zsort->mMiscFlags = miscFlags;
    zsort->mAttr = (zsort->mAttr & ~1) | 1;
}
