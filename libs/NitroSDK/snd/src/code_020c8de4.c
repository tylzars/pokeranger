#include "code_020c8de4.h"

void PushCommand_impl(u32 id, u32 firstArg, u32 secondArg, u32 thirdArg, u32 fourthArg);
void SNDi_SetPlayerParam(int playerNo, u32 offset, u32 data, int size);
void SNDi_SetTrackParam(int playerNo, u32 trackBitMask, u32 offset, u32 data, int size);
u32 SNDi_IncAlarmId(u32 alarmNo);
u8 SNDi_SetAlarmHandler(int alarmNo, SNDAlarmHandler handler, void *arg);

// Stops the sequence on the player.
void SND_StopSeq(int playerNo) {
    PushCommand_impl(1, playerNo, 0, 0, 0);
}

// Loads a sequence into the player without starting it.
void SND_PrepareSeq(int playerNo, const void *base, u32 offset, const void *bank) {
    PushCommand_impl(2, playerNo, (u32) base, offset, (u32) bank);
}

// Starts the sequence that SND_PrepareSeq loaded into the player.
void SND_StartPreparedSeq(int playerNo) {
    PushCommand_impl(3, playerNo, 0, 0, 0);
}

// Sets the volume of the player (a 2-byte value at offset 6 of its record).
void SND_SetPlayerVolume(int playerNo, int volume) {
    SNDi_SetPlayerParam(playerNo, 6, volume, 2);
}

// Sets the channel priority of the player (a 1-byte value at offset 4 of its record).
void SND_SetPlayerChannelPriority(int playerNo, int prio) {
    SNDi_SetPlayerParam(playerNo, 4, prio, 1);
}

// Sets the pitch of the tracks in trackBitMask (a 2-byte value at offset 0xc).
void SND_SetTrackPitch(int playerNo, u32 trackBitMask, int pitch) {
    SNDi_SetTrackParam(playerNo, trackBitMask, 0xc, pitch, 2);
}

// Sets the pan of the tracks in trackBitMask (a 1-byte value at offset 9).
void SND_SetTrackPan(int playerNo, u32 trackBitMask, int pan) {
    SNDi_SetTrackParam(playerNo, trackBitMask, 9, pan, 1);
}

// Sets which channels the tracks in trackBitMask may use.
void SND_SetTrackAllocatableChannel(int playerNo, u32 trackBitMask, u32 chBitMask) {
    PushCommand_impl(9, playerNo, trackBitMask, chBitMask, 0);
}

// Starts the channels, captures and alarms in the three bit masks together.
void SND_StartTimer(u32 chBitMask, u32 capBitMask, u32 alarmBitMask, u32 flags) {
    PushCommand_impl(0xc, chBitMask, capBitMask, alarmBitMask, flags);
}

// Counts up the id of each alarm in alarmBitMask, then stops the channels, captures and alarms in the three bit masks.
void SND_StopTimer(u32 chBitMask, u32 capBitMask, u32 alarmBitMask, u32 flags) {
    int alarmNo;
    u32 mask;

    mask = alarmBitMask;
    for (alarmNo = 0; alarmNo < 8 && mask != 0; alarmNo++, mask >>= 1) {
        if (mask & 1) {
            SNDi_IncAlarmId(alarmNo);
        }
    }
    PushCommand_impl(0xd, chBitMask, capBitMask, alarmBitMask, flags);
}

// Stores handler and arg for the alarm and sends its timing; the alarm id byte that SNDi_SetAlarmHandler returns goes
// with it.
void SND_SetupAlarm(int alarmNo, u32 tick, u32 period, SNDAlarmHandler handler, void *arg) {
    u32 id;

    id = SNDi_SetAlarmHandler(alarmNo, handler, arg);
    PushCommand_impl(0x12, alarmNo, tick, period, id);
}

// Locks the channels in chBitMask.
void SND_LockChannel(u32 chBitMask, u32 flags) {
    PushCommand_impl(0x1a, chBitMask, flags, 0, 0);
}

// Unlocks the channels in chBitMask.
void SND_UnlockChannel(u32 chBitMask, u32 flags) {
    PushCommand_impl(0x1b, chBitMask, flags, 0, 0);
}

// Sets the volume and data shift of the channels in chBitMask.
void SND_SetChannelVolume(u32 chBitMask, int volume, int shift) {
    PushCommand_impl(0x14, chBitMask, volume, shift, 0);
}
