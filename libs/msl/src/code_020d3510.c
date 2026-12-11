#include "code_020d3510.h"

int func_020d3544(char *buf, u32 size, const char *fmt, char *va);

int sprintf(char *buf, const char *fmt, ...) {
    return func_020d3544(buf, -1, fmt, (char *) (((int) &fmt & ~3) + 4));
}
