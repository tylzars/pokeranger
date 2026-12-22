#include "main/code_02029d60.h"
#include "main/code_0202a360.h"
#include "main/code_02095b14.h"
#include "main/code_02095d48.h"

#pragma thumb off

void func_02029de4(Obj *obj) {
    if (obj->mUnk_20 == NULL) {
        return;
    }
    if ((obj->mUnk_28 & 0x10) != 0) {
        if (func_0202a3a8(obj) == 0) {
            if (obj->mUnk_20 != NULL) {
                func_02095d20((Unk02095d20 *) obj->mUnk_20);
            }
        }
        obj->mUnk_20 = NULL;
        if (obj->mUnk_20 == NULL) {
            if (obj->mUnk_24 == NULL) {
                obj->mUnk_28 &= ~0x10;
            }
        }
    } else {
        if (obj->mUnk_20 != NULL) {
            func_02095d20((Unk02095d20 *) obj->mUnk_20);
        }
        obj->mUnk_20 = NULL;
    }
}

void func_02029d60(Obj *obj) {
    if (obj->mUnk_24 == NULL) {
        return;
    }
    if ((obj->mUnk_28 & 0x10) != 0) {
        if (func_0202a360(obj) == 0) {
            if (obj->mUnk_24 != NULL) {
                func_020961bc((Unk020961bc *) obj->mUnk_24);
            }
        }
        obj->mUnk_24 = NULL;
        if (obj->mUnk_20 == NULL) {
            if (obj->mUnk_24 == NULL) {
                obj->mUnk_28 &= ~0x10;
            }
        }
    } else {
        if (obj->mUnk_24 != NULL) {
            func_020961bc((Unk020961bc *) obj->mUnk_24);
        }
        obj->mUnk_24 = NULL;
    }
}
