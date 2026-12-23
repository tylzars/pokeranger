#include "main/code_02006fc8.h"

#pragma thumb off

void SetBillboardColor(void *billboard, u16 color) {
    ((Unk02006fc8 *) billboard)->mColor = color;
}
