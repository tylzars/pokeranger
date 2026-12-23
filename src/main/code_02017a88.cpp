#include "main/code_02017a88.h"
#include "main/code_02017adc.h"
#include "main/code_02017b34.h"
#include "main/code_02007bc4.h"
#include "main/code_0206549c.h"

#pragma thumb on

void Party::AssignMemberIndices() {
    u32 i;
    s32 changed = 0;
    for (i = 0; i < mMemberCount; i++) {
        UnkStruct_02007bc4 *o = GetMemberCharacter(this, i);
        if (o != 0) {
            if (i != o->vfunc_18c()) {
                o->vfunc_190(i);
                changed = 1;
            }
        }
    }
    if (changed != 0) {
        ClampStillFrames(this);
    }
}
