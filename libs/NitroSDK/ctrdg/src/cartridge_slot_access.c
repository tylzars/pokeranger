#include "cartridge_slot_access.h"

void CTRDGi_SendtoPxi(u32 a);
void OS_Terminate(void);
s32 OS_GetLockID(void);
void CpuSet(void *a, void *b, u32 c);

u16 CTRDGi_Work[2];

void CTRDG_TerminateForPulledOut(void) {
    CTRDGi_SendtoPxi(2);
    OS_Terminate();
}

void CTRDGi_InitCommon(void) {
    u32 z;

    z = 0;
    CpuSet(&z, CTRDGi_Work, 0x05000001);
    CTRDGi_Work[1] = OS_GetLockID();
}
