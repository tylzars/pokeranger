#include "main/code_0206f9dc.h"
#include "main/code_020346f0.h"
#include "main/code_020a5c54.h"

#pragma thumb on

s32 PlayEffectSound(void *queue, s32 soundId) {
    if (func_020a5c54(data_020f4fb8) != 0) {
        return func_020a5d28(data_020f4fb8, soundId);
    }
    return 0;
}
