#include "main/code_0201800c.h"
#include "main/code_020184c8.h"
#include "main/code_02019288.h"
#include "main/code_0201a104.h"
#include "main/code_02019218.h"
#include "main/code_020147d4.h"
#include "main/code_02016f20.h"
#include "main/code_02003260.h"
#include "main/code_0201b854.h"
#include "main/code_0201e754.h"
#include "main/code_020346f0.h"
#include "main/code_02047210.h"
#include "main/code_02092d04.h"
#include "main/code_0209b0fc.h"
#include "main/code_0201a654.h"
#include "main/code_02007bc4.h"
#include "main/code_020a2fb4.h"
#include "main/code_02003e88.h"
#include "main/code_0201dba4.h"

#pragma thumb on

enum Unk020182c8A { Unk020182c8A_0 };

enum Unk020182c8B { Unk020182c8B_0 };

void func_020182c8(Unk02017a30 *party, Unk02014c24 *save) {
    u32 i;
    Unk0201800cE *view = (Unk0201800cE *) save;
    if (view->mUnk_ec4 == 0) {
        return;
    }
    party->mUnk_20 = view->mUnk_ec6;
    party->mUnk_04.x = view->mUnk_ec8.x;
    party->mUnk_04.y = view->mUnk_ec8.y;
    party->mUnk_04.z = view->mUnk_ec8.z;
    party->mUnk_10.x = view->mUnk_ed4.x;
    party->mUnk_10.y = view->mUnk_ed4.y;
    party->mUnk_10.z = view->mUnk_ed4.z;
    for (i = 0; i < party->mUnk_20; i++) {
        if (view->mUnk_ee0[i].mUnk_00 != 0) {
            party->mUnk_24[i].mUnk_00 = 2;
            party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_00 = view->mUnk_ee0B[i].mUnk_04;
            party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_04 = view->mUnk_ee0B[i].mUnk_08;
            party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_08 = view->mUnk_ee0B[i].mUnk_0c;
            party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c = view->mUnk_ee0B[i].mUnk_10;
            party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_18 = view->mUnk_ee0B[i].mUnk_1c;
            party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_24 = view->mUnk_ee0B[i].mUnk_28;
            Unk020182c8A x = (Unk020182c8A) view->mUnk_ee0B[i].mUnk_2c.mUnk_00;
            Unk020182c8B y = (Unk020182c8B) view->mUnk_ee0B[i].mUnk_2c.mUnk_04;
            party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_00 = (s32) x;
            party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_04 = (s32) y;
        } else {
            party->mUnk_24[i].mUnk_00 = 1;
            party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_00 = view->mUnk_ee0[i].mUnk_04;
            party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_04 = view->mUnk_ee0[i].mUnk_08;
            party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_08 = view->mUnk_ee0[i].mUnk_0c;
            party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_0c = view->mUnk_ee0[i].mUnk_10;
            party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_18 = view->mUnk_ee0[i].mUnk_1c;
            party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_1c = view->mUnk_ee0[i].mUnk_20;
            party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_20 = view->mUnk_ee0[i].mUnk_24;
            party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_24 = view->mUnk_ee0[i].mUnk_28;
            party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_26 = view->mUnk_ee0[i].mUnk_2a;
            party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_28 = view->mUnk_ee0[i].mUnk_2c;
            party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_2a = view->mUnk_ee0[i].mUnk_2e;
            party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_2c = view->mUnk_ee0[i].mUnk_30;
            party->mUnk_24[i].mUnk_34.mUnk_30 = view->mUnk_ee0[i].mUnk_34;
            party->mUnk_24[i].mUnk_34.mUnk_31 = view->mUnk_ee0[i].mUnk_35;
        }
        party->mUnk_24[i].mUnk_0c = view->mUnk_ee0[i].mUnk_38;
        party->mUnk_24[i].mUnk_0e = view->mUnk_ee0[i].mUnk_3a;
        party->mUnk_24[i].mUnk_10 = view->mUnk_ee0[i].mUnk_3c;
        party->mUnk_24[i].mUnk_31 = view->mUnk_ee0[i].mUnk_01;
    }
}

void func_02018280(Unk02017a30 *party) {
    u32 i;
    for (i = 0; i < party->mUnk_20; i++) {
        if (party->mUnk_24[i].mUnk_00 == 2) {
            if (party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_04 == 2) {
                func_020172b4(party, i);
                func_02018280(party);
                return;
            }
        } else if (party->mUnk_24[i].mUnk_00 == 1) {
            party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_24 = 0;
            party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_26 = -1;
        }
    }
}

void func_02018260(Unk02017a30 *party) {
    AddStat64(data_020f18b0, 0x13000000, 1);
    func_0201592c(party);
}

void func_02018188(Unk020f18ac *a) {
    Unk0201800cD v;
    func_0201947c(a->mUnk_56ec + a->mUnk_56e4, 12);
    func_02018830(&a->mUnk_60dc[0], 0);
    func_020186dc(&a->mUnk_60dc[a->mUnk_56e4], 0);
    data_020f18b4->mUnk_002 = 0x1010;
    func_0201e754(&data_020f18c8->mUnk_08);
    func_0201e590(&data_020f18c8->mUnk_08, 3);
    func_0201e590(&data_020f18c8->mUnk_08, 2);
    func_0201e584(&data_020f18c8->mUnk_08, 6);
    func_0201e578(&data_020f18c8->mUnk_08, 32);
    v.mUnk_08 = 0;
    v.mUnk_0d = 0;
    v.mUnk_0c = 0;
    a->mUnk_741c = 0x1010;
    a->mUnk_7420 = 0;
    a->mUnk_7424 = v.mUnk_08;
    a->mUnk_7428 = v.mUnk_0c;
    a->mUnk_7429 = v.mUnk_0d;
}

void func_020180f0(Unk020f18ac *a) {
    Unk0201800cD v;
    func_0201947c(a->mUnk_56ec + a->mUnk_56e4, 12);
    func_02018830(&a->mUnk_60dc[0], 0);
    func_020186dc(&a->mUnk_60dc[a->mUnk_56e4], 1);
    data_020f18b4->mUnk_002 = 0x1011;
    v.mUnk_08 = 0;
    v.mUnk_0d = 0;
    v.mUnk_0c = 0;
    a->mUnk_741c = 0x1011;
    a->mUnk_7420 = 0;
    a->mUnk_7424 = v.mUnk_08;
    a->mUnk_7428 = v.mUnk_0c;
    a->mUnk_7429 = v.mUnk_0d;
}

void func_02018058(Unk020f18ac *a) {
    Unk0201800cD v;
    func_0201947c(a->mUnk_56ec + a->mUnk_56e4, 12);
    func_02018830(&a->mUnk_60dc[0], 0);
    func_020186dc(&a->mUnk_60dc[a->mUnk_56e4], 1);
    data_020f18b4->mUnk_002 = 0x1012;
    v.mUnk_08 = 0;
    v.mUnk_0d = 0;
    v.mUnk_0c = 0;
    a->mUnk_741c = 0x1012;
    a->mUnk_7420 = 0;
    a->mUnk_7424 = v.mUnk_08;
    a->mUnk_7428 = v.mUnk_0c;
    a->mUnk_7429 = v.mUnk_0d;
}

void func_0201802c(u8 *a) {
    Unk0201802cA *p = (Unk0201802cA *) a;
    p->mUnk_00 = 60;
    p->mUnk_04 = 1;
    p->mUnk_08 = 254;
    p->mUnk_0c = 0;
    p->mUnk_10 = 43;
    p->mUnk_14 = 5;
    p->mUnk_18 = 0;
    p->mUnk_1c = 1;
    p->mUnk_20 = 19;
    p->mUnk_24 = 0;
    p->mUnk_28 = 4096;
}

void SetLocalRecordIndex(Unk020f18ac *game) {
    if (game->mUnk_56e4 == 0) {
        game->mUnk_56e6[0] = 0;
    } else {
        game->mUnk_56e6[0] = 1;
    }
}
