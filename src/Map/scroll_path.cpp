#include "Map/scroll_path.h"
#include "Weather/map_weather_set.h"
#include "Map/scroll_path_points.h"
#include "Weather/map_weather_layers.h"
#include "Map/map.h"
#include "types.h"
#include "Graphics/screen_point.h"
#include "fixed_divide_and_square_root.h"
#include "fixed_vector_operations.h"
#include "Math/b_spline.h"

static ScrollPathNode gScrollPathNode = {gScrollPathPoints, NULL, NULL, 0};
static ScrollPathNode *gScrollPathRoots[2] = {&gScrollPathNode, NULL};
static ScrollPathSet gScrollPathSet = {gScrollPathRoots, NULL, 0, 0};

ScrollPathSet *GetScrollPathSet() {
    return &gScrollPathSet;
}

#pragma thumb off

// Scrolling along spline paths: each node is a point list, and a point's speed sets how fast its piece is crossed.
void RebaseScrollPathPoints(ScrollPathPoint *points, s32 oldX, s32 oldY, s32 newX, s32 newY) {
    s32 i;

    if (points == NULL) {
        return;
    }
    for (i = 0; points[i].mSpeed != 0; i++) {
        points[i].mX = newX + points[i].mX - oldX;
        points[i].mY = newY + points[i].mY - oldY;
    }
}

void RebaseScrollPathNode(ScrollPathNode *node, s32 oldX, s32 oldY, s32 newX, s32 newY) {
    if (node == NULL) {
        return;
    }
    RebaseScrollPathPoints(node->mPoints, oldX, oldY, newX, newY);
    if (node->mSibling != NULL) {
        RebaseScrollPathNode(node->mSibling, oldX, oldY, newX, newY);
    }
    if (node->mNext != NULL) {
        RebaseScrollPathNode(node->mNext, oldX, oldY, newX, newY);
    }
}

void RebaseScrollPaths(ScrollPathSet *paths, Map *map) {
    s32 i;
    ScrollPathNode **roots;
    s32 originY;

    if (paths->mMap == map) {
        return;
    }
    roots = paths->mRoots;
    Vec3 origin = map->mOrigin;
    originY = origin.y;
    for (i = 0; roots[i] != NULL; i++) {
        RebaseScrollPathNode(roots[i], paths->mOriginX, paths->mOriginY, origin.x, originY);
    }
    paths->mMap = map;
    paths->mOriginX = origin.x;
    paths->mOriginY = originY;
}

void CopyScrollPathPoints(ScrollPathPointsHolder *points, s32 first, ScrollPathPoint *control) {
    u32 i;

    for (i = 0; i < 4; i++) {
        control[i].mSpeed = (points->mPoints + first)[i].mX;
        control[i].mX = (points->mPoints + first)[i].mY;
        control[i].mY = 0;
    }
}

// A zero speed ahead marks the path's end; the control points shift back so none lies past it.
void EvaluateScrollPathCurve(ScrollPathPointsHolder *points, s32 index, s32 fraction, Vec3 *position) {
    ScrollPathPoint control[4];
    ScrollPathPoint *current = points->mPoints + index;

    if (current[1].mSpeed == 0) {
        CopyScrollPathPoints(points, index - 3, control);
        EvaluateBSplineBeforeLast(position, control, fraction);
    } else if (current[2].mSpeed == 0) {
        CopyScrollPathPoints(points, index - 2, control);
        EvaluateBSplineLast(position, control, fraction);
    } else if (current[3].mSpeed == 0) {
        CopyScrollPathPoints(points, index - 1, control);
        EvaluateBSpline(position, control, fraction);
    } else {
        CopyScrollPathPoints(points, index, control);
        EvaluateBSpline(position, control, fraction);
    }
}

ScrollPath::ScrollPath(Map *map) {
    mPoints = NULL;
    mMap = map;
    mRootIndex = 0;
    mUnk_14 = 0;
    mDistance = 0;
    mSegmentDistance = 0;
    mSegmentLength = 0;
    mUnk_24 = 0;
    mPointIndex = 0;
    mFlags = 0;
    mFocusX = 0;
    mFocusZ = 0;
    mPathSet = GetScrollPathSet();
    if (mPathSet != NULL) {
        RebaseScrollPaths(mPathSet, mMap);
        mRootIndex = 0;
        mNode = mPathSet->mRoots[mRootIndex];
        mPoints = mNode->mPoints;
        mFlags = 0;
        mPosition.x = mPoints->mX;
        mPosition.y = mPoints->mY;
        mPosition.z = 0;
    }
}

void ScrollPath::SetScrollPathFocus(Vec3 *focus) {
    mFocusX = focus->x;
    mFocusZ = focus->z;
}

void ScrollPath::AdvanceScrollPath(s32 distance) {
    ScrollPathNode *next;
    s32 growth = distance - mDistance;
    s32 position;

    mSegmentLength = DivideFixed(0x40000, mPoints->mSpeed);
    position = mSegmentDistance + growth;
    if (position > mSegmentLength) {
        if ((mFlags & SCROLL_PATH_LAST_NODE) != 0) {
            if ((mPoints + mPointIndex)[1].mSpeed == 0) {
                mSegmentDistance = mSegmentLength;
                mFlags |= SCROLL_PATH_FINISHED;
            } else {
                AdvanceScrollPathPoint(growth);
            }
        } else if ((mPoints + mPointIndex)[4].mSpeed != 0) {
            AdvanceScrollPathPoint(growth);
        } else {
            next = FindNextScrollPathNode();
            if (next != NULL) {
                mNode = next;
                mPointIndex = 0;
                mSegmentDistance = mSegmentDistance + growth - mSegmentLength;
                mPoints = mNode->mPoints;
            } else {
                AdvanceScrollPathPoint(growth);
                mFlags |= SCROLL_PATH_LAST_NODE;
            }
        }
    } else {
        mSegmentDistance = position;
    }
    mDistance = distance;
}

Vec3 *ScrollPath::ComputeScrollPathPosition() {
    ScrollPathPointsHolder points;
    s32 fraction = DivideFixed(mSegmentDistance, mSegmentLength);
    Vec3 previous = mPosition;

    points.mPoints = mPoints;
    EvaluateScrollPathCurve(&points, mPointIndex, fraction, &mPosition);
    VEC_Distance(&previous, &mPosition);
    return &mPosition;
}

ScrollPathNode *ScrollPath::FindNextScrollPathNode() {
    s32 distZ;
    ScrollPathNode *node = mNode->mNext;
    s32 distance;
    s32 distX;
    s32 best;
    s32 focusZ;
    if (node != NULL) {
        focusZ = mFocusZ;
        distance = node->mPoints[4].mY - focusZ;
        if (distance < 0) {
            distance = -distance;
        }
        distX = node->mPoints[4].mX - mFocusX;
        if (distX < 0) {
            distX = -(node->mPoints[4].mX - mFocusX);
        }
        best = distX + distance;
        while (node->mSibling != NULL) {
            ScrollPathNode *sibling = node->mSibling;
            distZ = sibling->mPoints[4].mY - focusZ;
            if (distZ < 0) {
                distZ = -distZ;
            }
            distance = sibling->mPoints[4].mX - mFocusX;
            if (distance < 0) {
                distance = -distance;
            }
            distance = distance + distZ;
            if (distance < best) {
                best = distance;
            }
            node = sibling;
        }
    }
    return node;
}

void ScrollPath::AdvanceScrollPathPoint(s32 growth) {
    mPointIndex++;
    mSegmentDistance = mSegmentDistance + growth - mSegmentLength;
}

#pragma thumb on
