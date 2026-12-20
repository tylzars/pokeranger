#include "code_020d27bc.h"

extern s32 (*data_020f9d6c)(void);
void func_020c80ec(void);

void func_020d27bc(u32 a, u32 b) {
    s32 r;

    if ((b & 0x3f) == 17) {
        r = 0;
        if (data_020f9d6c != 0) {
            r = data_020f9d6c();
        }
        if (r != 0) {
            CTRDG_TerminateForPulledOut();
        }
    } else {
        func_020c80ec();
    }
}
