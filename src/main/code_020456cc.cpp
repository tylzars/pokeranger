#include "main/code_020456cc.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_02006dbc.h"
#include "main/code_0200f410.h"
#include "main/code_02065300.h"
#include "main/code_020daa10.h"
#include "main/code_0200a0d8.h"

#pragma thumb on

Unk02044bd4 *func_020456cc(Unk02044bd4 *a) {
    Unk0206549cB *p;
    u32 i;
    if (data_020f44bc != 0 && data_020f44bc->mUnk_6f2c != 0 && (p = &data_020f44bc->mUnk_6f2c->mUnk_798) != 0) {
        for (i = 0; i < 32; i++) {
            Unk02044bd4 *s = (Unk02044bd4 *) ((u8 *) a + i * 4);
            if (s->mUnk_6c[0] != 0) {
                func_02065300(p, s->mUnk_6c[0]);
            }
        }
    }
    for (i = 0; i < a->mUnk_00->mUnk_00; i++) {
        func_02006dbc(data_020f1888, a->mUnk_08[i]);
    }
    __cxa_vec_cleanup((u8 *) a->mUnk_214, 10, 40, (void (*)(void *)) func_020138e8);
    return a;
}
