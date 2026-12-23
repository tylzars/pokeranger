#pragma once

#include "types.h"

static inline const s32 &Min(const s32 &first, const s32 &second) {
    return first < second ? first : second;
}

static inline const s32 &Max(const s32 &first, const s32 &second) {
    return first < second ? second : first;
}
