#pragma once

#include "types.h"

struct Vec3Result : Vec3 {
    Vec3Result() {}
};

class MapCamera;

Vec3Result GetCameraLookAt(MapCamera *camera);

#include "main/code_02003260.h"

Vec3Result GetCameraLookAtInMap(MapCamera *camera, Map *map);
