#include "cartridge_slot_access.h"

void CTRDGi_SendtoPxi(u32 a);
void func_020c80ec(void);
s32 OS_GetLockID(void);
void CpuSet(void *a, void *b, u32 c);
extern u16 CTRDGi_Work[2];

void CTRDG_TerminateForPulledOut(void) {
    CTRDGi_SendtoPxi(2);
    func_020c80ec();
}

void CTRDGi_InitCommon(void) {
    u32 z;

    z = 0;
    CpuSet(&z, CTRDGi_Work, 0x05000001);
    CTRDGi_Work[1] = OS_GetLockID();
}
