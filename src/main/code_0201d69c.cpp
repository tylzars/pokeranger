#include "main/code_0201d69c.h"
#include "main/code_02029284.h"

// A class of this file whose code is not in the game: only the type records of its bases and its copies of Obj's inline
// functions are left. Its name and its constructor's body are not known.
class UnusedObj : public ObjBase {
public:
    UnusedObj();
};

UnusedObj::UnusedObj() : ObjBase(0, 0) {}

#pragma thumb off

BgHandle::BgHandle() {
    mIsRegistered = FALSE;
    mIsSetUp = FALSE;
    mBg = -1;
    mPriority = 0x1000;
}
