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

void InitParty(Party *party, s32 playerIndex) {
    s32 i;
    party->mPlayerIndex = playerIndex;
    party->mSpacing = 0x3000;
    party->mMemberCount = 0;
    for (i = 0; i < 24; i++) {
        ResetPartyMember((Unk02017fd0 *) &party->mMembers[i]);
    }
    ResetTrail(party);
}

void SetupStartMembers(Party *party, s32 withPartner) {
    u16 zeroes[6];
    party->mMemberCount = 1;
    party->mMembers[0].mKind = PARTY_MEMBER_PLAYER;
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_04 = 1;
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_08 = 0;
    __clear(zeroes, 12);
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[0] = zeroes[0];
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[1] = zeroes[1];
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[2] = zeroes[2];
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[3] = zeroes[3];
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[4] = zeroes[4];
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[5] = zeroes[5];
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_00 = party->mPlayerIndex;
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_18.mUnk_00.x = party->mPosition.x;
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_18.mUnk_00.y = party->mPosition.y;
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_18.mUnk_00.z = party->mPosition.z;
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_24 = 0;
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_00 =
        GetPlayerType(gGameData->mPlayerRecords + gGameData->mUnk_56e6[party->mPlayerIndex]);
    party->mMembers[0].mUnk_0c = 0;
    party->mMembers[0].mUnk_10 = 0;
    party->mMembers[0].mRecalled = 0;
    if (withPartner != 0) {
        party->mMemberCount = 2;
        party->mMembers[PARTY_MEMBER_POKEMON].mKind = 1;
        party->mMembers[1].mUnk_34.mUnk_00.mUnk_00.mUnk_00 =
            func_020194f4(gGameData->mPlayerRecords + gGameData->mUnk_56e6[party->mPlayerIndex]);
        party->mMembers[1].mUnk_34.mUnk_00.mUnk_00.mUnk_04 = 1;
        party->mMembers[1].mUnk_34.mUnk_00.mUnk_00.mUnk_08 = 0;
        party->mMembers[1].mUnk_34.mUnk_00.mUnk_00.mUnk_0c.mUnk_00.x = party->mPosition.x;
        party->mMembers[1].mUnk_34.mUnk_00.mUnk_00.mUnk_0c.mUnk_00.y = party->mPosition.y;
        party->mMembers[1].mUnk_34.mUnk_00.mUnk_00.mUnk_0c.mUnk_00.z = party->mPosition.z;
        party->mMembers[1].mUnk_34.mUnk_00.mUnk_00.mUnk_18 = 0;
        party->mMembers[1].mUnk_34.mUnk_00.mUnk_00.mUnk_1c = 0;
        party->mMembers[1].mUnk_34.mUnk_00.mUnk_00.mUnk_20 = 0;
        party->mMembers[1].mUnk_34.mUnk_00.mUnk_00.mUnk_24 = -1;
        party->mMembers[1].mUnk_34.mUnk_00.mUnk_00.mUnk_26 = -1;
        party->mMembers[1].mUnk_34.mUnk_00.mUnk_00.mUnk_28 = party->mPlayerIndex;
        party->mMembers[1].mUnk_34.mUnk_00.mUnk_00.mUnk_2c = 0;
        party->mMembers[1].mUnk_34.mUnk_30 = 0;
        party->mMembers[1].mUnk_0e = 0xff00;
        party->mMembers[1].mUnk_0c = 0;
        party->mMembers[1].mUnk_10 = 0;
        party->mMembers[1].mRecalled = 0;
    }
}

enum Unk020184c8A { Unk020184c8A_0 };

void SaveParty(Party *party, SaveData *save) {
    u32 i;
    save->mUnk_0ec4.mUnk_000 = 1;
    save->mUnk_0ec4.mUnk_002 = party->mMemberCount;
    save->mUnk_0ec4.mUnk_004[0] = party->mPosition.x;
    save->mUnk_0ec4.mUnk_004[1] = party->mPosition.y;
    save->mUnk_0ec4.mUnk_004[2] = party->mPosition.z;
    save->mUnk_0ec4.mUnk_004[3] = party->mUnk_10.x;
    save->mUnk_0ec4.mUnk_004[4] = party->mUnk_10.y;
    save->mUnk_0ec4.mUnk_004[5] = party->mUnk_10.z;
    for (i = 0; i < party->mMemberCount; i++) {
        func_02017d88(&party->mMembers[i]);
        if (party->mMembers[i].mKind == PARTY_MEMBER_PLAYER) {
            save->mUnk_0ec4.mUnk_rows[i].mUnk_00 = 1;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_04 = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_00;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_08 = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_04;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_0c = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_08;
            *(Unk020175a8B *) save->mUnk_0ec4.mUnk_rows[i].mUnk_10 =
                party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_1c = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_18;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_28 = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_24;
            Unk020184c8A x = (Unk020184c8A) party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_00;
            u32 y = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_04;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_2c = x;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_30 = y;
        } else if (party->mMembers[i].mKind == PARTY_MEMBER_POKEMON) {
            save->mUnk_0ec4.mUnk_rows[i].mUnk_00 = 0;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_04w = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_00;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_08 = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_04;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_0c = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_08;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_10D = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_0c;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_1c.mUnk_00.x = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_18;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_1c.mUnk_00.y = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_1c;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_1c.mUnk_00.z = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_20;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_28b.mUnk_00 = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_24;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_28b.mUnk_02 = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_26;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_2cb.mUnk_00 = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_28;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_2cb.mUnk_02 = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_2a;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_30 = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_2c;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_34 = party->mMembers[i].mUnk_34.mUnk_30;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_35 = party->mMembers[i].mUnk_34.mUnk_31;
        }
        save->mUnk_0ec4.mUnk_rows[i].mUnk_38 = party->mMembers[i].mUnk_0c;
        save->mUnk_0ec4.mUnk_rows[i].mUnk_3a = party->mMembers[i].mUnk_0e;
        save->mUnk_0ec4.mUnk_rows[i].mUnk_3c = party->mMembers[i].mUnk_10;
        save->mUnk_0ec4.mUnk_rows[i].mUnk_01 = party->mMembers[i].mRecalled;
    }
}
