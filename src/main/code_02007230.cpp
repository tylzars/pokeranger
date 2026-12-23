#include "main/code_02007230.h"
#include "registers.h"

#pragma thumb off

static inline void WritePolygonAttrRegister(u32 light, u32 polygonMode, u32 cullMode, u32 polygonId, u32 alpha,
                                            u32 miscFlags) {
    reg_G3_POLYGON_ATTR = (polygonMode << 4) | light | (cullMode << 6) | miscFlags | (polygonId << 24) | (alpha << 16);
}

void WritePolygonAttr(PolygonAttr *current, PolygonAttr *attr, u32 polygonId) {
    if (attr->mIsSet != 0) {
        WritePolygonAttrRegister(current->mLight = attr->mLight, current->mPolygonMode = attr->mPolygonMode,
                                 current->mCullMode = attr->mCullMode, current->mPolygonId = polygonId,
                                 current->mAlpha = attr->mAlpha, current->mMiscFlags = attr->mMiscFlags);
        current->mIsSet = TRUE;
    } else if (current->mIsSet != 0) {
        WritePolygonAttrRegister(current->mLight, current->mPolygonMode, current->mCullMode,
                                 current->mPolygonId = polygonId, current->mAlpha, current->mMiscFlags);
    } else {
        WritePolygonAttrRegister(0, 0, 3, current->mPolygonId = polygonId, 0x1e, 0);
    }
}
