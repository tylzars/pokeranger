#include "main/code_02044e20.h"
#include "main/code_02045564.h"

#pragma thumb on

void func_02044e20(Unk02044bd4 *a, s32 *b, Vec3 *c, s32 *d) {
    s32 e = *b - *(s32 *) ((u8 *) a + 0x60);
    s32 f = e >> 11;
    s32 g = e & 0x7ff;
    Vec3 *p = func_02044bf0(a, f);
    *c = *p;
    Vec3 h = *func_02044bf0(a, f + 1);
    h.x -= c->x;
    h.y -= c->y;
    h.z -= c->z;
    *d = func_02045564(h.x, h.z);
    if (g != 0) {
        s64 t;
        t = (s64) h.x * g;
        c->x += (s32) ((t + 0x800) >> 12) * 2;
        t = (s64) h.y * g;
        c->y += (s32) ((t + 0x800) >> 12) * 2;
        t = (s64) h.z * g;
        c->z += (s32) ((t + 0x800) >> 12) * 2;
    }
}
