#include "main/code_02097ef0.h"
#include "main/code_020b20b0.h"

#pragma thumb on

MessageBitmap::~MessageBitmap() {
    if ((mUnk_04 & 1) != 0) {
        func_020b20b0(mUnk_0c);
    }
}
