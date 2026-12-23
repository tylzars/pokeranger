#include "Sprite/obj_mgr_construct.h"
#include "Mode/mode_mgr_classes.h"
#include "Graphics/obj_chars_vram_mgr.h"
#include "Graphics/obj_palette_vram_mgr.h"
#include "Sprite/obj_staging_words.h"
#include "Script/script_commands.h"

ObjMainMgr *gObjMainMgr;

#pragma thumb off

ObjMainMgr::ObjMainMgr(s32 vramSize) : ObjMgrBase(vramSize) {
    gObjMainMgr = this;
}

ObjSubMgr::ObjSubMgr(s32 vramSize) : ObjMgrBase(vramSize) {
    gObjSubMgr = this;
}
