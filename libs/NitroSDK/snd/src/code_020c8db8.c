#include "code_020c8db8.h"
#include "sound_command_requests.h"

void QueueChannelPan(u32 a, u32 b) {
    PushCommand_impl(21, a, b, 0, 0);
}
