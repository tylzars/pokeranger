#include "main/code_0202a088.h"
#include "main/code_0202a460.h"
#include "main/code_0202aa40.h"
#include "main/code_0202a9d0.h"
#include "main/code_020297c0.h"

#pragma thumb off

void func_0202a088(Obj *obj, s32 desc, u32 paletteCount, s32 upload) {
    Obj **head;

    if (obj->mUnk_1c == 0) {
        func_0202a938(obj);
        if (obj->mUnk_28 & 0x800) {
            head = GetObjHead(obj);
            LinkObjAtTail(obj, head, GetObjTail(obj));
        } else {
            head = GetObjHead(obj);
            LinkObjAtHead(obj, head, GetObjTail(obj));
        }
    }
    if (obj->mUnk_28 & 0x20) {
        SetSubObjDesc(obj, desc, paletteCount, upload);
    } else {
        SetMainObjDesc(obj, desc, paletteCount, upload);
    }
}
