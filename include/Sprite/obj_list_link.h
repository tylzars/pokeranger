#pragma once

#include "types.h"
#include "Sprite/obj_list_vram_search.h"

void LinkObjAtTail(Obj *obj, Obj **head, Obj **tail);
void LinkObjAtHead(Obj *obj, Obj **head, Obj **tail);
