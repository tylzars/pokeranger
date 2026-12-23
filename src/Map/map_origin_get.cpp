#include "Map/map_origin_get.h"
#include "Map/map.h"

Vec3 GetMapOrigin(Map **map) {
    return (*map)->mOrigin;
}
