#include "main/code_0208e180.h"
#include "main/code_0208e160.h"
#include "main/code_0208f8c8.h"
#include "main/code_0208fc40.h"

#pragma thumb on

inline CursorObjBase::~CursorObjBase() {}

CursorObjBase *func_0208e19c(CursorObjBase *a) {
    TouchShadowObj *p = a->mUnk_80;
    if (p != 0) {
        if (p != 0) {
            p->vfunc_04();
        }
        a->mUnk_80 = 0;
    }
    a->CursorObjBase::~CursorObjBase();
    return a;
}

TouchShadowObj::~TouchShadowObj() {}
