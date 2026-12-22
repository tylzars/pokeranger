#include "main/code_02066ea4.h"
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

void func_0203e94c(UnkStruct_020346f0 *a) {
    PolygonEffect *p;
    PolygonEffect *q;
    Unk0206a318B *r;
    func_02042acc(a);
    p = a->mUnk_610.mUnk_00;
    if (!(p != 0 && a->mUnk_610.mUnk_04 == p->mUnk_30 && p->mUnk_34 != 0)) {
        p = 0;
    }
    if (p != 0) {
        func_02067cc0(&a->mUnk_610);
        q = 0;
        a->mUnk_610.mUnk_00 = q;
        if (q != 0) {
            a->mUnk_610.mUnk_04 = q->mUnk_30;
        } else {
            a->mUnk_610.mUnk_04 = 0;
        }
    }
    if (func_0206efd8(&a->mUnk_56c) != 0) {
        func_0206e858((Unk0206b4acB *) &a->mUnk_56c);
        r = 0;
        a->mUnk_56c.mUnk_00 = r;
        if (r != 0) {
            a->mUnk_56c.mUnk_04 = r->mUnk_4c;
        } else {
            a->mUnk_56c.mUnk_04 = 0;
        }
    }
    func_02041bf4(a, 0);
    func_02041b14(a, 0);
    func_02041ab0(a, 0);
    func_02041a28(a, 0);
    func_0204198c(a, 0);
    func_020418e0(a, 0);
    func_0204186c(a, 0);
    a->mUnk_2b7 &= ~1;
}
