#pragma once

#include "types.h"

struct Vec3Result : Vec3 {
    Vec3Result() {}
};

class MapCamera;

Vec3Result GetCameraLookAt(MapCamera *camera);

#include "Character/character_mgr.h"

Vec3Result GetCameraLookAtInMap(MapCamera *camera, Map *map);
