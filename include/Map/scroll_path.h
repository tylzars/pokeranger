#pragma once

#include "types.h"
#include "Map/map.h"

#define SCROLL_PATH_FINISHED 1
#define SCROLL_PATH_LAST_NODE 2

struct ScrollPathPoint {
    /* 00 */ s32 mSpeed;
    /* 04 */ s32 mX;
    /* 08 */ s32 mY;
};

struct ScrollPathNode {
    /* 00 */ ScrollPathPoint *mPoints;
    /* 04 */ ScrollPathNode *mSibling;
    /* 08 */ ScrollPathNode *mNext;
    /* 0c */ s32 mUnk_0c;
};

struct ScrollPathPointsHolder {
    /* 00 */ ScrollPathPoint *mPoints;
};

struct ScrollPathSet {
    /* 00 */ ScrollPathNode **mRoots;
    /* 04 */ Map *mMap;
    /* 08 */ s32 mOriginX;
    /* 0c */ s32 mOriginY;
};

struct ScrollPath {
    ScrollPath(Map *map);
    void AdvanceScrollPathPoint(s32 growth);
    ScrollPathNode *FindNextScrollPathNode();
    Vec3 *ComputeScrollPathPosition();
    void AdvanceScrollPath(s32 distance);
    void SetScrollPathFocus(Vec3 *focus);

    /* 00 */ ScrollPathSet *mPathSet;
    /* 04 */ ScrollPathNode *mNode;
    /* 08 */ ScrollPathPoint *mPoints;
    /* 0c */ Map *mMap;
    /* 10 */ s32 mRootIndex;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mPrevScrollDistance;
    /* 1c */ s32 mSegmentDistance;
    /* 20 */ s32 mSegmentLength;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mPointIndex;
    /* 2c */ u32 mFlags;
    /* 30 */ s32 mFocusX;
    /* 34 */ s32 mFocusZ;
    /* 38 */ Vec3 mPosition;
};

void EvaluateScrollPathCurve(ScrollPathPointsHolder *points, s32 index, s32 fraction, Vec3 *position);
void CopyScrollPathPoints(ScrollPathPointsHolder *points, s32 first, ScrollPathPoint *control);
void RebaseScrollPaths(ScrollPathSet *paths, Map *map);
void RebaseScrollPathNode(ScrollPathNode *node, s32 oldX, s32 oldY, s32 newX, s32 newY);
void RebaseScrollPathPoints(ScrollPathPoint *points, s32 oldX, s32 oldY, s32 newX, s32 newY);

ScrollPathSet *GetScrollPathSet();
