#include "code_020c1734.h"
#include "code_020c1504.h"
#include "code_020c1504.h"

s32 DivideFixed(s32 numer, s32 denom) {
    FX_DivAsync(numer, denom);
    return FX_GetDivResult();
}
