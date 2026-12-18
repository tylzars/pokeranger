#include "code_020c0830.h"
#include "code_020bf8c4.h"
#include "code_020c64f4.h"
#include "code_020c6f30.h"
#include "linked_list_init.h"
#include "thread_scheduler_2.h"

void func_020c0830(Unk020f5ab0 *a, u32 b) {
    func_020c64f4(&a->mUnk_00, func_020bf8c4, a, &a->mUnk_494, 0x400, b);
    NNS_FndInitList(&a->mUnk_4ac, 0);
    func_020c6f30(&a->mUnk_498);
    a->mUnk_494 = 0;
    OS_WakeupThreadDirect(&a->mUnk_00);
}
