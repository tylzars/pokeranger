#include "main/code_020456cc.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_02006dbc.h"
#include "main/code_0200f410.h"
#include "main/code_02065300.h"
#include "main/code_020daa10.h"
#include "main/code_0200a0d8.h"

#pragma thumb on

Unk02044bd4 *func_020456cc(Unk02044bd4 *chain) {
    HitAreaList *hitAreas;
    u32 i;
    if (data_020f44bc != NULL && data_020f44bc->mUnk_6f2c != NULL &&
        (hitAreas = &data_020f44bc->mUnk_6f2c->mUnk_798) != NULL) {
        for (i = 0; i < 32; i++) {
            Unk02044bd4 *entry = (Unk02044bd4 *) ((u8 *) chain + i * 4);
            if (entry->mUnk_6c[0] != 0) {
                RequestHitAreaRemovalBySerial(hitAreas, entry->mUnk_6c[0]);
            }
        }
    }
    for (i = 0; i < chain->mUnk_00->mUnk_00; i++) {
        FreeBillboard(data_020f1888, chain->mBillboards[i]);
    }
    __cxa_vec_cleanup((u8 *) chain->mUnk_214, 10, 40, (void (*)(void *)) func_020138e8);
    return chain;
}
