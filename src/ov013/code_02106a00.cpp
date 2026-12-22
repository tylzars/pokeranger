#include "ov013/code_02106a00.h"
#include "main/code_020b20b0.h"
#include "main/code_020b2bfc.h"
#include "ov013/code_02106be8.h"
#include "ov013/code_020fa3a0_ov013.h"

UnkStruct_02106a30::~UnkStruct_02106a30() {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (mUnk_04[i] != 0) {
            delete mUnk_04[i];
        }
    }
    ::operator delete(mUnk_00);
}
