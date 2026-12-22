#include "code_020c1734.h"
#include "code_020c1504.h"
#include "code_020c1504.h"

s32 DivideFixed(s32 a, s32 b) {
    FX_DivAsync(a, b);
    return FX_GetDivResult();
}
