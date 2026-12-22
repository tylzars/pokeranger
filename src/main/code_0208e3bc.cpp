#include "main/code_0208e3bc.h"
#include "main/code_0208e160.h"
#include "main/code_0207dae0.h"
#include "main/code_0208f8c8.h"
#include "main/code_02003260.h"

#pragma thumb on

inline CursorObjBase::~CursorObjBase() {}

Unk0207e554D *func_0208e404(Unk0207e554D *a) {
    a->mUnk_00 = data_020e88e4;
    TouchShadowObj *p = a->mUnk_84;
    if (p != 0) {
        if (p != 0) {
            p->vfunc_04();
        }
        a->mUnk_84 = 0;
    }
    ((CursorObjBase *) ((u8 *) a + 4))->CursorObjBase::~CursorObjBase();
    return a;
}

Unk0207e554D *func_0208e3bc(Unk0207e554D *a) {
    a->mUnk_00 = data_020e88e4;
    TouchShadowObj *p = a->mUnk_84;
    if (p != 0) {
        if (p != 0) {
            p->vfunc_04();
        }
        a->mUnk_84 = 0;
    }
    ((CursorObjBase *) ((u8 *) a + 4))->CursorObjBase::~CursorObjBase();
    ::operator delete(a);
    return a;
}
