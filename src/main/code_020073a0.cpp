#include "main/code_020073a0.h"
#include "main/code_02007354.h"
#include "main/code_020071b0.h"

#pragma thumb off

s32 data_020f1890;
s32 data_020f188c;
ZSort *data_020f1894;

void AddZSort(ZSort *entry) {
    ZSort *prev;
    ZSort *next;
    ZSort *head;
    s32 posX;

    RemoveZSort(entry);
    prev = NULL;
    next = data_020f1894;
    while (next != NULL) {
        if (entry->mUnk_28 < next->mUnk_28) {
            break;
        }
        prev = next;
        next = next->mUnk_04;
    }
    posX = entry->vfunc_08()->x;
    head = data_020f1894;
    if (head == NULL) {
        data_020f188c = posX;
        data_020f1890 = posX;
    } else {
        if (data_020f1890 > posX) {
            data_020f1890 = posX;
        }
        if (data_020f188c < posX) {
            data_020f188c = posX;
        }
    }
    if (prev == NULL) {
        entry->mUnk_04 = head;
        entry->mUnk_08 = NULL;
        data_020f1894 = entry;
    } else {
        entry->mUnk_04 = prev->mUnk_04;
        entry->mUnk_08 = prev;
        prev->mUnk_04 = entry;
        if (entry->mUnk_04 != NULL) {
            entry->mUnk_04->mUnk_08 = entry;
        }
    }
}
