#include "main/code_02040d7c.h"
#include "main/code_02044934.h"
#include "main/code_02040018.h"
#include "main/code_0205683c.h"

Vec3 GetFocusPosition(UnkStruct_020346f0 *object) {
    Vec3 position;
    if (object->mKind == 0) {
        position = *GetPlayerPosition();
    } else {
        position = GetMapOrigin(&object->mUnk_2f8);
        position.x = position.x + 0x10000;
        position.z = position.z + 0xc000;
    }
    return position;
}
