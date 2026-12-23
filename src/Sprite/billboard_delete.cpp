#include "Sprite/billboard_delete.h"
#include "Sprite/billboard.h"

#pragma thumb off

inline Billboard::~Billboard() {}

static void DeleteBillboard(Billboard *billboard) {
    delete billboard;
}
