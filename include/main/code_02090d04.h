#pragma once

#include "types.h"
#include "main/code_02092d04.h"
#include "main/code_02090a0c.h"
#include "main/code_0200405c.h"
#include "main/code_02047210.h"
#include "main/code_020346f0.h"
#include "main/code_020921a4.h"

struct Unk02090d04B {
    /* 0x00 */ u8 pad_00[0x48];
    /* 0x48 */ u32 mUnk_48;
};

void DrawAllYakumonoShadows(Unk020519ccF *list);
void DrawAllYakumono(Unk020519ccF *list);
void AnimateAllYakumono(Unk020519ccF *list);
void AdvanceAllYakumono(Unk020519ccF *list);
void ReleaseYakumonoAbility(Yakumono *yakumono);
void FinishYakumonoAbility(Yakumono *yakumono, Character *user);
BOOL IsYakumonoAbilityDone(Yakumono *yakumono);
void StartYakumonoAbility(Yakumono *yakumono, Character *user);
Vec3 InitYakumonoAbility(Yakumono *yakumono, UnkStruct_020346f0 *pokemon);
BOOL RestoreYakumonoCells(Yakumono *yakumono);
