#include "Memory/heap_setting_exchange.h"

u8 ExchangeSecondByte(u8 *dest, u8 *source) {
    u8 old = *dest;
    *dest = *source;
    return old;
}

u8 ExchangeFirstByte(u8 *dest, u8 *source) {
    u8 old = *dest;
    *dest = *source;
    return old;
}
