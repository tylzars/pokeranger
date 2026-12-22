#include "main/code_020d5614.h"
#include "sound_archive_load.h"
#include "code_020c615c.h"
#include "code_020c6258.h"
#include "code_020d2b04.h"

#pragma thumb off
#pragma optimize_for_size off

static SignalHandler gSignalHandlers[SIGNAL_MAX];

s32 func_020d5614(s32 signalNo) {
    SignalHandler handler;

    if (signalNo < 1 || signalNo > SIGNAL_MAX) {
        return -1;
    }
    if (func_020c6d70(data_020fa040) == 0) {
        data_020f9f50.mUnk_1c = data_020f699c.mUnk_04B->mId;
        data_020f9f74.mUnk_1c = 1;
    } else if (data_020f9f50.mUnk_1c == data_020f699c.mUnk_04B->mId) {
        data_020f9f74.mUnk_1c++;
    } else {
        func_020c6ea4(data_020fa040);
        data_020f9f50.mUnk_1c = data_020f699c.mUnk_04B->mId;
        data_020f9f74.mUnk_1c = 1;
    }
    handler = gSignalHandlers[signalNo - 1];
    if (handler != SIGNAL_HANDLER_IGNORE) {
        gSignalHandlers[signalNo - 1] = NULL;
    }
    if (--data_020f9f74.mUnk_1c == 0) {
        func_020c6e34(data_020fa040);
    }
    if (handler == SIGNAL_HANDLER_IGNORE || (handler == NULL && signalNo == SIGNAL_ABORT)) {
        return 0;
    }
    if (handler == NULL) {
        func_020d2c34(0);
    }
    handler(signalNo);
    return 0;
}
