#include "main/code_0202c370.h"
#include "main/code_0202ad04.h"
#include "main/code_02003260.h"

#pragma thumb off

void *func_0202c3cc(void *a) {
    *(const void **) a = data_020e64dc;
    data_020f3988 = 0;
    *(const void **) a = data_020e6500;
    ::operator delete(a);
    return a;
}

void func_0202c3a0(void *a) {
    *(const void **) a = data_020e64dc;
    data_020f3988 = 0;
    *(const void **) a = data_020e6500;
}

void *func_0202c380(void *a) {
    *(const void **) a = data_020e6500;
    ::operator delete(a);
    return a;
}

void func_0202c370(void *a) {
    *(const void **) a = data_020e6500;
}
