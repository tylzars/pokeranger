#include "main/code_02044efc.h"
#include "main/code_020450c4.h"
#include "main/code_020452c4.h"
#include "main/code_02045564.h"

#pragma thumb on

void func_02044efc(Unk02044bd4 *a, Vec3 *b) {
    Vec3 c = *b;
    u32 i;
    int j;
    c.z += 0x100;
    c.x += 0x18000;
    func_020450c4(a, &c);
    c.x -= 0x11000;
    c.z += 0x1000;
    func_020450c4(a, &c);
    c.x -= 0x3000;
    c.z -= 0x2000;
    func_020450c4(a, &c);
    c.x -= 0x4000;
    c.z += 0x1000;
    func_020450c4(a, &c);
    j = 0;
    for (i = 0; i < 2; i++) {
        func_020452c4(a);
        func_02045590((Unk02044b58 *) a, j);
    }
}
