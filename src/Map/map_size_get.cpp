#include "Map/map_size_get.h"
#include "Map/map.h"

#pragma thumb on

Vec3 GetMapSize(Map **map) {
    return (*map)->mSize;
}
