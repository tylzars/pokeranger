#include "main/code_02028004.h"
#include "main/code_02022808.h"

#pragma thumb on

LineFlash *func_02028020(LineFlash *a) {
    a->LineFlash::~LineFlash();
    ::operator delete(a);
    return a;
}

Anchor *func_02028004(Anchor *a) {
    a->Anchor::~Anchor();
    ::operator delete(a);
    return a;
}
