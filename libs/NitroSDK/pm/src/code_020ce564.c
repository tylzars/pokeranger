#include "code_020ce564.h"
#include "code_020ce5a0.h"
#include "code_020ceb20.h"

u32 func_020ce564(u32 a, u32 b) {
    u32 c;
    u32 d;

    d = PM_SetBackLightAsync(a, b, PMi_DummyCallback, &c);
    if (d != 0) {
        return d;
    }
    PMi_WaitBusy();
    return c;
}
