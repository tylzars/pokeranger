#include "ov013/code_020fa440.h"
#include "ov015/code_02108400.h"
#include "main/code_02001650.h"
#include "main/code_020d93b4.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020982c0.h"
#include "main/code_02097f74.h"
#include "ov013/code_02103cf8.h"
#include "main/code_02001afc.h"
#include "ov013/code_020fa3a0_ov013.h"

#pragma thumb on
void func_ov013_020fa440(UnkStruct_021033d4 *a) {
    u16 b[10];
    u32 c;
    u32 d;
    s32 i;
    s32 j;
    Unk020194b0 *g = &data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]];
    u16 *p = &g->mUnk_002;
    func_020d93b4(b, 20);
    func_020016e0(data_020f18ac->mUnk_0010, &c, &d);
    for (i = 3; i >= 0; i--) {
        b[i] = c % 10 + 48;
        c = c / 10;
    }
    b[4] = 44;
    for (j = 3; j >= 0; j--) {
        b[j + 5] = d % 10 + 48;
        d = d / 10;
    }
    Unk0210922c e = data_ov013_0210702c;
    e.mUnk_04 = b;
    e.mUnk_08 = p;
    func_ov015_0210922c(&e, (u32) a->mUnk_bc54);
}

void UnkStruct_021033d4::func_ov013_020fa500(Unk020fa500B *a) {
    Unk020b4f84 b;
    u8 *c = (u8 *) a + a->mUnk_10;
    u32 d = a->mUnk_14;
    Unk020982c0B *e = (Unk020982c0B *) ((u8 *) a + a->mUnk_18);
    s32 i;
    u16 *h;
    func_020b5124(&b);
    func_020b5148(&b, c, d);
    h = func_02098350(data_020f474c, e, *(s32 *) (func_020b4fb0(&b, data_ov013_02107ea0) + 0x50));
    for (i = 0;; i++) {
        mUnk_bc66[i] = h[i];
        if (mUnk_bc66[i] == 0) {
            break;
        }
    }
}
