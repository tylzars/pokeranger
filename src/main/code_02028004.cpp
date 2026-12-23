#include "main/code_02028004.h"
#include "main/code_02022808.h"

#pragma thumb on

LineFlash *DeleteLineFlash(LineFlash *flash) {
    flash->LineFlash::~LineFlash();
    ::operator delete(flash);
    return flash;
}

Anchor *DeleteAnchor(Anchor *anchor) {
    anchor->Anchor::~Anchor();
    ::operator delete(anchor);
    return anchor;
}
