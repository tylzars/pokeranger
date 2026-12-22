#include "main/code_020b20b0.h"
#include "main/code_020b2658.h"
#include "main/code_020b2690.h"
#include "main/code_02000b88.h"

#pragma thumb off

void operator delete(void *a) {
    func_020b2658(data_020f1864, (u32) a);
}

void func_020b20b0(void *a) {
    func_020b2658(data_020f1864, (u32) a);
}
