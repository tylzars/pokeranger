#include "main/code_0205ed84.h"
#include "main/code_0205f2c4.h"
#include "code_020c1734.h"
#include "code_020c1750.h"
#include "main/code_020b187c.h"
#include "main/code_02047210.h"
#include "main/code_020346f0.h"

#pragma thumb off

// Scrolling along spline paths: each node is a point list, and a point's speed sets how fast its piece is crossed.
void RebaseScrollPathPoints(ScrollPathPoint *points, s32 oldX, s32 oldY, s32 newX, s32 newY) {
    s32 i;

    if (points == 0) {
        return;
    }
    for (i = 0; points[i].mUnk_00 != 0; i++) {
        points[i].mUnk_04 = newX + points[i].mUnk_04 - oldX;
        points[i].mUnk_08 = newY + points[i].mUnk_08 - oldY;
    }
}

void RebaseScrollPathNode(ScrollPathNode *node, s32 oldX, s32 oldY, s32 newX, s32 newY) {
    if (node == 0) {
        return;
    }
    RebaseScrollPathPoints(node->mUnk_00, oldX, oldY, newX, newY);
    if (node->mSibling != 0) {
        RebaseScrollPathNode(node->mSibling, oldX, oldY, newX, newY);
    }
    if (node->mNext != 0) {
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
    roots = paths->mUnk_00;
    Vec3 origin = map->mUnk_19ec;
    originY = origin.y;
    for (i = 0; roots[i] != 0; i++) {
        RebaseScrollPathNode(roots[i], paths->mOriginX, paths->mOriginY, origin.x, originY);
    }
    paths->mMap = map;
    paths->mOriginX = origin.x;
    paths->mOriginY = originY;
}

void CopyScrollPathPoints(ScrollPathPointsHolder *points, s32 first, ScrollPathPoint *control) {
    u32 i;

    for (i = 0; i < 4; i++) {
        control[i].mUnk_00 = (points->mUnk_00 + first)[i].mUnk_04;
        control[i].mUnk_04 = (points->mUnk_00 + first)[i].mUnk_08;
        control[i].mUnk_08 = 0;
    }
}

void EvaluateScrollPathCurve(ScrollPathPointsHolder *points, s32 index, s32 fraction, Vec3 *position) {
    ScrollPathPoint control[4];
    ScrollPathPoint *current = points->mUnk_00 + index;

    if (current[1].mUnk_00 == 0) {
        CopyScrollPathPoints(points, index - 3, control);
        EvaluateBSplineBeforeLast(position, control, fraction);
    } else if (current[2].mUnk_00 == 0) {
        CopyScrollPathPoints(points, index - 2, control);
        EvaluateBSplineLast(position, control, fraction);
    } else if (current[3].mUnk_00 == 0) {
        CopyScrollPathPoints(points, index - 1, control);
        EvaluateBSpline(position, control, fraction);
    } else {
        CopyScrollPathPoints(points, index, control);
        EvaluateBSpline(position, control, fraction);
    }
}

Unk0205ed84 *func_0205efb0(Unk0205ed84 *path, Map *map) {
    path->mUnk_08 = 0;
    path->mMap = map;
    path->mUnk_10 = 0;
    path->mUnk_14 = 0;
    path->mDistance = 0;
    path->mSegmentDistance = 0;
    path->mSegmentLength = 0;
    path->mUnk_24 = 0;
    path->mPointIndex = 0;
    path->mUnk_2c = 0;
    path->mFocusX = 0;
    path->mFocusZ = 0;
    path->mUnk_00 = GetScrollPathSet();
    if (path->mUnk_00 != 0) {
        RebaseScrollPaths(path->mUnk_00, path->mMap);
        path->mUnk_10 = 0;
        path->mUnk_04 = path->mUnk_00->mUnk_00[path->mUnk_10];
        path->mUnk_08 = path->mUnk_04->mUnk_00;
        path->mUnk_2c = 0;
        path->mUnk_38.x = path->mUnk_08->mUnk_04;
        path->mUnk_38.y = path->mUnk_08->mUnk_08;
        path->mUnk_38.z = 0;
    }
    return path;
}

void func_0205ef9c(Unk0205ed84 *path, Vec3 *focus) {
    path->mFocusX = focus->x;
    path->mFocusZ = focus->z;
}

void func_0205ee84(Unk0205ed84 *path, s32 distance) {
    ScrollPathNode *next;
    s32 growth = distance - path->mDistance;
    s32 position;

    path->mSegmentLength = func_020c1734(0x40000, path->mUnk_08->mUnk_00);
    position = path->mSegmentDistance + growth;
    if (position > path->mSegmentLength) {
        if ((path->mUnk_2c & 2) != 0) {
            if ((path->mUnk_08 + path->mPointIndex)[1].mUnk_00 == 0) {
                path->mSegmentDistance = path->mSegmentLength;
                path->mUnk_2c |= 1;
            } else {
                AdvanceScrollPathPoint(path, growth);
            }
        } else if ((path->mUnk_08 + path->mPointIndex)[4].mUnk_00 != 0) {
            AdvanceScrollPathPoint(path, growth);
        } else {
            next = FindNextScrollPathNode(path);
            if (next != 0) {
                path->mUnk_04 = next;
                path->mPointIndex = 0;
                path->mSegmentDistance = path->mSegmentDistance + growth - path->mSegmentLength;
                path->mUnk_08 = path->mUnk_04->mUnk_00;
            } else {
                AdvanceScrollPathPoint(path, growth);
                path->mUnk_2c |= 2;
            }
        }
    } else {
        path->mSegmentDistance = position;
    }
    path->mDistance = distance;
}

Vec3 *func_0205ee28(Unk0205ed84 *path) {
    ScrollPathPointsHolder points;
    s32 fraction = func_020c1734(path->mSegmentDistance, path->mSegmentLength);
    Vec3 previous = path->mUnk_38;

    points.mUnk_00 = path->mUnk_08;
    EvaluateScrollPathCurve(&points, path->mPointIndex, fraction, &path->mUnk_38);
    VEC_Distance(&previous, &path->mUnk_38);
    return &path->mUnk_38;
}

ScrollPathNode *FindNextScrollPathNode(Unk0205ed84 *path) {
    s32 distZ;
    ScrollPathNode *node = path->mUnk_04->mNext;
    s32 distance;
    s32 distX;
    s32 best;
    s32 focusZ;
    if (node != 0) {
        focusZ = path->mFocusZ;
        distance = node->mUnk_00[4].mUnk_08 - focusZ;
        if (distance < 0) {
            distance = -distance;
        }
        distX = node->mUnk_00[4].mUnk_04 - path->mFocusX;
        if (distX < 0) {
            distX = -(node->mUnk_00[4].mUnk_04 - path->mFocusX);
        }
        best = distX + distance;
        while (node->mSibling != 0) {
            ScrollPathNode *sibling = node->mSibling;
            distZ = sibling->mUnk_00[4].mUnk_08 - focusZ;
            if (distZ < 0) {
                distZ = -distZ;
            }
            distance = sibling->mUnk_00[4].mUnk_04 - path->mFocusX;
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

void AdvanceScrollPathPoint(Unk0205ed84 *path, s32 growth) {
    path->mPointIndex++;
    path->mSegmentDistance = path->mSegmentDistance + growth - path->mSegmentLength;
}
