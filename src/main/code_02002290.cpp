#include "main/code_02002290.h"
#include "main/code_02002398.h"

#pragma thumb on

BOOL Character::HasTargetPoint() {
    return FALSE;
}

Vec3 Character::GetReactionPointOffset(s32 listId) {
    return *GetPosition();
}

Vec3 Character::GetReactionPoint(s32 listId) {
    return *GetPosition();
}

void Character::GetStoredOrPlayerDirection(Vec3 *direction, s32 *scale) {}

BOOL Character::IsCaptured() {
    return FALSE;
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

s32 Character::GetReactionValue(s32 listId) {
    return 0;
}

BOOL Character::ShouldDoFieldAction(Character *object) {
    return TRUE;
}

BOOL Character::HasFinishedForcedLeave() {
    return TRUE;
}

BOOL Character::StartForcedLeaveWithEffect() {
    return TRUE;
}

BOOL Character::StartForcedLeave() {
    return TRUE;
}

BOOL Character::TryStartReaction(s32 listId, s32 amount, s32 playerIndex) {
    return FALSE;
}

s32 Character::CheckRequirement(s32 entryId, u32 amount, s32 includeSingle) {
    return 0;
}

BOOL Character::IsActionPending() {
    return FALSE;
}

BOOL Character::HasFinishedApproachAction() {
    return TRUE;
}

BOOL Character::IsTriggeredByPlayer() {
    return FALSE;
}

BOOL Character::StartApproachAction() {
    return FALSE;
}

BOOL Character::CancelApproach() {
    return TRUE;
}

BOOL Character::HasFinishedApproach() {
    return TRUE;
}

BOOL Character::StartApproach(Character *target, s32 slotIndex) {
    return FALSE;
}

s32 Character::GetWazaLevel() {
    return 1;
}

u32 Character::GetWazaKind() {
    return 0;
}

BOOL Character::TryEnterState(s32 state) {
    return FALSE;
}

void Character::SetCharacterPartyIndex(s32 partyIndex) {}

s32 Character::GetCharacterPartyIndex() {
    return 1;
}

s32 Character::GetNameNo() {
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
