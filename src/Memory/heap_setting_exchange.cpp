#include "Memory/heap_setting_exchange.h"

u8 ExchangeAllocFromLow(u8 *dest, u8 *source) {
    u8 old = *dest;
    *dest = *source;
    return old;
}

u8 ExchangeAlignment(u8 *dest, u8 *source) {
    u8 old = *dest;
    *dest = *source;
    return old;
}
