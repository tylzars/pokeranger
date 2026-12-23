#include "main/code_0203bb40.h"
#include "main/code_0206efd8.h"
#include "main/code_02040018.h"

#pragma thumb on

void Pokemon::PickRecordEffectState(u16 *state) {
    switch (func_020022cc()) {
        case 0xcf:
        case 0xd0:
        case 0xd1:
        case 0xd2:
            if (IsEffectAlive(&mRecordEffect) == 0) {
                if (func_02040288(this) != 0) {
                    *state = 9;
                }
            }
            break;
    }
}
