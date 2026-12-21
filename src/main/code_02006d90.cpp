#include "main/code_02006d90.h"
#include "main/code_020b6480.h"
#include "main/code_02007048.h"

#pragma thumb on

Vec3 *Unk02007048::vfunc_08() {
    return (Vec3 *) &mUnk_4c;
}

// non-matching: size: the delete-call destructor copy emitted by this definition is Thumb and 0x2c bytes where the ARM
// copy at its address is 0x3c bytes; the Thumb copy without the call matches
Unk02007048::~Unk02007048() {
    func_020b6480(&mUnk_8c);
    func_020b6480((Unk02007558 *) &mUnk_3c);
}
