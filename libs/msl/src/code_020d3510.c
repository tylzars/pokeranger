#include "code_020d3510.h"
#include "code_020d3544.h"

int sprintf(char *buf, const char *fmt, ...) {
    return func_020d3544(buf, -1, fmt, (u8 *) (((int) &fmt & ~3) + 4));
}
