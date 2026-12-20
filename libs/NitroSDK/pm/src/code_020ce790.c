#include "code_020ce790.h"
#include "code_020ce7cc.h"
#include "code_020ceb20.h"

u32 func_020ce790(u16 a, u16 *b) {
    u32 c;
    u32 d;

    d = PMi_ReadRegisterAsync(a, b, PMi_DummyCallback, &c);
    if (d != 0) {
        return d;
    }
    PMi_WaitBusy();
    return c;
}
