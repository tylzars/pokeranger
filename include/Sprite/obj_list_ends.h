#pragma once

#include "types.h"
#include "Sprite/obj_mgr_bits.h"

Obj **GetObjTail(Obj *obj);
Obj **GetParkedObjTail(Obj *obj);
Obj **GetObjHead(Obj *obj);
Obj **GetParkedObjHead(Obj *obj);
