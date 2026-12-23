#include "main/code_0202a088.h"
#include "main/code_0202a460.h"
#include "main/code_0202aa40.h"
#include "main/code_0202a9d0.h"
#include "main/code_020297c0.h"

#pragma thumb off

void SetObjDesc(Obj *obj, u8 *desc, u32 paletteCount, BOOL upload) {
    Obj **head;

    if (obj->mDesc == NULL) {
        UnlinkObj(obj);
        if (obj->mFlags & OBJ_FLAG_LINK_AT_TAIL) {
            head = GetObjHead(obj);
            LinkObjAtTail(obj, head, GetObjTail(obj));
        } else {
            head = GetObjHead(obj);
            LinkObjAtHead(obj, head, GetObjTail(obj));
        }
    }
    if (obj->mFlags & OBJ_FLAG_SUB_SCREEN) {
        SetSubObjDesc(obj, desc, paletteCount, upload);
    } else {
        SetMainObjDesc(obj, desc, paletteCount, upload);
    }
}
