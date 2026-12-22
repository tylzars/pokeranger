#include "main/code_02040d7c.h"
#include "main/code_02044934.h"
#include "main/code_02040018.h"
#include "main/code_0205683c.h"

struct Unk02040d7cA {
    Vec3 mUnk_00;
};

void GetFocusPosition(Vec3 *out, UnkStruct_020346f0 *object) {
    Vec3 position;
    if (object->mKind == 0) {
        position = *func_02044934();
    } else {
        position = func_0205683c(&object->mUnk_2f8);
        position.x = position.x + 0x10000;
        position.z = position.z + 0xc000;
    }
    *(Unk02040d7cA *) out = *(Unk02040d7cA *) &position;
}
