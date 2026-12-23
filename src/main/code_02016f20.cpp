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

static inline UnkStruct_02007bc4 *func_02017b74_inline(Unk02017a30 *a, u32 b) {
    if (IsCharacterHandleValid((u8 *) &a->mUnk_24[b] + 4)) {
        return a->mUnk_24[b].mUnk_04.mUnk_00;
    }
    return 0;
}

s32 func_02017984(Unk02017a30 *party) {
    Unk020f18ac *game = data_020f18ac;
    s32 limit = (game->mUnk_56ec + game->mUnk_56e6[party->mUnk_00])->mUnk_9ee;
    if (func_02017a04(party) != -1) {
        limit++;
    }
    if (func_020179d8(party) != -1) {
        limit++;
    }
    return limit;
}

s32 func_0201795c(Unk02017a30 *party) {
    s32 count = 0;
    u32 i;
    for (i = 0; i < party->mUnk_20; i++) {
        if (party->mUnk_24[i].mUnk_00 == 1) {
            count++;
        }
    }
    return count;
}

s32 func_020178c4(Unk02017a30 *party) {
    s32 count = 0;
    u32 i;
    for (i = 0; i < party->mUnk_20; i++) {
        if (party->mUnk_24[i].mUnk_00 == 1) {
            u16 tag;
            if (IsCharacterHandleValid((u8 *) &party->mUnk_24[i] + 4)) {
                tag = func_02017b74_inline(party, i)->mUnk_478;
            } else {
                tag = party->mUnk_24[i].mUnk_0e;
            }
            if (tag != 0xff00) {
                if (IsCharacterHandleValid((u8 *) &party->mUnk_24[i] + 4)) {
                    tag = func_02017b74_inline(party, i)->mUnk_478;
                } else {
                    tag = party->mUnk_24[i].mUnk_0e;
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

static inline Unk020177fcA func_020177fc_inline(Unk02017a30 *a, u32 b, u32 c) {
    Unk020177fcA r = Unk020177fcA_0;
    if (a->mUnk_24[b].mUnk_00 == 1 && a->mUnk_24[b].mUnk_0e == c) {
        r = Unk020177fcA_1;
    }
    return r;
}

s32 func_020177fc(Unk02017a30 *party, u32 index) {
    Unk02017a30B *member = &party->mUnk_24[index];
    s32 kind = member->mUnk_00;
    if (kind == 1) {
        s32 isPartner;
        s32 isCandidate;
        UnkStruct_02007bc4 *character;
        Unk020f398c *p;
        Unk02017a30D saved;
        isPartner = func_020177fc_inline(party, index, 0xff00);
        if (isPartner) {
            isCandidate = 0;
        } else if (kind == 1 && party->mUnk_24[index].mUnk_0e == 0xff02) {
            isCandidate = 0;
        } else if (kind == 1 && party->mUnk_24[index].mUnk_34.mUnk_31 == 0) {
            isCandidate = 1;
        } else {
            isCandidate = 0;
        }
        if (!isCandidate) {
            return FALSE;
        }
        character = func_02017b74(party, index);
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

s32 func_02017794(Unk02017a30 *party, Unk02003260A *character) {
    s32 i = func_02017af0(party, character);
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

void func_0201772c(Unk02017a30 *a, s32 b, s32 c) {
    if (a->mUnk_24[b].mUnk_00 == 1) {
        s32 f;
        UnkStruct_02007bc4 *o;
        UnkStruct_02007bc4 **p;
        if (c == 0) {
            f = 1;
        } else {
            f = 0;
        }
        a->mUnk_24[b].mUnk_34.mUnk_31 = f;
        p = &a->mUnk_24[b].mUnk_04.mUnk_00;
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

void func_02017708(Unk02017a30 *party, Unk02003260A *character, s32 enabled) {
    s32 index = func_02017af0(party, character);
    if (index != -1) {
        func_0201772c(party, index, enabled);
    }
}

s32 func_020176e4(Unk02017a30 *party) {
    s32 count = 0;
    u32 i;
    for (i = 0; i < party->mUnk_20; i++) {
        if (func_020177fc(party, i)) {
            count++;
        }
    }
    return count;
}

enum Unk020175a8E { Unk020175a8E_0 };

s32 Unk02017a30::InsertPlayerMember(Unk020175a8A *source, u16 tag, s32 index) {
    s32 i;
    if (index == -1) {
        index = mUnk_20;
    }
    if (mUnk_20 == 24) {
        mUnk_20 = 23;
    }
    for (i = mUnk_20; i >= index; i--) {
        mUnk_24[i + 1] = mUnk_24[i];
    }
    func_02017fd0((Unk02017fd0 *) &mUnk_24[index]);
    mUnk_24[index].mUnk_00 = 2;
    mUnk_24[index].mUnk_34.mUnk_00.mUnk_00B.mUnk_00 = source->mUnk_00;
    mUnk_24[index].mUnk_34.mUnk_00.mUnk_00B.mUnk_04 = source->mUnk_04;
    mUnk_24[index].mUnk_34.mUnk_00.mUnk_00B.mUnk_08 = source->mUnk_08;
    mUnk_24[index].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c = source->mUnk_0c;
    mUnk_24[index].mUnk_34.mUnk_00.mUnk_00B.mUnk_18 = source->mUnk_18;
    {
        Unk020175a8E e;
        s32 y;
        mUnk_24[index].mUnk_34.mUnk_00.mUnk_00B.mUnk_24 = source->mUnk_24;
        e = (Unk020175a8E) source->mUnk_28.mUnk_00;
        y = source->mUnk_28.mUnk_04;
        mUnk_24[index].mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_00 = e;
        mUnk_24[index].mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_04 = y;
    }
    mUnk_24[index].mUnk_0e = tag;
    mUnk_20++;
    AssignMemberIndices();
    return index;
}

s32 func_02017450(Unk02017a30 *party, Unk02017450A *source, u16 tag, s32 index) {
    s32 i;
    if (index == -1) {
        index = party->mUnk_20;
    }
    if (party->mUnk_20 == 24) {
        party->mUnk_20 = 23;
    }
    for (i = party->mUnk_20; i >= index; i--) {
        party->mUnk_24[i + 1] = party->mUnk_24[i];
    }
    func_02017fd0((Unk02017fd0 *) &party->mUnk_24[index]);
    party->mUnk_24[index].mUnk_00 = 1;
    party->mUnk_24[index].mUnk_34.mUnk_00.mUnk_00.mUnk_00 = source->mUnk_00;
    party->mUnk_24[index].mUnk_34.mUnk_00.mUnk_00.mUnk_04 = source->mUnk_04;
    party->mUnk_24[index].mUnk_34.mUnk_00.mUnk_00.mUnk_08 = source->mUnk_08;
    party->mUnk_24[index].mUnk_34.mUnk_00.mUnk_00.mUnk_0c = source->mUnk_0c;
    party->mUnk_24[index].mUnk_34.mUnk_00.mUnk_00.mUnk_18 = source->mUnk_18;
    party->mUnk_24[index].mUnk_34.mUnk_00.mUnk_00.mUnk_1c = source->mUnk_1c;
    party->mUnk_24[index].mUnk_34.mUnk_00.mUnk_00.mUnk_20 = source->mUnk_20;
    party->mUnk_24[index].mUnk_34.mUnk_00.mUnk_00.mUnk_24 = source->mUnk_24;
    party->mUnk_24[index].mUnk_34.mUnk_00.mUnk_00.mUnk_26 = source->mUnk_26;
    party->mUnk_24[index].mUnk_34.mUnk_00.mUnk_00.mUnk_28 = source->mUnk_28;
    party->mUnk_24[index].mUnk_34.mUnk_00.mUnk_00.mUnk_2a = source->mUnk_2a;
    party->mUnk_24[index].mUnk_34.mUnk_00.mUnk_00.mUnk_2c = source->mUnk_2c;
    party->mUnk_24[index].mUnk_34.mUnk_30 = 0;
    party->mUnk_24[index].mUnk_34.mUnk_31 = 0;
    party->mUnk_24[index].mUnk_0e = tag;
    party->mUnk_20++;
    party->AssignMemberIndices();
    return index;
}

s32 AddPlayerCharacter(Unk02017a30 *party, Unk02003260A *character, s32 index) {
    Unk020175a8A entry;
    u16 zeroes[6];
    s32 i;
    s32 x;
    s32 typeId;
    Unk02059db8E *r;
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
        entry.mUnk_00 = party->mUnk_00;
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
        SetCharacterHandle((Unk02003260G *) &party->mUnk_24[i].mUnk_04, character);
        ((UnkStruct_02007bc4 *) character)->vfunc_190(i);
        character->vfunc_38(party->mUnk_00);
        return i;
    }
    return 0;
}

void func_020172b4(Unk02017a30 *party, u32 index) {
    for (; index < party->mUnk_20 - 1; index++) {
        party->mUnk_24[index] = party->mUnk_24[index + 1];
    }
    func_02017fd0((Unk02017fd0 *) &party->mUnk_24[party->mUnk_20 - 1]);
    party->mUnk_20--;
    party->AssignMemberIndices();
}

void func_02017244(Unk02017a30 *party, Unk02003260A *character) {
    u32 i;
    for (i = 0; i < party->mUnk_20; i++) {
        if (func_02017b74_inline(party, i) == character) {
            func_020172b4(party, i);
            if (character->vfunc_08() == 2) {
                character->vfunc_38(-1);
                ((UnkStruct_02007bc4 *) character)->vfunc_190(0xff);
            }
            return;
        }
    }
}

void MoveMemberToIndex(Unk02017a30 *party, Unk02003260A *character, s32 targetIndex) {
    u32 i;
    Unk02017a30B swapped;
    if (targetIndex < 0 && (u32) targetIndex >= party->mUnk_20) {
        return;
    }
    for (i = 0; i < party->mUnk_20; i++) {
        if (func_02017b74_inline(party, i) == character) {
            s32 current;
            swapped.mUnk_04.mUnk_00 = 0;
            swapped.mUnk_14.mUnk_00 = 0;
            swapped.mUnk_14.mUnk_08 = 0;
            swapped.mUnk_14.mUnk_0c = 0;
            swapped.mUnk_14.mUnk_10.x = swapped.mUnk_14.mUnk_10.y = swapped.mUnk_14.mUnk_10.z = 0;
            func_02017fd0((Unk02017fd0 *) &swapped);
            current = i;
            while (targetIndex != current) {
                if (targetIndex < current) {
                    swapped = party->mUnk_24[current - 1];
                    party->mUnk_24[current - 1] = party->mUnk_24[current];
                    party->mUnk_24[current] = swapped;
                    current--;
                } else {
                    swapped = party->mUnk_24[current + 1];
                    party->mUnk_24[current + 1] = party->mUnk_24[current];
                    party->mUnk_24[current] = swapped;
                    current++;
                }
            }
            party->AssignMemberIndices();
            return;
        }
    }
}
