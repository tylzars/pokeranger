#include "code_020d281c.h"

void func_020c80ec(void);
extern u16 CTRDGi_Work[2];

void CTRDGi_CallbackForInitModuleInfo(s32 a, u32 b, s32 c) {
    if ((b & 0x3f) == 1) {
        CTRDGi_Work[0] = 1;
        return;
    }
    func_020c80ec();
}
