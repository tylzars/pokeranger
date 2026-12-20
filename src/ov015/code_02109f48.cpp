#include "ov015/code_02109f48.h"
#include "ov015/code_0210a524.h"
#include "ov015/code_0210a60c.h"
#include "ov015/code_0210a660.h"
#include "code_020c80ec.h"
#include "wireless_init_and_command_send.h"

void func_ov015_02109f48(WirelessMessage *param_1) {
    if (param_1->mResultCode == 0) {
        if (func_ov015_0210a60c() == 12) {
            WM_Finish();
            func_ov015_0210a61c(12);
            func_ov015_0210a534(1);
        } else {
            func_ov015_0210a61c(1);
        }
    } else {
        func_ov015_0210a664(param_1->mResultCode);
        func_ov015_0210a61c(4);
        func_020c80ec();
    }
}
