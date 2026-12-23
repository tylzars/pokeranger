#pragma once

#include "types.h"

class Character;
struct CharacterMgr;
// SetAllWaitControls flag: leaves characters of kind 4 alone.
#define WAIT_CONTROLS_SKIP_KIND4 1
// SetAllWaitControls flag: leaves characters that have a control alone.
#define WAIT_CONTROLS_SKIP_CONTROLLED 2

extern u8 data_020e4a10[];
extern u8 data_020e4aa0[];
extern u8 data_020e4ad0[];

void SetRunCurveControl(CharacterMgr *mgr, Character *character, s32 heading, s32 endHeading, s32 curveDelay);
void SetRunPointsControl(CharacterMgr *mgr, Character *character, s32 firstPoint, s32 endPoint);
void SetRunSpeedControl(CharacterMgr *mgr, Character *character, Vec3 *goal, s32 runSpeed);
void SetRunControl(CharacterMgr *mgr, Character *character, Vec3 *goal);
void SetWalkPointsControl(CharacterMgr *mgr, Character *character, s32 firstPoint, s32 endPoint);
void SetWalkControl(CharacterMgr *mgr, Character *character, Vec3 *goal);
void SetTurnToCharacterControl(CharacterMgr *mgr, Character *character, Character *target, s32 turnPerFrame);
void SetKeepTurnedControl(CharacterMgr *mgr, Character *character, Character *target, s32 turnPerFrame);
void SetTurnControl(CharacterMgr *mgr, Character *character, s32 heading, s32 turnPerFrame);
void SetAllWaitControls(CharacterMgr *mgr, u32 flags);
