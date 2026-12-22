#include "main/code_0202c330.h"
#include "main/code_0202ad04.h"

#pragma thumb off

Bg **GetBgListHead(Bg *background) {
    return (Bg **) ((u8 *) data_020f3988 + 4);
}

void AddBgToList(Bg *background, Bg **head) {
    if (*head != NULL) {
        (*head)->mPrev = background;
        background->mNext = *head;
    } else {
        background->mNext = NULL;
    }
    background->mPrev = NULL;
    *head = background;
}
