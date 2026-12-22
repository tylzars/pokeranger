#include "main/code_020295fc.h"
#include "main/code_02029640.h"
#include "main/code_0202a360.h"
#include "main/code_0202a460.h"
#include "main/code_02095b14.h"
#include "main/code_02095d48.h"

#pragma thumb off

Obj::~Obj() {
    func_02029640(this);
    if ((mUnk_28 & 0x10) != 0) {
        if (func_0202a3a8(this) == 0) {
            if (mUnk_20 != 0) {
                func_02095d20((Unk02095d20 *) mUnk_20);
            }
        }
        if (func_0202a360(this) == 0) {
            if (mUnk_24 != 0) {
                func_020961bc((Unk020961bc *) mUnk_24);
            }
        }
    } else {
        if (mUnk_24 != 0) {
            if (mUnk_24 != 0) {
                func_020961bc((Unk020961bc *) mUnk_24);
            }
        }
        if (mUnk_20 != 0) {
            if (mUnk_20 != 0) {
                func_02095d20((Unk02095d20 *) mUnk_20);
            }
        }
    }
    func_0202a938(this);
}

#pragma thumb on
