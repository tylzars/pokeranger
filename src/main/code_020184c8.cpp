#include "main/code_020184c8.h"
#include "main/code_020147d4.h"
#include "main/code_020194b0.h"
#include "main/code_020d93b4.h"
#include "main/code_02017fd0.h"
#include "main/code_02015cb4.h"
#include "main/code_0201950c.h"
#include "main/code_02017b9c.h"
#include "main/code_02001afc.h"

#pragma thumb on

void func_02018830(Unk02017a30 *party, s32 playerIndex) {
    s32 i;
    party->mUnk_00 = playerIndex;
    party->mSpacing = 0x3000;
    party->mUnk_20 = 0;
    for (i = 0; i < 24; i++) {
        func_02017fd0((Unk02017fd0 *) &party->mUnk_24[i]);
    }
    func_0201665c(party);
}

void func_020186dc(Unk02017a30 *party, s32 withPartner) {
    u16 zeroes[6];
    party->mUnk_20 = 1;
    party->mUnk_24[0].mUnk_00 = 2;
    party->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_04 = 1;
    party->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_08 = 0;
    __clear(zeroes, 12);
    party->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[0] = zeroes[0];
    party->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[1] = zeroes[1];
    party->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[2] = zeroes[2];
    party->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[3] = zeroes[3];
    party->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[4] = zeroes[4];
    party->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[5] = zeroes[5];
    party->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_00 = party->mUnk_00;
    party->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_18.mUnk_00.x = party->mUnk_04.x;
    party->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_18.mUnk_00.y = party->mUnk_04.y;
    party->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_18.mUnk_00.z = party->mUnk_04.z;
    party->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_24 = 0;
    party->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_00 =
        GetPlayerType(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[party->mUnk_00]);
    party->mUnk_24[0].mUnk_0c = 0;
    party->mUnk_24[0].mUnk_10 = 0;
    party->mUnk_24[0].mUnk_31 = 0;
    if (withPartner != 0) {
        party->mUnk_20 = 2;
        party->mUnk_24[1].mUnk_00 = 1;
        party->mUnk_24[1].mUnk_34.mUnk_00.mUnk_00.mUnk_00 =
            func_020194f4(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[party->mUnk_00]);
        party->mUnk_24[1].mUnk_34.mUnk_00.mUnk_00.mUnk_04 = 1;
        party->mUnk_24[1].mUnk_34.mUnk_00.mUnk_00.mUnk_08 = 0;
        party->mUnk_24[1].mUnk_34.mUnk_00.mUnk_00.mUnk_0c.mUnk_00.x = party->mUnk_04.x;
        party->mUnk_24[1].mUnk_34.mUnk_00.mUnk_00.mUnk_0c.mUnk_00.y = party->mUnk_04.y;
        party->mUnk_24[1].mUnk_34.mUnk_00.mUnk_00.mUnk_0c.mUnk_00.z = party->mUnk_04.z;
        party->mUnk_24[1].mUnk_34.mUnk_00.mUnk_00.mUnk_18 = 0;
        party->mUnk_24[1].mUnk_34.mUnk_00.mUnk_00.mUnk_1c = 0;
        party->mUnk_24[1].mUnk_34.mUnk_00.mUnk_00.mUnk_20 = 0;
        party->mUnk_24[1].mUnk_34.mUnk_00.mUnk_00.mUnk_24 = -1;
        party->mUnk_24[1].mUnk_34.mUnk_00.mUnk_00.mUnk_26 = -1;
        party->mUnk_24[1].mUnk_34.mUnk_00.mUnk_00.mUnk_28 = party->mUnk_00;
        party->mUnk_24[1].mUnk_34.mUnk_00.mUnk_00.mUnk_2c = 0;
        party->mUnk_24[1].mUnk_34.mUnk_30 = 0;
        party->mUnk_24[1].mUnk_0e = 0xff00;
        party->mUnk_24[1].mUnk_0c = 0;
        party->mUnk_24[1].mUnk_10 = 0;
        party->mUnk_24[1].mUnk_31 = 0;
    }
}

enum Unk020184c8A { Unk020184c8A_0 };

void func_020184c8(Unk02017a30 *party, Unk02014c24 *save) {
    u32 i;
    save->mUnk_0ec4.mUnk_000 = 1;
    save->mUnk_0ec4.mUnk_002 = party->mUnk_20;
    save->mUnk_0ec4.mUnk_004[0] = party->mUnk_04.x;
    save->mUnk_0ec4.mUnk_004[1] = party->mUnk_04.y;
    save->mUnk_0ec4.mUnk_004[2] = party->mUnk_04.z;
    save->mUnk_0ec4.mUnk_004[3] = party->mUnk_10.x;
    save->mUnk_0ec4.mUnk_004[4] = party->mUnk_10.y;
    save->mUnk_0ec4.mUnk_004[5] = party->mUnk_10.z;
    for (i = 0; i < party->mUnk_20; i++) {
        func_02017d88(&party->mUnk_24[i]);
        if (party->mUnk_24[i].mUnk_00 == 2) {
            save->mUnk_0ec4.mUnk_rows[i].mUnk_00 = 1;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_04 = party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_00;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_08 = party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_04;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_0c = party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_08;
            *(Unk020175a8B *) save->mUnk_0ec4.mUnk_rows[i].mUnk_10 = party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_1c = party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_18;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_28 = party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_24;
            Unk020184c8A x = (Unk020184c8A) party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_00;
            u32 y = party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_04;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_2c = x;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_30 = y;
        } else if (party->mUnk_24[i].mUnk_00 == 1) {
            save->mUnk_0ec4.mUnk_rows[i].mUnk_00 = 0;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_04w = party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_00;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_08 = party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_04;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_0c = party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_08;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_10D = party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_0c;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_1c.mUnk_00.x = party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_18;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_1c.mUnk_00.y = party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_1c;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_1c.mUnk_00.z = party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_20;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_28b.mUnk_00 = party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_24;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_28b.mUnk_02 = party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_26;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_2cb.mUnk_00 = party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_28;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_2cb.mUnk_02 = party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_2a;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_30 = party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_2c;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_34 = party->mUnk_24[i].mUnk_34.mUnk_30;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_35 = party->mUnk_24[i].mUnk_34.mUnk_31;
        }
        save->mUnk_0ec4.mUnk_rows[i].mUnk_38 = party->mUnk_24[i].mUnk_0c;
        save->mUnk_0ec4.mUnk_rows[i].mUnk_3a = party->mUnk_24[i].mUnk_0e;
        save->mUnk_0ec4.mUnk_rows[i].mUnk_3c = party->mUnk_24[i].mUnk_10;
        save->mUnk_0ec4.mUnk_rows[i].mUnk_01 = party->mUnk_24[i].mUnk_31;
    }
}
