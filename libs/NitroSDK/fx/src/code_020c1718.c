#include "code_020c1718.h"
#include "code_020c1504.h"

s32 InvertFixed(s32 a) {
    FX_InvAsync(a);
    return FX_GetDivResult();
}
