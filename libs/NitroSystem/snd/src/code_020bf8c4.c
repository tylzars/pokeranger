#include "code_020bf8c4.h"
#include "code_020c071c.h"
#include "code_020c6418.h"
#include "code_020c6e34.h"
#include "code_020c6ea4.h"
#include "main/unk_c_types.h"

void func_020bfaf0(void);

void func_020bf8c4(void *a) {
    Unk020f5ab0 *p = a;
    LoadCommand *c;

    for (;;) {
        func_020c6418(&p->mUnk_494);
        for (;;) {
            func_020c6ea4(&p->mUnk_498);
            c = func_020c0768(&p->mUnk_4ac);
            if (c == 0) {
                func_020c6e34(&p->mUnk_498);
                break;
            }
            func_020bfaf0();
            FreeCommandBuffer(c);
            func_020c6e34(&p->mUnk_498);
        }
    }
}
