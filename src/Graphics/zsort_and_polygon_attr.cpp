#include "Graphics/zsort_and_polygon_attr.h"
#include "registers.h"

#pragma thumb off

ZSort *gZSortHead;
s32 gZSortMinX;
s32 gZSortMaxX;

ZSort::ZSort() {
    ResetZSort(this);
}

ZSort::~ZSort() {}

void ResetZSort(ZSort *entry) {
    entry->mPolygonId = -1;
    ClearPolygonAttr(&entry->mAttr);
    entry->mPrev = NULL;
    entry->mNext = entry->mPrev;
}

void DrawOrAddZSort(ZSort &entry, s32 sortKey, s32 unused) {
    if (entry.mAttr.mAlpha == 31 || entry.mAttr.mAlpha == 0) {
        entry.Draw();
    } else {
        entry.mSortKey = sortKey;
        AddZSort(&entry);
    }
}

// Inserts an entry into the draw order by its sort key and widens the list's X bounds.
void AddZSort(ZSort *entry) {
    ZSort *prev;
    ZSort *next;
    ZSort *head;
    s32 posX;

    RemoveZSort(entry);
    prev = NULL;
    next = gZSortHead;
    while (next != NULL) {
        if (entry->mSortKey < next->mSortKey) {
            break;
        }
        prev = next;
        next = next->mNext;
    }
    posX = entry->GetPosition()->x;
    head = gZSortHead;
    if (head == NULL) {
        gZSortMaxX = posX;
        gZSortMinX = posX;
    } else {
        if (gZSortMinX > posX) {
            gZSortMinX = posX;
        }
        if (gZSortMaxX < posX) {
            gZSortMaxX = posX;
        }
    }
    if (prev == NULL) {
        entry->mNext = head;
        entry->mPrev = NULL;
        gZSortHead = entry;
    } else {
        entry->mNext = prev->mNext;
        entry->mPrev = prev;
        prev->mNext = entry;
        if (entry->mNext != NULL) {
            entry->mNext->mPrev = entry;
        }
    }
}

void RemoveZSort(ZSort *entry) {
    if (entry->mNext != NULL) {
        entry->mNext->mPrev = entry->mPrev;
    }
    if (entry->mPrev != NULL) {
        entry->mPrev->mNext = entry->mNext;
    }
    if (gZSortHead == entry) {
        gZSortHead = entry->mNext;
    }
    entry->mNext = entry->mPrev = NULL;
}

PolygonAttr *InitPolygonAttr(PolygonAttr *attr) {
    ClearPolygonAttr(attr);
    return attr;
}

void ClearPolygonAttr(PolygonAttr *attr) {
    attr->mIsSet = FALSE;
}

static inline void WritePolygonAttrRegister(u32 light, u32 polygonMode, u32 cullMode, u32 polygonId, u32 alpha,
                                            u32 miscFlags) {
    reg_G3_POLYGON_ATTR = POLYGON_MODE(polygonMode) | light | POLYGON_FACES(cullMode) | miscFlags |
                          POLYGON_ID(polygonId) | POLYGON_ALPHA(alpha);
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

void SetZSortPolygonAttr(ZSort &entry, s32 light, s32 polygonMode, s32 cullMode, s32 polygonId, s32 alpha,
                         s32 miscFlags) {
    entry.mAttr.mLight = light;
    entry.mAttr.mPolygonMode = polygonMode;
    entry.mAttr.mCullMode = cullMode;
    entry.mAttr.mPolygonId = polygonId;
    entry.mAttr.mAlpha = alpha;
    entry.mAttr.mMiscFlags = miscFlags;
    entry.mAttr.mIsSet = TRUE;
}

// Sets up the camera and, if that succeeds, empties the sorted list.
BOOL ZSortCamera::SetupView() {
    if (CameraStd::SetupView() != FALSE) {
        while (1) {
            if (gZSortHead == NULL) {
                break;
            }
            RemoveZSort(gZSortHead);
        }
        gZSortHead = NULL;
        return TRUE;
    }
    return FALSE;
}

void ZSort::Draw() {}

#pragma thumb on
