#pragma once

#include "types.h"

struct Unk02003260A;
struct Unk02017450A;
struct Unk020175a8A;
struct Party;
struct Unk020f398cB;

struct Unk02040018E;

void MoveMemberToIndex(Party *party, Unk02003260A *character, s32 targetIndex);
void RemoveMemberCharacter(Party *party, Unk02003260A *character);
void RemoveMemberAt(Party *party, u32 index);
s32 AddPlayerCharacter(Party *party, Unk02003260A *character, s32 index);
s32 InsertPokemonMember(Party *party, Unk02017450A *source, u16 tag, s32 index);
s32 func_020176e4(Party *party);
void func_02017708(Party *party, Unk02003260A *character, s32 enabled);
void func_0201772c(Party *a, s32 b, s32 c);
s32 func_02017794(Party *party, Unk02003260A *character);
s32 func_020177fc(Party *party, u32 index);
s32 func_020178b8(Unk02003260A *a);
s32 func_020178c4(Party *party);
s32 CountPokemonMembers(Party *party);
s32 func_02017984(Party *party);

struct Unk020f398cC;

typedef struct Unk020f398c {
    Unk020f398cC *func_ov002_0210612c(s32 b);
    /* 00 */ Unk020f398cB *mUnk_00;
    /* 04 */ void *mUnk_04;
    /* 08 */ u8 *mUnk_08;
    /* 0c */ void *mUnk_0c;
} Unk020f398c;

extern Unk020f398c *data_020f398c;
