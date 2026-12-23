#include "Capture/capture_line_edges_and_touch.h"
#include "code_020c1504.h"
#include "fixed_vector_math.h"

#pragma thumb off

static inline s32 DivideEdgeWidth(s32 length, s32 width) {
    return FX_DivS32(width, length);
}

// Sets a point's two edge points and redoes the point before: from both steps, or from this one for point 0.
void SetLineEdgePoints(CaptureLine *captureLine, LinePoint *points, s32 index, s32 halfWidth) {
    s32 normalX;
    s32 edgeX;
    s32 edgeY;
    s32 scale;
    s32 pointY;
    s32 pointX;
    LinePoint *before;
    if (index >= 1) {
        s32 normalY;
        pointX = points[index].mSignedX << 12;
        pointY = points[index].mSignedY << 12;
        normalX = pointY - (points[index - 1].mSignedY << 12);
        normalY = -(pointX - (points[index - 1].mSignedX << 12));
        scale = DivideEdgeWidth(FX_Sqrt((s64) normalX * normalX + (s64) normalY * normalY >> 12), halfWidth << 12);
        edgeX = normalX * scale >> 12;
        edgeY = normalY * scale >> 12;
        points[index].mEdge.mCoords[0] = edgeX + (points[index].mSignedX << 12);
        points[index].mEdge.mCoords[1] = edgeY + (points[index].mSignedY << 12);
        points[index].mEdge.mCoords[2] = (points[index].mSignedX << 12) - edgeX;
        points[index].mEdge.mCoords[3] = (points[index].mSignedY << 12) - edgeY;
        if (index < 2) {
            points[index - 1].mEdge.mCoords[0] = edgeX + (points[index - 1].mSignedX << 12);
            points[index - 1].mEdge.mCoords[1] = edgeY + (points[index - 1].mSignedY << 12);
            points[index - 1].mEdge.mCoords[2] = (points[index - 1].mSignedX << 12) - edgeX;
            points[index - 1].mEdge.mCoords[3] = (points[index - 1].mSignedY << 12) - edgeY;
        } else {
            before = &points[index - 2];
            normalY = -(pointX - (before->mSignedX << 12));
            normalX = pointY - (before->mSignedY << 12);
            scale = FX_DivS32(halfWidth << 12, FX_Sqrt((s64) normalX * normalX + (s64) normalY * normalY >> 12));
            edgeX = normalX * scale >> 12;
            edgeY = normalY * scale >> 12;
            points[index - 1].mEdge.mCoords[0] = edgeX + (points[index - 1].mSignedX << 12);
            points[index - 1].mEdge.mCoords[1] = edgeY + (points[index - 1].mSignedY << 12);
            points[index - 1].mEdge.mCoords[2] = (points[index - 1].mSignedX << 12) - edgeX;
            points[index - 1].mEdge.mCoords[3] = (points[index - 1].mSignedY << 12) - edgeY;
        }
    }
}

// Whether a circle on the screen touches a line of points, or its one point when it has no segments.
BOOL DoesCircleTouchLine(s32 centerX, s32 centerY, s32 radius, LinePoint *points, s32 segmentCount) {
    // A circle wholly off the screen touches nothing.
    if (centerX < -radius) {
        return FALSE;
    }
    if (centerY < -radius) {
        return FALSE;
    }
    if (centerX > radius + 0x100) {
        return FALSE;
    }
    if (centerY > radius + 0xc0) {
        return FALSE;
    }
    if (segmentCount == 0) {
        s32 deltaX = points->mSignedX - centerX;
        s32 deltaY = points->mSignedY - centerY;
        if (FX_Sqrt(deltaX * deltaX + deltaY * deltaY << 12) >> 12 <= radius) {
            return TRUE;
        }
    } else {
        s32 farAway = 0x7fffffff;
        for (s32 i = 0; i <= segmentCount - 1; i++) {
            s32 startX = points[i].mSignedX;
            s32 startY = points[i].mSignedY;
            s32 endX = points[i + 1].mSignedX;
            s32 endY = points[i + 1].mSignedY;
            s32 distance;
            s32 relX = centerX - endX;
            s32 relY = centerY - endY;
            s32 segmentX = startX - endX;
            s32 segmentY = startY - endY;
            // Past either end the distance is to that end point, otherwise to the segment itself.
            if (segmentX * relX + segmentY * relY < 0) {
                distance = FX_Sqrt(relX * relX + relY * relY << 12) >> 12;
            } else {
                relX = centerX - startX;
                relY = centerY - startY;
                segmentX = endX - startX;
                segmentY = endY - startY;
                if (segmentX * relX + segmentY * relY < 0) {
                    distance = FX_Sqrt(relX * relX + relY * relY << 12) >> 12;
                } else {
                    distance = FX_Sqrt(segmentX * segmentX + segmentY * segmentY << 12) >> 12;
                    if (distance == 0) {
                        distance = farAway;
                    } else {
                        s32 cross = segmentY * relX - segmentX * relY;
                        distance = FX_DivS32(cross < 0 ? -cross : cross, distance);
                    }
                }
            }
            if (distance <= radius) {
                return TRUE;
            }
        }
    }
    return FALSE;
}
