#include "code_020ce440.h"
#include "code_020ce790.h"

u32 GetAmplifier(u32 *status) {
    u16 value;
    u32 result;

    result = ReadRegister(2, &value);
    if (result != 0) {
        return result;
    }
    if (status != 0) {
        *status = value;
    }
    return result;
}
