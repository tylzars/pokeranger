#include "code_020c8db8.h"
#include "sound_command_requests.h"

void QueueChannelPan(u32 channelMask, u32 pan) {
    PushCommand_impl(21, channelMask, pan, 0, 0);
}
