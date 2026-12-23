#pragma once

#include "types.h"
#include "main/code_020b494c.h"

struct PolygonAttr;

PolygonAttr *InitPolygonAttr(PolygonAttr *attr);

// Values written to the polygon attribute register; the set bit says they hold values.
struct PolygonAttr {
    PolygonAttr() {
        InitPolygonAttr(this);
    }

    /* 0x00 */ u32 mIsSet : 1;
    /* 0x04 */ u32 mLight;
    /* 0x08 */ u32 mPolygonMode;
    /* 0x0c */ u32 mCullMode;
    /* 0x10 */ u32 mPolygonId;
    /* 0x14 */ u32 mAlpha;
    /* 0x18 */ u32 mMiscFlags;
};

// Writes the given attributes, else the kept ones, else defaults.
void WritePolygonAttr(PolygonAttr *current, PolygonAttr *attr, u32 polygonId);

void ClearPolygonAttr(PolygonAttr *attr);

// An object kept in a list ordered by depth for drawing translucent polygons.
struct ZSort {
    ZSort();
    virtual ~ZSort();
    virtual Vec3 *GetPosition() = 0;
    virtual void Draw();

    /* 0x04 */ ZSort *mNext;
    /* 0x08 */ ZSort *mPrev;
    /* 0x0c */ PolygonAttr mAttr;
    /* 0x28 */ s32 mSortKey;
    /* 0x2c */ signed char mPolygonId;
};

void RemoveZSort(ZSort *entry);

void SetZSortPolygonAttr(ZSort &entry, s32 light, s32 polygonMode, s32 cullMode, s32 polygonId, s32 alpha,
                         s32 miscFlags);
void AddZSort(ZSort *entry);

extern ZSort *gZSortHead;
extern s32 gZSortMaxX;
extern s32 gZSortMinX;

// Draws at once when alpha is 31 or 0, else lists the object by its sort key.
void DrawOrAddZSort(ZSort &entry, s32 sortKey, s32 unused);

void ResetZSort(ZSort *entry);

class ZSortCamera : public HSN::CameraStd {
public:
    ZSortCamera() {}
    virtual BOOL SetupView();
    virtual void ReleaseView();

    /* 44 */ PolygonAttr mCurrentPolygonAttr;
};
