#include "main/code_0208ee74.h"
#include "main/code_0208fbf8.h"
#include "main/code_020961bc.h"
#include "main/code_0208e8bc.h"
#include "main/code_02003260.h"

#pragma thumb on

UnkStruct_0208eebc::~UnkStruct_0208eebc() {
    s32 i;
    if (mUnk_40 != 0) {
        if (mUnk_40 != 0) {
            func_020961bc((Unk020961bc *) mUnk_40);
        }
    }
    if (mUnk_44 != 0) {
        if (mUnk_44 != 0) {
            func_020961bc((Unk020961bc *) mUnk_44);
        }
    }
    for (i = 0; i < 9; i++) {
        UnkStruct_0208fbf8 *p = (UnkStruct_0208fbf8 *) mUnk_48[i];
        if (p != 0) {
            if (p != 0) {
                p->~UnkStruct_0208fbf8();
                ::operator delete(p);
            }
        }
    }
}
