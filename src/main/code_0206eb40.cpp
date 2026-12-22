#include "main/code_0206eb40.h"
#include "main/code_0206b798.h"
#include "main/code_0206e838.h"
#include "main/code_0206eefc.h"
#include "main/code_0206ee78.h"

#pragma thumb off

Vec3 *func_0206ebb0(Unk0206a318C *a) {
    if (a->mUnk_00 != 0) {
        if (a->mUnk_00 != 0 && a->mUnk_00->mUnk_00 != 0 && a->mUnk_00->mUnk_4c == a->mUnk_04) {
            if (func_0206e838(a->mUnk_00->mUnk_00) == 0) {
                return &a->mUnk_00->mUnk_04;
            }
        }
        return GetEffectPosBySerial(a->mUnk_00->mUnk_58_p, a);
    }
    return 0;
}

void func_0206eb78(Unk0206a318C *a, Vec3 *b) {
    func_0206eefc(a, b);
    if (a->mUnk_00 != 0) {
        PlaceFollowEffectBySerial(a->mUnk_00->mUnk_58_p, a, b);
    }
}

void func_0206eb40(void *a, Vec3 *b) {
    Unk0206a318C *c = (Unk0206a318C *) a;
    func_0206ee78(c, b);
    if (c->mUnk_00 != 0) {
        SetEffectOffsetBySerial(c->mUnk_00->mUnk_58_p, c, b);
    }
}
