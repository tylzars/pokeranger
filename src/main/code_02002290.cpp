#include "main/code_02002290.h"
#include "main/code_02002398.h"

#pragma thumb on

BOOL Character::HasTargetPoint() {
    return FALSE;
}

Vec3 Character::GetReactionPointOffset(s32 a) {
    return *GetPosition();
}

Vec3 Character::GetReactionPoint(s32 a) {
    return *GetPosition();
}

void Character::func_02002350(Vec3 *a, s32 *b) {}

s32 Character::IsCaptured() {
    return 0;
}

s32 Character::GetLineTypeExtraValue() {
    return 0;
}

s32 Character::GetLineTypeValue() {
    return 0;
}

u32 Character::GetLineType() {
    return 0;
}

s32 Character::GetReactionValue(s32 a) {
    return 0;
}

s32 Character::func_02002338(Character *target) {
    return 1;
}

BOOL Character::func_02002334() {
    return TRUE;
}

BOOL Character::func_02002330() {
    return TRUE;
}

BOOL Character::func_0200232c() {
    return TRUE;
}

BOOL Character::TryStartReaction(s32 a, s32 b, s32 c) {
    return FALSE;
}

s32 Character::CheckRequirement(s32 a, u32 b, s32 c) {
    return 0;
}

s32 Character::IsActionPending() {
    return 0;
}

BOOL Character::func_0200231c() {
    return TRUE;
}

BOOL Character::IsTriggeredByPlayer() {
    return FALSE;
}

BOOL Character::func_02002314() {
    return FALSE;
}

BOOL Character::func_02002310() {
    return TRUE;
}

BOOL Character::func_0200230c() {
    return TRUE;
}

s32 Character::func_02002308(Character *target, s32 slotIndex) {
    return 0;
}

s32 Character::GetWazaLevel() {
    return 1;
}

u32 Character::GetWazaKind() {
    return 0;
}

s32 Character::TryEnterState(s32 state) {
    return 0;
}

void Character::SetCharacterPartyIndex(s32 a) {}

s32 Character::GetCharacterPartyIndex() {
    return 1;
}

s32 Character::GetSpeciesNo() {
    return 0;
}

s32 Character::GetSpawnMapId() {
    return 0;
}

s32 Character::GetSpawnId() {
    return -1;
}

s32 Character::GetPlayerKind() {
    return 2;
}

s32 Character::GetZukanNo() {
    return GetNoInKind();
}

s32 Character::GetNoInKind() {
    return 0;
}

s32 Character::GetShownId() {
    return GetCharacterId();
}

s32 Character::GetSpeciesId() {
    return GetCharacterId();
}

s32 Character::GetCharacterId() {
    return -1;
}

s32 Character::GetShownKind() {
    return GetCharacterKind();
}

s32 Character::GetCharacterKind() {
    return 0;
}

#pragma thumb off
