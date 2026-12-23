#include "main/code_02058918.h"
#include "main/code_02016f20.h"
#include "main/code_02007818.h"
#include "main/code_02017a88.h"
#include "main/code_02017b34.h"
#include "main/code_02017fd0.h"
#include "main/code_020179d8.h"
#include "main/code_020194b0.h"
#include "main/code_02092d04.h"
#include "main/code_020d93b4.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"
#include "main/code_02059db8.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_0202c408.h"
#include "main/code_02007bc4.h"
#include "main/code_02017af0.h"

#pragma thumb on

static inline UnkStruct_02007bc4 *func_02017b74_inline(Party *a, u32 b) {
    if (IsCharacterHandleValid((u8 *) &a->mMembers[b] + 4)) {
        return a->mMembers[b].mCharacter.mUnk_00;
    }
    return 0;
}

s32 func_02017984(Party *party) {
    GameData *game = gGameData;
    s32 limit = (game->mPlayerRecords + game->mUnk_56e6[party->mPlayerIndex])->mUnk_9ee;
    if (FindPartnerIndex(party) != -1) {
        limit++;
    }
    if (func_020179d8(party) != -1) {
        limit++;
    }
    return limit;
}

s32 CountPokemonMembers(Party *party) {
    s32 count = 0;
    u32 i;
    for (i = 0; i < party->mMemberCount; i++) {
        if (party->mMembers[i].mKind == PARTY_MEMBER_POKEMON) {
            count++;
        }
    }
    return count;
}

s32 func_020178c4(Party *party) {
    s32 count = 0;
    u32 i;
    for (i = 0; i < party->mMemberCount; i++) {
        if (party->mMembers[i].mKind == PARTY_MEMBER_POKEMON) {
            u16 tag;
            if (IsCharacterHandleValid((u8 *) &party->mMembers[i] + 4)) {
                tag = func_02017b74_inline(party, i)->mUnk_478;
            } else {
                tag = party->mMembers[i].mUnk_0e;
            }
            if (tag != 0xff00) {
                if (IsCharacterHandleValid((u8 *) &party->mMembers[i] + 4)) {
                    tag = func_02017b74_inline(party, i)->mUnk_478;
                } else {
                    tag = party->mMembers[i].mUnk_0e;
                }
                if (tag != 0xff02) {
                    count++;
                }
            }
        }
    }
    return count;
}

s32 func_020178b8(Unk02003260A *a) {
    return a->mUnk_49c;
}

enum Unk020177fcA { Unk020177fcA_0, Unk020177fcA_1 };

static inline Unk020177fcA func_020177fc_inline(Party *a, u32 b, u32 c) {
    Unk020177fcA r = Unk020177fcA_0;
    if (a->mMembers[b].mKind == PARTY_MEMBER_POKEMON && a->mMembers[b].mUnk_0e == c) {
        r = Unk020177fcA_1;
    }
    return r;
}

s32 func_020177fc(Party *party, u32 index) {
    PartyMember *member = &party->mMembers[index];
    s32 kind = member->mKind;
    if (kind == PARTY_MEMBER_POKEMON) {
        s32 isPartner;
        s32 isCandidate;
        UnkStruct_02007bc4 *character;
        Unk020f398c *p;
        Unk02017a30D saved;
        isPartner = func_020177fc_inline(party, index, 0xff00);
        if (isPartner) {
            isCandidate = 0;
        } else if (kind == PARTY_MEMBER_POKEMON && party->mMembers[index].mUnk_0e == 0xff02) {
            isCandidate = 0;
        } else if (kind == PARTY_MEMBER_POKEMON && party->mMembers[index].mUnk_34.mUnk_31 == 0) {
            isCandidate = 1;
        } else {
            isCandidate = 0;
        }
        if (!isCandidate) {
            return FALSE;
        }
        character = GetMemberCharacter(party, index);
        if (character) {
            p = data_020f398c;
            if (func_0202c43c(p, character->vfunc_10())) {
                return TRUE;
            }
        } else {
            saved = member->mUnk_34.mUnk_00;
            if (data_020f398c != 0) {
                if (func_0202c43c(data_020f398c, saved.mUnk_00.mUnk_00)) {
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}

s32 func_02017794(Party *party, Unk02003260A *character) {
    s32 i = FindMemberIndex(party, character);
    if (i != -1) {
        return func_020177fc(party, i);
    }
    if (character->vfunc_08() == 4) {
        Unk020f398c *p;
        if (character->mUnk_418 & 0x01000000) {
            return FALSE;
        }
        p = data_020f398c;
        if (p != 0) {
            func_0202c43c(p, character->vfunc_10());
            return TRUE;
        }
    }
    return TRUE;
}

void func_0201772c(Party *a, s32 b, s32 c) {
    if (a->mMembers[b].mKind == PARTY_MEMBER_POKEMON) {
        s32 f;
        UnkStruct_02007bc4 *o;
        UnkStruct_02007bc4 **p;
        if (c == 0) {
            f = 1;
        } else {
            f = 0;
        }
        a->mMembers[b].mUnk_34.mUnk_31 = f;
        p = &a->mMembers[b].mCharacter.mUnk_00;
        o = IsCharacterHandleValid(p) ? *p : 0;
        if (o != 0) {
            if (f) {
                o->mUnk_418 |= 0x01000000;
            } else {
                o->mUnk_418 &= 0xfeffffff;
            }
        }
    }
}

void func_02017708(Party *party, Unk02003260A *character, s32 enabled) {
    s32 index = FindMemberIndex(party, character);
    if (index != -1) {
        func_0201772c(party, index, enabled);
    }
}

s32 func_020176e4(Party *party) {
    s32 count = 0;
    u32 i;
    for (i = 0; i < party->mMemberCount; i++) {
        if (func_020177fc(party, i)) {
            count++;
        }
    }
    return count;
}

enum Unk020175a8E { Unk020175a8E_0 };

s32 Party::InsertPlayerMember(Unk020175a8A *source, u16 tag, s32 index) {
    s32 i;
    if (index == -1) {
        index = mMemberCount;
    }
    if (mMemberCount == 24) {
        mMemberCount = 23;
    }
    for (i = mMemberCount; i >= index; i--) {
        mMembers[i + 1] = mMembers[i];
    }
    ResetPartyMember((Unk02017fd0 *) &mMembers[index]);
    mMembers[index].mKind = PARTY_MEMBER_PLAYER;
    mMembers[index].mUnk_34.mUnk_00.mUnk_00B.mUnk_00 = source->mUnk_00;
    mMembers[index].mUnk_34.mUnk_00.mUnk_00B.mUnk_04 = source->mUnk_04;
    mMembers[index].mUnk_34.mUnk_00.mUnk_00B.mUnk_08 = source->mUnk_08;
    mMembers[index].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c = source->mUnk_0c;
    mMembers[index].mUnk_34.mUnk_00.mUnk_00B.mUnk_18 = source->mUnk_18;
    {
        Unk020175a8E e;
        s32 y;
        mMembers[index].mUnk_34.mUnk_00.mUnk_00B.mUnk_24 = source->mUnk_24;
        e = (Unk020175a8E) source->mUnk_28.mUnk_00;
        y = source->mUnk_28.mUnk_04;
        mMembers[index].mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_00 = e;
        mMembers[index].mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_04 = y;
    }
    mMembers[index].mUnk_0e = tag;
    mMemberCount++;
    AssignMemberIndices();
    return index;
}

s32 InsertPokemonMember(Party *party, Unk02017450A *source, u16 tag, s32 index) {
    s32 i;
    if (index == -1) {
        index = party->mMemberCount;
    }
    if (party->mMemberCount == 24) {
        party->mMemberCount = 23;
    }
    for (i = party->mMemberCount; i >= index; i--) {
        party->mMembers[i + 1] = party->mMembers[i];
    }
    ResetPartyMember((Unk02017fd0 *) &party->mMembers[index]);
    party->mMembers[index].mKind = PARTY_MEMBER_POKEMON;
    party->mMembers[index].mUnk_34.mUnk_00.mUnk_00.mUnk_00 = source->mUnk_00;
    party->mMembers[index].mUnk_34.mUnk_00.mUnk_00.mUnk_04 = source->mUnk_04;
    party->mMembers[index].mUnk_34.mUnk_00.mUnk_00.mUnk_08 = source->mUnk_08;
    party->mMembers[index].mUnk_34.mUnk_00.mUnk_00.mUnk_0c = source->mUnk_0c;
    party->mMembers[index].mUnk_34.mUnk_00.mUnk_00.mUnk_18 = source->mUnk_18;
    party->mMembers[index].mUnk_34.mUnk_00.mUnk_00.mUnk_1c = source->mUnk_1c;
    party->mMembers[index].mUnk_34.mUnk_00.mUnk_00.mUnk_20 = source->mUnk_20;
    party->mMembers[index].mUnk_34.mUnk_00.mUnk_00.mUnk_24 = source->mUnk_24;
    party->mMembers[index].mUnk_34.mUnk_00.mUnk_00.mUnk_26 = source->mUnk_26;
    party->mMembers[index].mUnk_34.mUnk_00.mUnk_00.mUnk_28 = source->mUnk_28;
    party->mMembers[index].mUnk_34.mUnk_00.mUnk_00.mUnk_2a = source->mUnk_2a;
    party->mMembers[index].mUnk_34.mUnk_00.mUnk_00.mUnk_2c = source->mUnk_2c;
    party->mMembers[index].mUnk_34.mUnk_30 = 0;
    party->mMembers[index].mUnk_34.mUnk_31 = 0;
    party->mMembers[index].mUnk_0e = tag;
    party->mMemberCount++;
    party->AssignMemberIndices();
    return index;
}

s32 AddPlayerCharacter(Party *party, Unk02003260A *character, s32 index) {
    Unk020175a8A entry;
    u16 zeroes[6];
    s32 i;
    s32 x;
    s32 typeId;
    MapSpawnMgr *r;
    s32 kind = character->vfunc_08();
    if (kind != 1 && kind == 2) {
        r = character->mUnk_2f8->mUnk_19e4;
        entry.mUnk_04 = 2;
        entry.mUnk_08 = 0;
        __clear(zeroes, 12);
        entry.mUnk_0c.mUnk_00[0] = zeroes[0];
        entry.mUnk_0c.mUnk_00[1] = zeroes[1];
        entry.mUnk_0c.mUnk_00[2] = zeroes[2];
        entry.mUnk_0c.mUnk_00[3] = zeroes[3];
        entry.mUnk_0c.mUnk_00[4] = zeroes[4];
        entry.mUnk_0c.mUnk_00[5] = zeroes[5];
        entry.mUnk_00 = party->mPlayerIndex;
        entry.mUnk_28.mUnk_00s[0] = character->vfunc_10();
        typeId = character->vfunc_10();
        x = -1;
        if (typeId == x && character->mUnk_48c == 2) {
            x = character->mUnk_55c;
        }
        entry.mUnk_28.mUnk_00s[1] = x;
        entry.mUnk_28.mUnk_04 = func_02058cf0(r, character);
        entry.mUnk_18.mUnk_00.x = 0;
        entry.mUnk_18.mUnk_00.y = 0;
        entry.mUnk_18.mUnk_00.z = 0;
        entry.mUnk_24 = 0;
        i = party->InsertPlayerMember(&entry, character->mUnk_478, index);
        SetCharacterHandle((Unk02003260G *) &party->mMembers[i].mCharacter, character);
        ((UnkStruct_02007bc4 *) character)->vfunc_190(i);
        character->vfunc_38(party->mPlayerIndex);
        return i;
    }
    return 0;
}

void RemoveMemberAt(Party *party, u32 index) {
    for (; index < party->mMemberCount - 1; index++) {
        party->mMembers[index] = party->mMembers[index + 1];
    }
    ResetPartyMember((Unk02017fd0 *) &party->mMembers[party->mMemberCount - 1]);
    party->mMemberCount--;
    party->AssignMemberIndices();
}

void RemoveMemberCharacter(Party *party, Unk02003260A *character) {
    u32 i;
    for (i = 0; i < party->mMemberCount; i++) {
        if (func_02017b74_inline(party, i) == character) {
            RemoveMemberAt(party, i);
            if (character->vfunc_08() == 2) {
                character->vfunc_38(-1);
                ((UnkStruct_02007bc4 *) character)->vfunc_190(0xff);
            }
            return;
        }
    }
}

void MoveMemberToIndex(Party *party, Unk02003260A *character, s32 targetIndex) {
    u32 i;
    PartyMember swapped;
    if (targetIndex < 0 && (u32) targetIndex >= party->mMemberCount) {
        return;
    }
    for (i = 0; i < party->mMemberCount; i++) {
        if (func_02017b74_inline(party, i) == character) {
            s32 current;
            swapped.mCharacter.mUnk_00 = 0;
            swapped.mTrailTarget.mPoint = 0;
            swapped.mTrailTarget.mHasPosition = 0;
            swapped.mTrailTarget.mHeadDistance = 0;
            swapped.mTrailTarget.mPosition.x = swapped.mTrailTarget.mPosition.y = swapped.mTrailTarget.mPosition.z = 0;
            ResetPartyMember((Unk02017fd0 *) &swapped);
            current = i;
            while (targetIndex != current) {
                if (targetIndex < current) {
                    swapped = party->mMembers[current - 1];
                    party->mMembers[current - 1] = party->mMembers[current];
                    party->mMembers[current] = swapped;
                    current--;
                } else {
                    swapped = party->mMembers[current + 1];
                    party->mMembers[current + 1] = party->mMembers[current];
                    party->mMembers[current] = swapped;
                    current++;
                }
            }
            party->AssignMemberIndices();
            return;
        }
    }
}
