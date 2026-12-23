#pragma once

#include "types.h"
#include "main/code_02007048.h"

typedef Billboard Unk02007010;

void ResetBillboardColors(Unk02007010 *billboard);
void SetBillboardPosition(Billboard &billboard, const Vec3 &position);
