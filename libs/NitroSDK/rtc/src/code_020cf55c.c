#include "code_020cf55c.h"
#include "code_020cf4f8.h"

void func_020cf79c(u32 a, u32 b);
void func_020cf840(u32 a, u32 b);

void func_020cf57c(u32 a) {
    func_020cf840(a, 2);
}

void func_020cf56c(u32 a) {
    func_020cf79c(a, 2);
}

BOOL func_020cf55c(void) {
    return RtcSendPxiCommand(0x10);
}
