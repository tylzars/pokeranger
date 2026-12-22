#include "itcm/code_01ff9ddc.h"
#include "code_020c1504.h"
#include "fixed_vector_math.h"

#pragma thumb off

static inline s32 DivideEdgeWidth(s32 length, s32 width) {
    return FX_DivS32(width, length);
}

void SetLineEdgePoints(CaptureLine *captureLine, Unk02022808B *points, s32 index, s32 halfWidth) {
    s32 normalX;
    s32 edgeX;
    s32 edgeY;
    s32 scale;
    s32 pointY;
    s32 pointX;
    Unk02022808B *before;
    if (index >= 1) {
        s32 normalY;
        pointX = points[index].mUnk_00_s << 12;
        pointY = points[index].mUnk_02_s << 12;
        normalX = pointY - (points[index - 1].mUnk_02_s << 12);
        normalY = -(pointX - (points[index - 1].mUnk_00_s << 12));
        scale =
            DivideEdgeWidth(FX_Sqrt((s32) ((s64) normalX * normalX + (s64) normalY * normalY >> 12)), halfWidth << 12);
        edgeX = normalX * scale >> 12;
        edgeY = normalY * scale >> 12;
        points[index].mUnk_04.mUnk_00 = edgeX + (points[index].mUnk_00_s << 12);
        points[index].mUnk_04.mUnk_04 = edgeY + (points[index].mUnk_02_s << 12);
        points[index].mUnk_04.mUnk_08 = (points[index].mUnk_00_s << 12) - edgeX;
        points[index].mUnk_04.mUnk_0c = (points[index].mUnk_02_s << 12) - edgeY;
        if (index < 2) {
            points[index - 1].mUnk_04.mUnk_00 = edgeX + (points[index - 1].mUnk_00_s << 12);
            points[index - 1].mUnk_04.mUnk_04 = edgeY + (points[index - 1].mUnk_02_s << 12);
            points[index - 1].mUnk_04.mUnk_08 = (points[index - 1].mUnk_00_s << 12) - edgeX;
            points[index - 1].mUnk_04.mUnk_0c = (points[index - 1].mUnk_02_s << 12) - edgeY;
        } else {
            before = &points[index - 2];
            normalY = -(pointX - (before->mUnk_00_s << 12));
            normalX = pointY - (before->mUnk_02_s << 12);
            scale =
                FX_DivS32(halfWidth << 12, FX_Sqrt((s32) ((s64) normalX * normalX + (s64) normalY * normalY >> 12)));
            edgeX = normalX * scale >> 12;
            edgeY = normalY * scale >> 12;
            points[index - 1].mUnk_04.mUnk_00 = edgeX + (points[index - 1].mUnk_00_s << 12);
            points[index - 1].mUnk_04.mUnk_04 = edgeY + (points[index - 1].mUnk_02_s << 12);
            points[index - 1].mUnk_04.mUnk_08 = (points[index - 1].mUnk_00_s << 12) - edgeX;
            points[index - 1].mUnk_04.mUnk_0c = (points[index - 1].mUnk_02_s << 12) - edgeY;
        }
    }
}

BOOL DoesCircleTouchLine(s32 centerX, s32 centerY, s32 radius, Unk02022808B *points, s32 segmentCount) {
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
        s32 deltaX = points->mUnk_00_s - centerX;
        s32 deltaY = points->mUnk_02_s - centerY;
        if (FX_Sqrt(deltaX * deltaX + deltaY * deltaY << 12) >> 12 <= radius) {
            return TRUE;
        }
    } else {
        s32 farAway = 0x7fffffff;
        for (s32 i = 0; i <= segmentCount - 1; i++) {
            s32 startX = points[i].mUnk_00_s;
            s32 startY = points[i].mUnk_02_s;
            s32 endX = points[i + 1].mUnk_00_s;
            s32 endY = points[i + 1].mUnk_02_s;
            s32 distance;
            s32 relX = centerX - endX;
            s32 relY = centerY - endY;
            s32 segmentX = startX - endX;
            s32 segmentY = startY - endY;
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
