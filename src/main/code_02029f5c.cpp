#include "main/code_02029f5c.h"
#include "main/code_0202a460.h"
#include "main/code_0202a9d0.h"
#include "main/code_0202aa40.h"

#pragma thumb off

// Parking moves a sprite to a list that is neither updated nor drawn; one that stays linked only gets the flag.
void func_02029f5c(Obj *obj, s32 parked) {
    Obj **head;
    if (parked != 0) {
        if ((obj->mUnk_28 & 1) == 0 && (obj->mUnk_28 & 0x2000) == 0) {
            func_0202a938(obj);
            if ((obj->mUnk_28 & 0x800) != 0) {
                head = GetParkedObjHead(obj);
                LinkObjAtTail(obj, head, GetParkedObjTail(obj));
            } else {
                head = GetParkedObjHead(obj);
                LinkObjAtHead(obj, head, GetParkedObjTail(obj));
            }
        }
        obj->mUnk_28 = obj->mUnk_28 | 1;
    } else {
        if ((obj->mUnk_28 & 1) != 0 && (obj->mUnk_28 & 0x2000) == 0) {
            func_0202a938(obj);
            if ((obj->mUnk_28 & 0x800) != 0) {
                head = GetObjHead(obj);
                LinkObjAtTail(obj, head, GetObjTail(obj));
            } else {
                head = GetObjHead(obj);
                LinkObjAtHead(obj, head, GetObjTail(obj));
            }
        }
        obj->mUnk_28 = obj->mUnk_28 & ~1;
    }
}
