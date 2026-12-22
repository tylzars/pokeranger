#include "main/code_02066e28.h"
#include "main/code_0203e94c.h"
#include "main/code_02041a28.h"
#include "main/code_02041ab0.h"
#include "main/code_02041b14.h"
#include "main/code_02041bf4.h"
#include "main/code_0204186c.h"
#include "main/code_0204198c.h"
#include "main/code_02042acc.h"
#include "main/code_0206e858.h"
#include "main/code_0206efd8.h"
#include "main/code_02067cc0.h"
#include "main/code_0206b4ac.h"

void UnkStruct_020346f0::func_0203e94c() {
    PolygonEffect *p;
    PolygonEffect *q;
    Unk0206a318B *r;
    func_02042acc();
    p = mUnk_610.mUnk_00;
    if (!(p != NULL && mUnk_610.mUnk_04 == p->mUnk_30 && p->mUnk_34 != 0)) {
        p = NULL;
    }
    if (p != NULL) {
        func_02067cc0(&mUnk_610);
        q = NULL;
        mUnk_610.mUnk_00 = q;
        if (q != NULL) {
            mUnk_610.mUnk_04 = q->mUnk_30;
        } else {
            mUnk_610.mUnk_04 = 0;
        }
    }
    if (func_0206efd8(&mUnk_56c) != 0) {
        func_0206e858((Unk0206b4acB *) &mUnk_56c);
        r = NULL;
        mUnk_56c.mUnk_00 = r;
        if (r != NULL) {
            mUnk_56c.mUnk_04 = r->mUnk_4c;
        } else {
            mUnk_56c.mUnk_04 = 0;
        }
    }
    func_02041bf4(0);
    func_02041b14(0);
    func_02041ab0(0);
    func_02041a28(0);
    func_0204198c(0);
    func_020418e0(0);
    func_0204186c(0);
    mUnk_2b7 &= ~1;
}
