#include "code_020cf54c.h"
#include "code_020cf4f8.h"

// Sends the command that reads the date word.
BOOL RTCi_ReadRawDateAsync(void) {
    return RtcSendPxiCommand(0x11);
}
