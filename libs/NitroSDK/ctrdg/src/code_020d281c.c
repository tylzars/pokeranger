#include "code_020d281c.h"

void func_020c80ec(void);
extern u16 CTRDGi_Work[2];

void CTRDGi_CallbackForInitModuleInfo(u32 a, u32 b) {
    if ((b & 0x3f) == 1) {
        CTRDGi_Work[0] = 1;
        return;
    }
    func_020c80ec();
}
