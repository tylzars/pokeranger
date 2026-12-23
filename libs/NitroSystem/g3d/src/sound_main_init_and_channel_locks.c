#include "sound_main_init_and_channel_locks.h"
#include "code_020bca1c.h"
#include "sound_command_requests.h"
#include "code_020c929c.h"
#include "linked_list_ops.h"
#include "code_020c1348.h"
#include "code_020be44c.h"
#include "code_020be83c.h"

// Locks the channels in channels unless one of them is already locked.
BOOL NNS_SndLockChannel(u32 channels) {
    if (channels == 0) {
        return TRUE;
    }
    if (channels & sChannelLock) {
        return FALSE;
    }
    SND_LockChannel(channels, 0);
    sChannelLock |= channels;
    return TRUE;
}

// Unlocks the channels in channels.
void NNS_SndUnlockChannel(u32 channels) {
    if (channels == 0) {
        return;
    }
    SND_UnlockChannel(channels, 0);
    sChannelLock &= ~channels;
}

u32 sChannelLock;
static u32 sCaptureLock;

static u32 sAlarmLock;

void NNS_SndUnlockCapture(u32 captures) {
    sCaptureLock &= ~captures;
}

s32 NNS_SndAllocAlarm(void) {
    s32 i;
    u32 alarmBit;

    alarmBit = 1;
    for (i = 0; i < 8; i++) {
        if (!(sAlarmLock & alarmBit)) {
            sAlarmLock |= alarmBit;
            return i;
        }
        alarmBit <<= 1;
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
