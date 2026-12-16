#include "main/code_02006d54.h"
#include "main/code_020b6480.h"

#pragma thumb off

// non-matching: size: the second destructor copy emitted by this definition is ARM and 0x34 bytes where the Thumb copy
// at its address is 0x28 bytes; the delete-call copy matches
Unk02007048::~Unk02007048() {
    func_020b6480(&mUnk_8c);
    func_020b6480((Unk02007558 *) &mUnk_3c);
}
