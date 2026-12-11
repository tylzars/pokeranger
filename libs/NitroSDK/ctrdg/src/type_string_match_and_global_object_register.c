#include "type_string_match_and_global_object_register.h"

extern Unk020da984 *gGlobalDestructorChain;

void __register_global_object(u32 a, u32 b, Unk020da984 *c) {
    c->mUnk_00 = gGlobalDestructorChain;
    c->mUnk_04 = b;
    c->mUnk_08 = a;
    gGlobalDestructorChain = c;
}
