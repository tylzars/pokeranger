#include "code_020ce6d4.h"
#include "code_020ce710.h"
#include "code_020ceb20.h"

u32 WriteRegister(u16 a, u16 b) {
    u32 c;
    u32 d;

    d = PMi_WriteRegisterAsync(a, b, PMi_DummyCallback, &c);
    if (d != 0) {
        return d;
    }
    PMi_WaitBusy();
    return c;
}
