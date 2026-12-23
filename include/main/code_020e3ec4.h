#pragma once

#include "types.h"

inline char *func_020e3ec4_inline(s32 a) {
    static char *gAnchorStems[17] = {
        "normal", "kakutou", "doku",  "jimen", "hikou", "musi", "iwa",    "normal", "normal",
        "honoo",  "mizu",    "denki", "kusa",  "koori", "esp",  "normal", "aku",
    };
    return gAnchorStems[a];
}
