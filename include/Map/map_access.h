#pragma once

#include "types.h"

class Map;

class MapAccess {
public:
    MapAccess(Map *map) {
        mAccessMap = map;
    }

    /* 00 */ Map *mAccessMap;
};
