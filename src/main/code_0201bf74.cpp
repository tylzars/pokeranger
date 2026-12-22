#include "main/code_0201bf74.h"
#include "main/code_020b132c.h"
#include "fixed_vector_math_4.h"
#include "main/code_02003260.h"

#pragma thumb on

s32 IsPointInTrigger(Unk02003260A *p0, Unk0201b854D *trigger, Vec3 *origin, Vec3 *point) {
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
    f1 = *func_020b141c(&g1, &e);
    func_020b144c(&a, &f1);
    i1 = *point;
    h1 = *func_020b141c(&i1, &e);
    func_020b144c(&b, &h1);
    VEC_CrossProduct(&b, &a, &b);
    if (b.y < 0) {
        return FALSE;
    }
    d.x = origin->x + (trigger->mCorners[4] << 9);
    d.y = origin->y;
    d.z = origin->z + (trigger->mCorners[5] << 9);
    g2 = d;
    f2 = *func_020b141c(&g2, &c);
    func_020b144c(&a, &f2);
    i2 = *point;
    h2 = *func_020b141c(&i2, &c);
    func_020b144c(&b, &h2);
    VEC_CrossProduct(&b, &a, &b);
    if (b.y < 0) {
        return FALSE;
    }
    c.x = origin->x + (trigger->mCorners[6] << 9);
    c.y = origin->y;
    c.z = origin->z + (trigger->mCorners[7] << 9);
    g3 = c;
    f3 = *func_020b141c(&g3, &d);
    func_020b144c(&a, &f3);
    i3 = *point;
    h3 = *func_020b141c(&i3, &d);
    func_020b144c(&b, &h3);
    VEC_CrossProduct(&b, &a, &b);
    if (b.y < 0) {
        return FALSE;
    }
    g4 = e;
    f4 = *func_020b141c(&g4, &c);
    func_020b144c(&a, &f4);
    i4 = *point;
    h4 = *func_020b141c(&i4, &c);
    func_020b144c(&b, &h4);
    VEC_CrossProduct(&b, &a, &b);
    if (b.y < 0) {
        return FALSE;
    }
    return TRUE;
}
