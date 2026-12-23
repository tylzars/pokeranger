#include "main/code_0201bf74.h"
#include "main/code_020b132c.h"
#include "fixed_vector_math_4.h"

#pragma thumb on

// Whether a point lies inside a trigger's four-cornered area, seen from above.
BOOL IsPointInTrigger(MissionState *missionState, AreaTrigger *trigger, Vec3 *origin, Vec3 *point) {
    Vec3 side;
    Vec3 sideCross;
    Vec3 secondOrFourthCorner;
    Vec3 thirdCorner;
    Vec3 firstCorner;
    Vec3 firstEdge;
    Vec3 firstEnd;
    Vec3 firstOffset;
    Vec3 firstPoint;
    Vec3 secondEdge;
    Vec3 secondEnd;
    Vec3 secondOffset;
    Vec3 secondPoint;
    Vec3 thirdEdge;
    Vec3 thirdEnd;
    Vec3 thirdOffset;
    Vec3 thirdPoint;
    Vec3 lastEdge;
    Vec3 lastEnd;
    Vec3 lastOffset;
    Vec3 lastPoint;
    side.x = side.y = side.z = 0;
    sideCross.x = sideCross.y = sideCross.z = 0;
    secondOrFourthCorner.x = secondOrFourthCorner.y = secondOrFourthCorner.z = 0;
    thirdCorner.x = thirdCorner.y = thirdCorner.z = 0;
    firstCorner.x = firstCorner.y = firstCorner.z = 0;
    firstCorner.x = origin->x + (trigger->mCorners[0] << 9);
    firstCorner.y = origin->y;
    firstCorner.z = origin->z + (trigger->mCorners[1] << 9);
    secondOrFourthCorner.x = origin->x + (trigger->mCorners[2] << 9);
    secondOrFourthCorner.y = origin->y;
    secondOrFourthCorner.z = origin->z + (trigger->mCorners[3] << 9);
    firstEnd = secondOrFourthCorner;
    firstEdge = *SubtractFromVec(&firstEnd, firstCorner);
    CopyVec(&side, &firstEdge);
    firstPoint = *point;
    firstOffset = *SubtractFromVec(&firstPoint, firstCorner);
    CopyVec(&sideCross, &firstOffset);
    VEC_CrossProduct(&sideCross, &side, &sideCross);
    // Outside as soon as the point is on the wrong side of an edge, so the area must be convex.
    if (sideCross.y < 0) {
        return FALSE;
    }
    thirdCorner.x = origin->x + (trigger->mCorners[4] << 9);
    thirdCorner.y = origin->y;
    thirdCorner.z = origin->z + (trigger->mCorners[5] << 9);
    secondEnd = thirdCorner;
    secondEdge = *SubtractFromVec(&secondEnd, secondOrFourthCorner);
    CopyVec(&side, &secondEdge);
    secondPoint = *point;
    secondOffset = *SubtractFromVec(&secondPoint, secondOrFourthCorner);
    CopyVec(&sideCross, &secondOffset);
    VEC_CrossProduct(&sideCross, &side, &sideCross);
    if (sideCross.y < 0) {
        return FALSE;
    }
    secondOrFourthCorner.x = origin->x + (trigger->mCorners[6] << 9);
    secondOrFourthCorner.y = origin->y;
    secondOrFourthCorner.z = origin->z + (trigger->mCorners[7] << 9);
    thirdEnd = secondOrFourthCorner;
    thirdEdge = *SubtractFromVec(&thirdEnd, thirdCorner);
    CopyVec(&side, &thirdEdge);
    thirdPoint = *point;
    thirdOffset = *SubtractFromVec(&thirdPoint, thirdCorner);
    CopyVec(&sideCross, &thirdOffset);
    VEC_CrossProduct(&sideCross, &side, &sideCross);
    if (sideCross.y < 0) {
        return FALSE;
    }
    lastEnd = firstCorner;
    lastEdge = *SubtractFromVec(&lastEnd, secondOrFourthCorner);
    CopyVec(&side, &lastEdge);
    lastPoint = *point;
    lastOffset = *SubtractFromVec(&lastPoint, secondOrFourthCorner);
    CopyVec(&sideCross, &lastOffset);
    VEC_CrossProduct(&sideCross, &side, &sideCross);
    if (sideCross.y < 0) {
        return FALSE;
    }
    return TRUE;
}
