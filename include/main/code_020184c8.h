#pragma once

#include "types.h"
#include "main/code_02017a30.h"

struct SaveData;

void SaveParty(Party *party, SaveData *save);
void SetupStartMembers(Party *party, s32 withPartner);
void InitParty(Party *party, s32 playerIndex);
