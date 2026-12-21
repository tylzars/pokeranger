#include "main/code_02053dd0.h"
#include "main/code_020b132c.h"
#include "main/code_02053e88.h"

#pragma thumb on

// non-matching: frame: call temporary at sp+60 and the copies at sp+36 and sp+48 vs call temporary at sp+36 and the
// copies at sp+48 and sp+60; the ldr at +0x2c: [sp, #36] vs [sp, #48]; the ldr at +0x46: [sp, #48] vs [sp, #60]
Vec3 func_02053dd0(u8 *a, Unk02003260C *b) {
    Vec3 v = func_02053e88(a);
    Vec3 q;
    Vec3 t;
    if (b) {
        Vec3 p = b->mUnk_19ec;
        q.x = p.x;
        q.y = p.y;
        q.z = p.z;
        Vec3 s = b->mUnk_19f8;
        t.x = s.x;
        t.y = s.y;
        t.z = s.z;
        func_020b1434(&t, &q);
        q.x += 0x10000;
        q.z += 0xc000;
        t.x -= 0x10000;
        t.z -= 0xc000;
        if (v.x < q.x) {
            v.x = q.x;
        } else if (v.x > t.x) {
            v.x = t.x;
        }
        if (v.z < q.z) {
            v.z = q.z;
        } else if (v.z > t.z) {
            v.z = t.z;
        }
    }
    return v;
}
