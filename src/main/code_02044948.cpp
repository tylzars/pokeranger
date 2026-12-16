#include "main/code_02044948.h"
#include "main/unk_types.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_02027124.h"

#pragma thumb on

// non-matching: size, frame: 0x88 bytes, not 0xac; the frame is 12 bytes, not 44; the two 12-byte ldmia/stmia copies
// through the locals at +32 and +20 are missing, the fields are stored from registers
int func_02044948(Vec3 *a) {
    Unk02003260F *p = data_020f44bc;
    UnkStruct_020f44bc_2 *q = p->mUnk_6f2c;
    s32 l[2];
    Vec3 w;
    if (q != 0 && q->mUnk_19e8 != 0 && func_020275ec(q->mUnk_19e8, l) != 0) {
        q = p->mUnk_6f2c;
        if (q != 0) {
            Vec3 v;
            v.x = q->mUnk_19ec.x + (q->mUnk_1a10.x + ((l[0] - 128) << 9));
            v.y = 0;
            v.z = q->mUnk_19ec.y + (q->mUnk_1a10.z + ((l[1] - 96) << 9));
            w = v;
        } else {
            Vec3 u;
            u.z = 0;
            u.y = 0;
            u.x = 0;
            w = u;
        }
        a->x = w.x;
        a->y = w.y;
        a->z = w.z;
        return 1;
    }
    return 0;
}

// non-matching: size, frame: 0x88 bytes, not 0xac; the frame is 12 bytes, not 44; the two 12-byte ldmia/stmia copies
// through the locals at +32 and +20 are missing, the fields are stored from registers
int func_020449f4(Vec3 *a) {
    Unk02003260F *p = data_020f44bc;
    UnkStruct_020f44bc_2 *q = p->mUnk_6f2c;
    s32 l[2];
    Vec3 w;
    if (q != 0 && q->mUnk_19e8 != 0 && func_02027668(q->mUnk_19e8, l) != 0) {
        q = p->mUnk_6f2c;
        if (q != 0) {
            Vec3 v;
            v.x = q->mUnk_19ec.x + (q->mUnk_1a10.x + ((l[0] - 128) << 9));
            v.y = 0;
            v.z = q->mUnk_19ec.y + (q->mUnk_1a10.z + ((l[1] - 96) << 9));
            w = v;
        } else {
            Vec3 u;
            u.z = 0;
            u.y = 0;
            u.x = 0;
            w = u;
        }
        a->x = w.x;
        a->y = w.y;
        a->z = w.z;
        return 1;
    }
    return 0;
}
