#pragma once

#include "types.h"
#include "Map/map.h"

BOOL IsPointInCurrentView(Vec3 *point);

BOOL IsPointInMapView(Map *map, Vec3 *point);
