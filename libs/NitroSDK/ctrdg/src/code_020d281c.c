#include "code_020d281c.h"
#include "cartridge_slot_access.h"

void OS_Terminate(void);

void CTRDGi_CallbackForInitModuleInfo(u32 a, u32 b) {
    if ((b & 0x3f) == 1) {
        CTRDGi_Work[0] = 1;
        return;
    }
    OS_Terminate();
}
