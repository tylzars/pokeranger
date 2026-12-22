#include "main/code_020459c4.h"
#include "main/code_020d580c.h"
#include "main/code_020d59ac.h"

#pragma thumb on

static char data_020e69b8[] = "stand_tail";
static char data_020e69a0[] = "stand_body";
static char data_020e69ac[] = "stand_neck";
static char data_020e69e4[] = "ability_tail";
static char data_020e69c4[] = "ability_body";
static char data_020e69d4[] = "ability_neck";
static char data_020e69f4[] = "stand_sebire";
static char data_020e6a04[] = "ability_sebire";
static const char *data_020e6a14[2][4] = {
    {data_020e69a0, data_020e69ac, data_020e69b8, data_020e69f4},
    {data_020e69c4, data_020e69d4, data_020e69e4, data_020e6a04},
};
static char data_020f399c[0x20];

char *func_020459c4(int a, int b) {
    func_020d59ac(data_020f399c, data_020e6a14[a][b]);
    func_020d5918(data_020f399c, "ObjDesc");
    return data_020f399c;
}
