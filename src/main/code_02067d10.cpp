#include "main/code_02067d10.h"
#include "main/code_02068fa4.h"
#include "main/code_02065300.h"
#include "main/code_0206e858.h"
#include "main/code_020346f0.h"
#include "main/code_02047210.h"

#pragma thumb off

void func_02067d10(Unk02068fa4 *a) {
    s32 i;

    if (a->mUnk_35 != 2) {
        if (a->mUnk_35 == 5) {
            if (a->mUnk_3c.mUnk_1b != 0) {
                if (data_020f44bc->mUnk_6f2c != 0) {
                    for (i = 0; i < 4; i++) {
                        RequestHitAreaRemovalBySerial((HitAreaList *) &data_020f44bc->mUnk_6f2c->mUnk_798,
                                                      a->mUnk_3c.mUnk_20[i]);
                    }
                }
            }
        }
    } else {
        if (a->mUnk_b0 != 0) {
            if (data_020f44bc->mUnk_6f2c != 0) {
                for (i = 0; i < 4; i++) {
                    if (a->mUnk_b4[i] != 0) {
                        RequestHitAreaRemovalBySerial((HitAreaList *) &data_020f44bc->mUnk_6f2c->mUnk_798,
                                                      a->mUnk_b4[i]);
                    }
                }
            }
        }
    }
    func_0206e858(&a->mUnk_130);
    a->mUnk_34 = 0;
    a->mUnk_35 = 0;
}
