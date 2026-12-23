#pragma once

#include "types.h"
#include "Character/character_mgr.h"
#include "Math/vector_arithmetic.h"

struct HitArea;
struct ObjDescEntry;

// Motion numbers of the player.
#define PLAYER_MOTION_STAND 1
#define PLAYER_MOTION_WALK 3
#define PLAYER_MOTION_RUN 4
#define PLAYER_MOTION_DAMAGE 5
#define PLAYER_MOTION_FALL 6
#define PLAYER_MOTION_FLY 7
#define PLAYER_MOTION_LADDER 8
#define PLAYER_MOTION_LANDING 11
#define PLAYER_MOTION_RIDE_WALK 15
#define PLAYER_MOTION_SLEEP 17
#define PLAYER_MOTION_POSE 18
#define PLAYER_MOTION_CATCH 22
#define PLAYER_MOTION_HOVER 23
