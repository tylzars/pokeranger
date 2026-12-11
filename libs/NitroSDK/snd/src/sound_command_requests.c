#include "sound_command_requests.h"

void SND_PushCommand(SNDCommand *command);
SNDCommand *SND_AllocCommand(u32 flags);

// Sets up channel chNo to play PCM wave data; the settings are packed into the last three words.
void SND_SetupChannelPcm(int chNo, int format, const void *dataaddr, int loop, int loopStart, int loopLen, u32 volume,
                         int shift, int timer, int pan) {
    PushCommand_impl(0xe, chNo | (timer << 16), (u32) dataaddr, (volume << 24) | (shift << 22) | loopLen,
                     (loop << 26) | (format << 24) | (pan << 16) | loopStart);
}

// Tells the sound processor that the sequence data from start to end is gone.
void SND_InvalidateSeqData(const void *start, const void *end) {
    PushCommand_impl(0x1e, (u32) start, (u32) end, 0, 0);
}

// Tells the sound processor that the bank data from start to end is gone.
void SND_InvalidateBankData(const void *start, const void *end) {
    PushCommand_impl(0x1f, (u32) start, (u32) end, 0, 0);
}

// Tells the sound processor that the wave data from start to end is gone.
void SND_InvalidateWaveData(const void *start, const void *end) {
    PushCommand_impl(0x20, (u32) start, (u32) end, 0, 0);
}

// Sets the output of the left and right mixer and of channels 1 and 3.
void SND_SetOutputSelector(int left, int right, int channel1, int channel3) {
    PushCommand_impl(0x19, left, right, channel1, channel3);
}

// Sets a size-byte value at offset of the player record.
void SNDi_SetPlayerParam(int playerNo, u32 offset, u32 data, int size) {
    PushCommand_impl(6, playerNo, offset, data, size);
}

// Sets a size-byte value at offset of the record of each track in trackBitMask; the size goes into bits 24 and up of
// the player word.
void SNDi_SetTrackParam(int playerNo, u32 trackBitMask, u32 offset, u32 data, int size) {
    PushCommand_impl(7, playerNo | (size << 24), trackBitMask, offset, data);
}

// Takes a command record, fills in the id and four arguments and queues it.
void PushCommand_impl(u32 id, u32 firstArg, u32 secondArg, u32 thirdArg, u32 fourthArg) {
    SNDCommand *command;

    command = SND_AllocCommand(1);
    if (command == 0) {
        return;
    }
    command->mId = id;
    command->mArg[0] = firstArg;
    command->mArg[1] = secondArg;
    command->mArg[2] = thirdArg;
    command->mArg[3] = fourthArg;
    SND_PushCommand(command);
}
