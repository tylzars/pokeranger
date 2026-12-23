#pragma once

#include "types.h"

class Map;

class MapAccess {
public:
    MapAccess(Map *a) {
        mAccessMap = a;
    }

    /* 00 */ Map *mAccessMap;
};
