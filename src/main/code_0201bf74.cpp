#include "main/code_0201bf74.h"
#include "main/code_020b132c.h"
#include "fixed_vector_math_4.h"

#pragma thumb on

s32 IsPointInTrigger(MissionState *p0, AreaTrigger *trigger, Vec3 *origin, Vec3 *point) {
    Vec3 a;
    Vec3 b;
    Vec3 c;
    Vec3 d;
    Vec3 e;
    Vec3 f1;
    Vec3 g1;
    Vec3 h1;
    Vec3 i1;
    Vec3 f2;
    Vec3 g2;
    Vec3 h2;
    Vec3 i2;
    Vec3 f3;
    Vec3 g3;
    Vec3 h3;
    Vec3 i3;
    Vec3 f4;
    Vec3 g4;
    Vec3 h4;
    Vec3 i4;
    a.x = a.y = a.z = 0;
    b.x = b.y = b.z = 0;
    c.x = c.y = c.z = 0;
    d.x = d.y = d.z = 0;
    e.x = e.y = e.z = 0;
    e.x = origin->x + (trigger->mCorners[0] << 9);
    e.y = origin->y;
    e.z = origin->z + (trigger->mCorners[1] << 9);
    c.x = origin->x + (trigger->mCorners[2] << 9);
    c.y = origin->y;
    c.z = origin->z + (trigger->mCorners[3] << 9);
    g1 = c;
    f1 = *SubtractFromVec(&g1, &e);
    CopyVec(&a, &f1);
    i1 = *point;
    h1 = *SubtractFromVec(&i1, &e);
    CopyVec(&b, &h1);
    VEC_CrossProduct(&b, &a, &b);
    if (b.y < 0) {
        return FALSE;
    }
    d.x = origin->x + (trigger->mCorners[4] << 9);
    d.y = origin->y;
    d.z = origin->z + (trigger->mCorners[5] << 9);
    g2 = d;
    f2 = *SubtractFromVec(&g2, &c);
    CopyVec(&a, &f2);
    i2 = *point;
    h2 = *SubtractFromVec(&i2, &c);
    CopyVec(&b, &h2);
    VEC_CrossProduct(&b, &a, &b);
    if (b.y < 0) {
        return FALSE;
    }
    c.x = origin->x + (trigger->mCorners[6] << 9);
    c.y = origin->y;
    c.z = origin->z + (trigger->mCorners[7] << 9);
    g3 = c;
    f3 = *SubtractFromVec(&g3, &d);
    CopyVec(&a, &f3);
    i3 = *point;
    h3 = *SubtractFromVec(&i3, &d);
    CopyVec(&b, &h3);
    VEC_CrossProduct(&b, &a, &b);
    if (b.y < 0) {
        return FALSE;
    }
    g4 = e;
    f4 = *SubtractFromVec(&g4, &c);
    CopyVec(&a, &f4);
    i4 = *point;
    h4 = *SubtractFromVec(&i4, &c);
    CopyVec(&b, &h4);
    VEC_CrossProduct(&b, &a, &b);
    if (b.y < 0) {
        return FALSE;
    }
    return TRUE;
}
