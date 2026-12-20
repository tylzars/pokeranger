#include "main/code_0201d5c4.h"
#include "main/code_0201d0dc.h"
#include "main/code_0201d678.h"
#include "main/code_0201d528.h"
#include "main/code_020b20e8.h"
#include "main/code_0201d4e4.h"

#pragma thumb off

UnkStruct_0201d69c::~UnkStruct_0201d69c() {
    func_0201d678(this);
}

void func_0201d5e0(UnkStruct_0201d69c &a, int b) {
    func_0201d528(&a, 0);
    a.mUnk_06 = b;
    func_0201d528(&a, 1);
}

void func_0201d5c4(UnkStruct_0201d69c *a) {
    func_0201d248(data_020f18c4, a);
}
