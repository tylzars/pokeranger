#include "main/code_0206e29c.h"
#include "main/code_0206e32c.h"
#include "main/code_0206f9cc.h"
#include "main/code_02065300.h"

#pragma thumb off

void StopActiveEffect(Unk020655e0B *effect) {
    if (effect->mUnk_339_0 != 1) {
        return;
    }
    MarkEffectFinished(effect);
    if (effect->mUnk_32c != 0) {
        func_0206f9cc(data_020f4720, effect->mUnk_32c, 0);
    }
    if (effect->mUnk_358 != NULL) {
        func_0206f0a8(data_020f4718, effect->mUnk_358);
        effect->mUnk_358 = NULL;
    }
    if (effect->mUnk_302 != 0) {
        if (effect->mUnk_364->mUnk_00 != NULL) {
            func_02065300(effect->mUnk_364->mUnk_00, effect->mUnk_304);
        }
    }
}
