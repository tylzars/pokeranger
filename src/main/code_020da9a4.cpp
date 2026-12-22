#include "main/code_020da9a4.h"
#include "main/code_020aef18.h"
#include "main/code_020b20b0.h"
#include "main/code_020daa78.h"
#include "code_020d2b04.h"

#pragma thumb off
#pragma optimize_for_size off

extern "C" void __cxa_vec_delete(void *a, u32 b, u32 c, void (*d)(void *)) {
    if (a == 0) {
        return;
    }
    if (d != 0) {
        func_020daa78(a, ((u32 *) a)[-1], b, d);
    }
    func_020b20b0((u8 *) a - c);
}

void func_020da9c4(void) {
    func_020d2c84();
}

void func_020da9a4(void) {
    data_020f15b8();
}

void (*data_020f15b8)(void) = func_020da9c4;
