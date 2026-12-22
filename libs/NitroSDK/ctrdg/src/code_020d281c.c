#include "code_020d281c.h"
#include "cartridge_slot_access.h"

void func_020c80ec(void);

void CTRDGi_CallbackForInitModuleInfo(u32 a, u32 b) {
    if ((b & 0x3f) == 1) {
        CTRDGi_Work[0] = 1;
        return;
    }
    func_020c80ec();
}
