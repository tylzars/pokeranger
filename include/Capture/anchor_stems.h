#pragma once

#include "types.h"

inline char *GetAnchorStem(s32 type) {
    static char *gAnchorStems[17] = {
        "normal", "kakutou", "doku",  "jimen", "hikou", "musi", "iwa",    "normal", "normal",
        "honoo",  "mizu",    "denki", "kusa",  "koori", "esp",  "normal", "aku",
    };
    return gAnchorStems[type];
}
