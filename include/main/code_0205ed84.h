#pragma once

#include "types.h"
#include "main/code_02047210.h"

struct ScrollPathPoint {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
};

struct ScrollPathNode {
    /* 00 */ ScrollPathPoint *mUnk_00;
    /* 04 */ ScrollPathNode *mSibling;
    /* 08 */ ScrollPathNode *mNext;
    /* 0c */ s32 mUnk_0c;
};

struct ScrollPathPointsHolder {
    /* 00 */ ScrollPathPoint *mUnk_00;
};

struct ScrollPathSet {
    /* 00 */ ScrollPathNode **mUnk_00;
    /* 04 */ Map *mMap;
    /* 08 */ s32 mOriginX;
    /* 0c */ s32 mOriginY;
};

struct Unk0205ed84 {
    /* 00 */ ScrollPathSet *mUnk_00;
    /* 04 */ ScrollPathNode *mUnk_04;
    /* 08 */ ScrollPathPoint *mUnk_08;
    /* 0c */ Map *mMap;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mDistance;
    /* 1c */ s32 mSegmentDistance;
    /* 20 */ s32 mSegmentLength;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mPointIndex;
    /* 2c */ u32 mUnk_2c;
    /* 30 */ s32 mFocusX;
    /* 34 */ s32 mFocusZ;
    /* 38 */ Vec3 mUnk_38;
};

// Declared here until the code that defines them is added.

void AdvanceScrollPathPoint(Unk0205ed84 *path, s32 growth);
ScrollPathNode *FindNextScrollPathNode(Unk0205ed84 *path);
Vec3 *func_0205ee28(Unk0205ed84 *path);
void func_0205ee84(Unk0205ed84 *path, s32 distance);
void func_0205ef9c(Unk0205ed84 *path, Vec3 *focus);
Unk0205ed84 *func_0205efb0(Unk0205ed84 *path, Map *map);
void EvaluateScrollPathCurve(ScrollPathPointsHolder *points, s32 index, s32 fraction, Vec3 *position);
void CopyScrollPathPoints(ScrollPathPointsHolder *points, s32 first, ScrollPathPoint *control);
void RebaseScrollPaths(ScrollPathSet *paths, Map *map);
void RebaseScrollPathNode(ScrollPathNode *node, s32 oldX, s32 oldY, s32 newX, s32 newY);
void RebaseScrollPathPoints(ScrollPathPoint *points, s32 oldX, s32 oldY, s32 newX, s32 newY);
