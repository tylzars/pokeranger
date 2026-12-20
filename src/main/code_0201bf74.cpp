#include "main/code_0201bf74.h"
#include "main/code_020b132c.h"
#include "fixed_vector_math_4.h"
#include "main/code_02003260.h"

#pragma thumb on

s32 func_0201bf74(Unk02003260A *p0, Unk0201b854D *p1, Vec3 *p2, Vec3 *p3) {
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
    e.x = p2->x + (p1->mUnk_08[0] << 9);
    e.y = p2->y;
    e.z = p2->z + (p1->mUnk_08[1] << 9);
    c.x = p2->x + (p1->mUnk_08[2] << 9);
    c.y = p2->y;
    c.z = p2->z + (p1->mUnk_08[3] << 9);
    g1 = c;
    f1 = *func_020b141c(&g1, &e);
    func_020b144c(&a, &f1);
    i1 = *p3;
    h1 = *func_020b141c(&i1, &e);
    func_020b144c(&b, &h1);
    VEC_CrossProduct(&b, &a, &b);
    if (b.y < 0) {
        return 0;
    }
    d.x = p2->x + (p1->mUnk_08[4] << 9);
    d.y = p2->y;
    d.z = p2->z + (p1->mUnk_08[5] << 9);
    g2 = d;
    f2 = *func_020b141c(&g2, &c);
    func_020b144c(&a, &f2);
    i2 = *p3;
    h2 = *func_020b141c(&i2, &c);
    func_020b144c(&b, &h2);
    VEC_CrossProduct(&b, &a, &b);
    if (b.y < 0) {
        return 0;
    }
    c.x = p2->x + (p1->mUnk_08[6] << 9);
    c.y = p2->y;
    c.z = p2->z + (p1->mUnk_08[7] << 9);
    g3 = c;
    f3 = *func_020b141c(&g3, &d);
    func_020b144c(&a, &f3);
    i3 = *p3;
    h3 = *func_020b141c(&i3, &d);
    func_020b144c(&b, &h3);
    VEC_CrossProduct(&b, &a, &b);
    if (b.y < 0) {
        return 0;
    }
    g4 = e;
    f4 = *func_020b141c(&g4, &c);
    func_020b144c(&a, &f4);
    i4 = *p3;
    h4 = *func_020b141c(&i4, &c);
    func_020b144c(&b, &h4);
    VEC_CrossProduct(&b, &a, &b);
    if (b.y < 0) {
        return 0;
    }
    return 1;
}
