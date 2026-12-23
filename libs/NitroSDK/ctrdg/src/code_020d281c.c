#include "code_020d281c.h"
#include "cartridge_slot_access.h"
#include "code_020c80ec.h"

void CTRDGi_CallbackForInitModuleInfo(u32 tag, u32 data) {
    if ((data & 0x3f) == 1) {
        CTRDGi_Work[0] = 1;
        return;
    }
    OS_Terminate();
}
