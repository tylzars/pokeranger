#pragma once

#include "types.h"
#include "Character/spawns_from_character.h"

ScreenPoint GetMapScreenPosition(Map **map, Vec3 *position);

Vec3 GetMapSize(Map **map);

Vec3 GetMapOrigin(Map **map);
