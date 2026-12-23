#include "sound_command_alarm_and_bank_data.h"
#include "sound_lock_init_and_command_channel.h"
#include "sound_alarm_callback_table.h"
#include "sound_shared_work_pointer.h"
#include "cache_flush_and_invalidate.h"
#include "interrupt_and_copy_declarations.h"
#include "arm_fifo_messaging.h"
#include "sound_command_requests.h"

void DC_StoreRange(const void *startAddr, u32 nBytes);
void OS_SpinWait(u32 a);

SNDCommand *sFreeListEnd;
static u32 sCurrentTag;
static SNDCommand *sReserveListEnd;
SNDCommand *sReserveList;
SNDCommand *sFreeList;
static u32 sFinishedTag;
static s32 sWaitingCommandListQueue;
static s32 sWaitingCommandListQueueWrite;
static s32 sWaitingCommandListCount;
static SNDCommand *sWaitingCommandListQueueRead[9];
static SNDSharedWork sSharedWork __attribute__((aligned(32)));
static SNDCommand sCommandArray[256];
const s16 gVolumeDecibelTable[128] = {
    -723, -421, -361, -325, -300, -281, -265, -252, -240, -230, -221, -212, -205, -198, -192, -186, -180, -175, -170,
    -165, -161, -156, -152, -148, -145, -141, -138, -134, -131, -128, -125, -122, -120, -117, -114, -112, -110, -107,
    -105, -103, -100, -98, -96, -94, -92, -90, -88, -86, -85, -83, -81, -79, -78, -76, -74, -73, -71, -70, -68, -67,
    -65, -64, -62, -61, -60, -58, -57, -56, -54, -53, -52, -51, -49, -48, -47, -46, -45, -43, -42, -41, -40, -39, -38,
    -37, -36, -35, -34, -33, -32, -31, -30, -29, -28, -27, -26, -25, -24, -23, -23, -22, -21, -20, -19, -18, -17, -17,
    -16, -15, -14, -13, -12, -12, -11, -10, -9, -9, -8, -7, -6, -6, -5, -4, -3, -3, -2, -1, -1, 0,
};

static const u8 VolumeTable[724] = {
    0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x03, 0x03, 0x03,
    0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03,
    0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04,
    0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04,
    0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05,
    0x05, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06,
    0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x08, 0x08, 0x08, 0x08,
    0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x09, 0x09, 0x09, 0x09, 0x09, 0x09, 0x09, 0x09, 0x09,
    0x09, 0x0a, 0x0a, 0x0a, 0x0a, 0x0a, 0x0a, 0x0a, 0x0a, 0x0b, 0x0b, 0x0b, 0x0b, 0x0b, 0x0b, 0x0b,
    0x0b, 0x0c, 0x0c, 0x0c, 0x0c, 0x0c, 0x0c, 0x0c, 0x0c, 0x0d, 0x0d, 0x0d, 0x0d, 0x0d, 0x0d, 0x0e,
    0x0e, 0x0e, 0x0e, 0x0e, 0x0e, 0x0e, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x10, 0x10, 0x10, 0x10, 0x10,
    0x10, 0x11, 0x11, 0x11, 0x11, 0x11, 0x12, 0x12, 0x12, 0x12, 0x12, 0x13, 0x13, 0x13, 0x13, 0x14,
    0x14, 0x14, 0x14, 0x14, 0x15, 0x15, 0x15, 0x15, 0x16, 0x16, 0x16, 0x16, 0x17, 0x17, 0x17, 0x18,
    0x18, 0x18, 0x18, 0x19, 0x19, 0x19, 0x19, 0x1a, 0x1a, 0x1a, 0x1b, 0x1b, 0x1b, 0x1c, 0x1c, 0x1c,
    0x1d, 0x1d, 0x1d, 0x1e, 0x1e, 0x1e, 0x1f, 0x1f, 0x1f, 0x20, 0x20, 0x20, 0x21, 0x21, 0x22, 0x22,
    0x22, 0x23, 0x23, 0x24, 0x24, 0x24, 0x25, 0x25, 0x26, 0x26, 0x27, 0x27, 0x27, 0x28, 0x28, 0x29,
    0x29, 0x2a, 0x2a, 0x2b, 0x2b, 0x2c, 0x2c, 0x2d, 0x2d, 0x2e, 0x2e, 0x2f, 0x2f, 0x30, 0x31, 0x31,
    0x32, 0x32, 0x33, 0x33, 0x34, 0x35, 0x35, 0x36, 0x36, 0x37, 0x38, 0x38, 0x39, 0x3a, 0x3a, 0x3b,
    0x3c, 0x3c, 0x3d, 0x3e, 0x3f, 0x3f, 0x40, 0x41, 0x42, 0x42, 0x43, 0x44, 0x45, 0x45, 0x46, 0x47,
    0x48, 0x49, 0x4a, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f, 0x50, 0x51, 0x52, 0x52, 0x53, 0x54, 0x55,
    0x56, 0x57, 0x58, 0x59, 0x5a, 0x5b, 0x5d, 0x5e, 0x5f, 0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x67,
    0x68, 0x69, 0x6a, 0x6b, 0x6d, 0x6e, 0x6f, 0x71, 0x72, 0x73, 0x75, 0x76, 0x77, 0x79, 0x7a, 0x7b,
    0x7d, 0x7e, 0x7f, 0x20, 0x21, 0x21, 0x21, 0x22, 0x22, 0x23, 0x23, 0x23, 0x24, 0x24, 0x25, 0x25,
    0x26, 0x26, 0x26, 0x27, 0x27, 0x28, 0x28, 0x29, 0x29, 0x2a, 0x2a, 0x2b, 0x2b, 0x2c, 0x2c, 0x2d,
    0x2d, 0x2e, 0x2e, 0x2f, 0x2f, 0x30, 0x30, 0x31, 0x31, 0x32, 0x33, 0x33, 0x34, 0x34, 0x35, 0x36,
    0x36, 0x37, 0x37, 0x38, 0x39, 0x39, 0x3a, 0x3b, 0x3b, 0x3c, 0x3d, 0x3e, 0x3e, 0x3f, 0x40, 0x40,
    0x41, 0x42, 0x43, 0x43, 0x44, 0x45, 0x46, 0x47, 0x47, 0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4d,
    0x4e, 0x4f, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5a, 0x5b, 0x5c, 0x5d,
    0x5e, 0x5f, 0x60, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x6f, 0x70,
    0x71, 0x73, 0x74, 0x75, 0x77, 0x78, 0x79, 0x7b, 0x7c, 0x7e, 0x7e, 0x40, 0x41, 0x42, 0x43, 0x43,
    0x44, 0x45, 0x46, 0x47, 0x47, 0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4c, 0x4d, 0x4e, 0x4f, 0x50, 0x51,
    0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x5f, 0x60, 0x61,
    0x62, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6b, 0x6c, 0x6d, 0x6e, 0x70, 0x71, 0x72, 0x74, 0x75,
    0x76, 0x78, 0x79, 0x7b, 0x7c, 0x7d, 0x7e, 0x40, 0x41, 0x42, 0x42, 0x43, 0x44, 0x45, 0x46, 0x46,
    0x47, 0x48, 0x49, 0x4a, 0x4b, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55,
    0x56, 0x57, 0x58, 0x59, 0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x5f, 0x60, 0x61, 0x62, 0x63, 0x65, 0x66,
    0x67, 0x68, 0x69, 0x6a, 0x6c, 0x6d, 0x6e, 0x6f, 0x71, 0x72, 0x73, 0x75, 0x76, 0x77, 0x79, 0x7a,
    0x7c, 0x7d, 0x7e, 0x7f};

void SND_AssignWaveArc(SNDBankData *bank, s32 index, SNDWaveArc *waveArc) {
    SNDWaveArc *oldArc;
    SNDWaveArcLink *cur;
    SNDWaveArcLink *link;
    SNDWaveArcLink *top;
    SNDWaveArcLink *next;

    LockSoundMutex();
    oldArc = bank->mWaveArcLink[index].mWaveArc;
    if (oldArc != 0) {
        if (waveArc == oldArc) {
            UnlockSoundMutex();
            return;
        }
        cur = oldArc->mTopLink;
        link = &bank->mWaveArcLink[index];
        if (link == cur) {
            oldArc->mTopLink = bank->mWaveArcLink[index].mNext;
            DC_StoreRange(bank->mWaveArcLink[index].mWaveArc, 0x3c);
        } else {
            while (cur != 0) {
                next = cur->mNext;
                if (link == next) {
                    break;
                }
                cur = next;
            }
            cur->mNext = bank->mWaveArcLink[index].mNext;
            DC_StoreRange(cur, 8);
        }
    }
    top = waveArc->mTopLink;
    waveArc->mTopLink = &bank->mWaveArcLink[index];
    bank->mWaveArcLink[index].mNext = top;
    bank->mWaveArcLink[index].mWaveArc = waveArc;
    UnlockSoundMutex();
    DC_StoreRange(bank, 0x3c);
    DC_StoreRange(waveArc, 0x3c);
}

// Takes each of the four entries of bank out of the list of the wave archive it is in.
void SND_DestroyBank(SNDBankData *bank) {
    s32 linkIndex;
    SNDWaveArc *waveArchive;
    SNDWaveArcLink *cur;
    SNDWaveArcLink *link;
    SNDWaveArcLink *next;

    LockSoundMutex();
    link = &bank->mWaveArcLink[0];
    for (linkIndex = 0; linkIndex < 4; linkIndex++) {
        waveArchive = bank->mWaveArcLink[linkIndex].mWaveArc;
        if (waveArchive != 0) {
            cur = waveArchive->mTopLink;
            if (link == cur) {
                waveArchive->mTopLink = bank->mWaveArcLink[linkIndex].mNext;
                DC_StoreRange(waveArchive, 0x3c);
            } else {
                while (cur != 0) {
                    next = cur->mNext;
                    if (link == next) {
                        break;
                    }
                    cur = next;
                }
                cur->mNext = bank->mWaveArcLink[linkIndex].mNext;
                DC_StoreRange(cur, 8);
            }
        }
        link++;
    }
    UnlockSoundMutex();
}

// Clears every entry in the list of waveArc.
void SND_DestroyWaveArc(SNDWaveArc *waveArc) {
    SNDWaveArcLink *cur;
    SNDWaveArcLink *next;

    LockSoundMutex();
    cur = waveArc->mTopLink;
    if (cur != 0) {
        do {
            next = cur->mNext;
            cur->mWaveArc = 0;
            cur->mNext = 0;
            DC_StoreRange(cur, 8);
            cur = next;
        } while (next != 0);
    }
    UnlockSoundMutex();
}

// Sets pos to the start of the instrument entries.
void SND_GetFirstInstDataPos(SNDInstPos *pos) {
    SNDInstPos first;

    first.mPrgNo = 0;
    first.mIndex = 0;
    *pos = first;
}

// Copies the instrument entry at pos into inst and moves pos on; returns 0 when there are no more.
u32 SND_GetNextInstData(SNDBankData *bank, SNDInstData *inst, SNDInstPos *pos) {
    u32 entry;
    InstSimple *simple;
    InstDrumSet *drumTable;
    InstKeySplit *keyTable;

    while (pos->mPrgNo < bank->mInstCount) {
        entry = bank->mInstOffset[pos->mPrgNo];
        inst->mType = entry;
        switch (inst->mType) {
            case INSTRUMENT_KIND_SIMPLE_FIRST:
            case INSTRUMENT_KIND_SIMPLE_SECOND:
            case INSTRUMENT_KIND_SIMPLE_THIRD:
            case INSTRUMENT_KIND_SIMPLE_FOURTH:
            case INSTRUMENT_KIND_SIMPLE_FIFTH:
                simple = PTR_AT(InstSimple, bank, (entry >> 8));
                inst->mWave = simple->mWave;
                inst->mKeyAndEnvelope = simple->mKeyAndEnvelope;
                inst->mReleaseAndPan = simple->mReleaseAndPan;
                pos->mPrgNo++;
                return 1;
            case INSTRUMENT_KIND_DRUM_SET:
                drumTable = PTR_AT(InstDrumSet, bank, (entry >> 8));
                while (pos->mIndex < drumTable->mMax - drumTable->mMin + 1) {
                    *inst = drumTable->mInstOffset[pos->mIndex];
                    pos->mIndex++;
                    return 1;
                }
                break;
            case INSTRUMENT_KIND_KEY_SPLIT:
                keyTable = PTR_AT(InstKeySplit, bank, (entry >> 8));
                while (pos->mIndex < KEY_SPLIT_ARRAY_LENGTH) {
                    if (keyTable->mKey[pos->mIndex] == 0) {
                        break;
                    }
                    *inst = keyTable->mInstOffset[pos->mIndex];
                    pos->mIndex++;
                    return 1;
                }
                break;
        }
        pos->mPrgNo++;
        pos->mIndex = 0;
    }
    return 0;
}

// Returns the number of wave data entries of waveArc.
u32 SND_GetWaveDataCount(SNDWaveArc *waveArc) {
    return waveArc->mWaveCount;
}

void SND_SetWaveDataAddress(SNDWaveArc *waveArc, u32 index, void *address) {
    LockSoundMutex();
    waveArc->mWaveOffset[index] = (u32) address;
    DC_StoreRange(&waveArc->mWaveOffset[index], 4);
    UnlockSoundMutex();
}

void *SND_GetWaveDataAddress(SNDWaveArc *waveArc, u32 index) {
    u32 entry;
    u8 *address;

    LockSoundMutex();
    entry = waveArc->mWaveOffset[index];
    if (entry != 0) {
        address = (u8 *) entry;
        if (entry < 0x2000000) {
            address = (u8 *) waveArc + entry;
        }
    } else {
        address = 0;
    }
    UnlockSoundMutex();
    return address;
}

u16 SND_CalcChannelVolume(s32 dB) {
    u32 volume;
    u32 shift;

    if (dB < -723) {
        dB = -723;
    } else if (dB > 0) {
        dB = 0;
    }
    volume = VolumeTable[dB + 723];
    if (dB < -240) {
        shift = 3;
    } else if (dB < -120) {
        shift = 2;
    } else if (dB < -60) {
        shift = 1;
    } else {
        shift = 0;
    }
    return volume | (shift << 8);
}

u32 SND_GetPlayerStatus(void) {
    DC_InvalidateRange(&SNDi_SharedWork->mPlayerStatus, 4);
    return SNDi_SharedWork->mPlayerStatus;
}

u32 SNDi_GetFinishedCommandTag(void) {
    DC_InvalidateRange(SNDi_SharedWork, 4);
    return SNDi_SharedWork->mFinishCommandTag;
}

// Clears the status words, the tick counters and sets every variable to -1, then writes the area back to memory.
void SNDi_InitSharedWork(SNDSharedWork *work) {
    s32 playerNo;
    s32 variableNo;

    work->mPlayerStatus = 0;
    work->mChannelStatus = 0;
    work->mCaptureStatus = 0;
    work->mFinishCommandTag = 0;
    for (playerNo = 0; playerNo < 16; playerNo++) {
        work->mPlayer[playerNo].mTickCounter = 0;
        for (variableNo = 0; variableNo < 16; variableNo++) {
            work->mPlayer[playerNo].mVariable[variableNo] = -1;
        }
    }
    for (variableNo = 0; variableNo < 16; variableNo++) {
        work->mGlobalVariable[variableNo] = -1;
    }
    DC_FlushRange(work, 0x280);
}

// Clears the handler, argument and id of each of the 8 alarm table entries.
void SND_AlarmInit(void) {
    s32 alarmNo;

    for (alarmNo = 0; alarmNo < 8; alarmNo++) {
        sCallbackTable[alarmNo].mFunc = 0;
        sCallbackTable[alarmNo].mArg = 0;
        sCallbackTable[alarmNo].mId = 0;
    }
}

// Raises the id byte of alarm table entry alarmNo and returns it.
u32 SNDi_IncAlarmId(u32 alarmNo) {
    AlarmCallbackInfo *info;
    u32 id;

    info = &sCallbackTable[alarmNo];
    id = info->mId + 1;
    info->mId = id;
    return id;
}

// Stores handler and arg in the alarm table entry for alarmNo and returns the id byte of that entry after raising it.
u8 SNDi_SetAlarmHandler(int alarmNo, SNDAlarmHandler handler, void *arg) {
    AlarmCallbackInfo *info;

    info = &sCallbackTable[alarmNo];
    info->mFunc = handler;
    info->mArg = arg;
    info->mId++;
    return info->mId;
}

// Calls the handler of the alarm in the low byte of alarmNo when the id byte in the next byte is still the entry's id.
void SNDi_CallAlarmHandler(int alarmNo) {
    AlarmCallbackInfo *info;

    info = &sCallbackTable[alarmNo & 0xff];
    if (((alarmNo >> 8) & 0xff) != info->mId) {
        return;
    }
    if (info->mFunc == 0) {
        return;
    }
    info->mFunc(info->mArg);
}

void SND_CommandInit(void) {
    SNDCommand *command;
    s32 i;

    InitPXI();
    sFreeList = sCommandArray;
    for (i = 0; i < 255; i++) {
        sCommandArray[i].mNext = &sCommandArray[i + 1];
    }
    sCommandArray[255].mNext = 0;
    sFreeListEnd = &sCommandArray[255];
    sReserveList = 0;
    sReserveListEnd = 0;
    sWaitingCommandListCount = 0;
    sWaitingCommandListQueue = 0;
    sWaitingCommandListQueueWrite = 0;
    sCurrentTag = 1;
    sFinishedTag = 0;
    SNDi_SharedWork = &sSharedWork;
    SNDi_InitSharedWork(&sSharedWork);
    command = SND_AllocCommand(1);
    if (command == 0) {
        return;
    }
    command->mId = 29;
    command->mArg[0] = (u32) SNDi_SharedWork;
    SND_PushCommand(command);
    SND_FlushCommand(1);
}

SNDCommand *SND_RecvCommandReply(u32 flags) {
    u32 enabled = OS_DisableInterrupts();
    SNDCommand *head;
    SNDCommand *tail;
    s32 i;
    if (flags & 1) {
        if (sFinishedTag == SNDi_GetFinishedCommandTag()) {
            do {
                OS_RestoreInterrupts(enabled);
                OS_SpinWait(100);
                enabled = OS_DisableInterrupts();
            } while (sFinishedTag == SNDi_GetFinishedCommandTag());
        }
    } else {
        if (sFinishedTag == SNDi_GetFinishedCommandTag()) {
            OS_RestoreInterrupts(enabled);
            return 0;
        }
    }
    i = sWaitingCommandListQueue;
    head = sWaitingCommandListQueueRead[i];
    sWaitingCommandListQueue = i + 1;
    if (i + 1 > 8) {
        sWaitingCommandListQueue = 0;
    }
    tail = head;
    if (head->mNext != 0) {
        do {
            tail = tail->mNext;
        } while (tail->mNext != 0);
    }
    if (sFreeListEnd != 0) {
        sFreeListEnd->mNext = head;
    } else {
        sFreeList = head;
    }
    sFreeListEnd = tail;
    sWaitingCommandListCount = sWaitingCommandListCount - 1;
    sFinishedTag = sFinishedTag + 1;
    OS_RestoreInterrupts(enabled);
    return head;
}

// Returns a record from the free list. When there is none and flags bit 0 is set, it flushes or collects replies until
// one is free; without the bit it returns 0.
SNDCommand *SND_AllocCommand(u32 flags) {
    SNDCommand *allocated;

    if (IsCommandAvailable() == 0) {
        return 0;
    }
    allocated = AllocCommand();
    if (allocated != 0) {
        return allocated;
    }
    if ((flags & 1) == 0) {
        return 0;
    }
    if (SND_CountWaitingCommand() > 0) {
        while (SND_RecvCommandReply(0) != 0) {
        }
        allocated = AllocCommand();
        if (allocated != 0) {
            return allocated;
        }
    } else {
        SND_FlushCommand(1);
    }
    RequestCommandProc();
    do {
        SND_RecvCommandReply(1);
        allocated = AllocCommand();
    } while (allocated == 0);
    return allocated;
}

void SND_PushCommand(SNDCommand *command) {
    u32 enabled = OS_DisableInterrupts();

    if (sReserveListEnd == 0) {
        sReserveListEnd = command;
        sReserveList = command;
    } else {
        sReserveListEnd->mNext = command;
        sReserveListEnd = command;
    }
    command->mNext = 0;
    OS_RestoreInterrupts(enabled);
}

u32 SND_FlushCommand(u32 flags) {
    u32 enabled = OS_DisableInterrupts();
    if (sReserveList == 0) {
        OS_RestoreInterrupts(enabled);
        return 1;
    }
    if (sWaitingCommandListCount >= 8) {
        if (!(flags & 1)) {
            OS_RestoreInterrupts(enabled);
            return 0;
        }
        do {
            SND_RecvCommandReply(1);
        } while (sWaitingCommandListCount >= 8);
    }
    DC_FlushRange(sCommandArray, 0x1800);
    if (PXI_SendWordByFifo(7, (u32) sReserveList, 0) < 0) {
        if (!(flags & 1)) {
            OS_RestoreInterrupts(enabled);
            return 0;
        }
        if (PXI_SendWordByFifo(7, (u32) sReserveList, 0) < 0) {
            do {
                OS_RestoreInterrupts(enabled);
                OS_SpinWait(100);
                enabled = OS_DisableInterrupts();
            } while (PXI_SendWordByFifo(7, (u32) sReserveList, 0) < 0);
        }
    }
    if (flags & 2) {
        RequestCommandProc();
    }
    sWaitingCommandListQueueRead[sWaitingCommandListQueueWrite] = sReserveList;
    sWaitingCommandListQueueWrite++;
    if (sWaitingCommandListQueueWrite > 8) {
        sWaitingCommandListQueueWrite = 0;
    }
    sReserveList = 0;
    sReserveListEnd = 0;
    sWaitingCommandListCount++;
    sCurrentTag++;
    OS_RestoreInterrupts(enabled);
    return 1;
}

// Returns once the other processor has finished the commands up to tag.
void SND_WaitForCommandProc(u32 tag) {
    if (SND_IsFinishedCommandTag(tag) != 0) {
        return;
    }
    while (SND_RecvCommandReply(0) != 0) {
    }
    if (SND_IsFinishedCommandTag(tag) != 0) {
        return;
    }
    RequestCommandProc();
    if (SND_IsFinishedCommandTag(tag) != 0) {
        return;
    }
    do {
        SND_RecvCommandReply(1);
    } while (SND_IsFinishedCommandTag(tag) == 0);
}

s32 SND_GetCurrentCommandTag(void) {
    u32 tag;
    u32 enabled = OS_DisableInterrupts();

    if (sReserveList == 0) {
        tag = sFinishedTag;
    } else {
        tag = sCurrentTag;
    }
    OS_RestoreInterrupts(enabled);
    return tag;
}

u32 SND_IsFinishedCommandTag(u32 tag) {
    u32 isFinished;
    u32 enabled = OS_DisableInterrupts();
    u32 finishedTag = sFinishedTag;

    if (tag > finishedTag) {
        if ((tag - finishedTag) < 0x80000000) {
            isFinished = 0;
        } else {
            isFinished = 1;
        }
    } else {
        isFinished = (finishedTag - tag) < 0x80000000;
    }
    OS_RestoreInterrupts(enabled);
    return isFinished;
}

s32 CountFreeCommand(void) {
    u32 enabled = OS_DisableInterrupts();
    s32 count = 0;
    SNDCommand *command;

    for (command = sFreeList; command != 0; command = command->mNext) {
        count++;
    }
    OS_RestoreInterrupts(enabled);
    return count;
}

s32 CountReservedCommand(void) {
    u32 enabled = OS_DisableInterrupts();
    s32 count = 0;
    SNDCommand *command;

    for (command = sReserveList; command != 0; command = command->mNext) {
        count++;
    }
    OS_RestoreInterrupts(enabled);
    return count;
}
