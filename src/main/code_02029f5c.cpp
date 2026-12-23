#include "main/code_02029f5c.h"
#include "main/code_0202a460.h"
#include "main/code_0202a9d0.h"
#include "main/code_0202aa40.h"

#pragma thumb off

// Parking moves a sprite to a list that is neither updated nor drawn; one that stays linked only gets the flag.
void SetObjParked(Obj *obj, BOOL parked) {
    Obj **head;
    if (parked != 0) {
        if ((obj->mFlags & OBJ_FLAG_PARKED) == 0 && (obj->mFlags & OBJ_FLAG_STAY_LINKED) == 0) {
            UnlinkObj(obj);
            if ((obj->mFlags & OBJ_FLAG_LINK_AT_TAIL) != 0) {
                head = GetParkedObjHead(obj);
                LinkObjAtTail(obj, head, GetParkedObjTail(obj));
            } else {
                head = GetParkedObjHead(obj);
                LinkObjAtHead(obj, head, GetParkedObjTail(obj));
            }
        }
        obj->mFlags = obj->mFlags | OBJ_FLAG_PARKED;
    } else {
        if ((obj->mFlags & OBJ_FLAG_PARKED) != 0 && (obj->mFlags & OBJ_FLAG_STAY_LINKED) == 0) {
            UnlinkObj(obj);
            if ((obj->mFlags & OBJ_FLAG_LINK_AT_TAIL) != 0) {
                head = GetObjHead(obj);
                LinkObjAtTail(obj, head, GetObjTail(obj));
            } else {
                head = GetObjHead(obj);
                LinkObjAtHead(obj, head, GetObjTail(obj));
            }
        }
        obj->mFlags = obj->mFlags & ~OBJ_FLAG_PARKED;
    }
}
