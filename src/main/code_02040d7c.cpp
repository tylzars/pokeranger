#include "main/code_02040d7c.h"
#include "main/code_02044934.h"
#include "main/code_02040018.h"

struct Unk02040d7cA {
    Vec3 mUnk_00;
};

void GetFocusPosition(Vec3 *o, UnkStruct_020346f0 *a) {
    Vec3 b;
    if (a->mUnk_4a0 == 0) {
        b = *func_02044934();
    } else {
        b = func_0205683c(&a->mUnk_2f8);
        b.x = b.x + 0x10000;
        b.z = b.z + 0xc000;
    }
    *(Unk02040d7cA *) o = *(Unk02040d7cA *) &b;
}
