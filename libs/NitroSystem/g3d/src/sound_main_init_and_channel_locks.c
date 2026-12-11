#include "sound_main_init_and_channel_locks.h"

extern u32 sCaptureLock;
extern u32 sAlarmLock;
extern u32 sChannelLock;

void NNS_SndUnlockCapture(u32 captures) {
    sCaptureLock &= ~captures;
}

s32 NNS_SndAllocAlarm(void) {
    s32 i;
    u32 m;

    m = 1;
    for (i = 0; i < 8; i++) {
        if (!(sAlarmLock & m)) {
            sAlarmLock |= m;
            return i;
        }
        m <<= 1;
    }
    return -1;
}

void NNS_SndFreeAlarm(s32 alarm) {
    sAlarmLock &= ~(1 << alarm);
}

void NNSi_SndInitResourceMgr(void) {
    sChannelLock = 0;
    sCaptureLock = 0;
    sAlarmLock = 0;
}
