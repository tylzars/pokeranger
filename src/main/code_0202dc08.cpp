#include "main/code_0202dc08.h"
#include "main/code_0202dee8.h"
#include "main/code_0202df28.h"
#include "main/code_020346f0.h"
#include "main/code_0206549c.h"
#include "main/code_0202e1d0.h"
#include "main/code_0202decc.h"
#include "main/code_0202dea0.h"
#include "main/code_0202de84.h"
#include "main/code_0202c42c.h"
#include "main/code_0202de68.h"
#include "main/code_0202de3c.h"
#include "main/code_0202cb30.h"
#include "main/code_0202de20.h"
#include "main/code_0202de04.h"
#include "main/code_0202dbec.h"
#include "main/code_0202d20c.h"

#pragma thumb off
void UnkStruct_0202dbec::func_0202ddb8(UnkStruct_0202dbec *b) {
    if (data_020f3994 == 0) {
        return;
    }
    if (data_020f3994 == this) {
        data_020f3994 = b;
    } else {
        mUnk_04->mUnk_08 = b;
        b->mUnk_04 = mUnk_04;
    }
    b->mUnk_08 = this;
    mUnk_04 = b;
    data_020f3990++;
}

void UnkStruct_0202dbec::func_0202dd28() {
    UnkStruct_0202dbec *p;
    if (mUnk_04 == 0) {
        p = mUnk_08;
        data_020f3994 = p;
        if (p != 0) {
            p->mUnk_04 = 0;
        }
    } else {
        mUnk_04->mUnk_08 = mUnk_08;
    }
    if (mUnk_08 == 0) {
        p = mUnk_04;
        data_020f3998 = p;
        if (p != 0) {
            p->mUnk_08 = 0;
        }
    } else {
        mUnk_08->mUnk_04 = mUnk_04;
    }
    mUnk_04 = mUnk_08 = 0;
    data_020f3990--;
}

void UnkStruct_0202dbec::func_0202dcd4() {
    if (data_020f3994 == 0) {
        data_020f3994 = this;
        data_020f3998 = this;
    } else {
        mUnk_04 = data_020f3998;
        data_020f3998->mUnk_08 = this;
        data_020f3998 = this;
    }
    data_020f3990++;
}

void UnkStruct_0202dbec::func_0202dc8c() {
    if (data_020f3994 != 0) {
        mUnk_08 = data_020f3994;
        data_020f3994->mUnk_04 = this;
        data_020f3994 = this;
    } else {
        data_020f3994 = this;
        data_020f3998 = this;
    }
    data_020f3990++;
}

void *UnkStruct_0202dbec::func_0202dc7c() {
    u8 *p = (u8 *) mUnk_08;
    if (p != 0) {
        p -= 0x480;
    }
    return p;
}

void *UnkStruct_0202dbec::func_0202dc6c() {
    u8 *p = (u8 *) mUnk_04;
    if (p != 0) {
        p -= 0x480;
    }
    return p;
}

s32 UnkStruct_0202dbec::func_0202dc30() {
    if (mUnk_04 != 0 || mUnk_08 != 0 || data_020f3994 == this) {
        return 1;
    }
    return 0;
}

// non-matching: size: D0 copy 0x30 bytes vs 0x1c
UnkStruct_0202dbec::~UnkStruct_0202dbec() {
    func_0202dd28();
}
