#pragma once

#include "types.h"
#include "main/code_020588cc.h"
#include "main/code_02003260G.h"
#include "main/code_020b7ac8.h"
#include "main/code_02096248.h"
#include "main/code_020027b8.h"
#include "main/code_02003260.h"
#include "main/code_0209b054.h"

struct Unk0209b118 {
    /* 0x00 */ Unk0209b118 *mUnk_00;
    /* 0x04 */ Unk0209b118 *mUnk_04;
};

struct Unk0209b118B {
    /* 0x00 */ Unk0209b118 *mUnk_00;
    /* 0x04 */ Unk0209b118 *mUnk_04;
    /* 0x08 */ s32 mUnk_08;
};

Unk0209b118 *RemoveListNode(void *mgr, Unk0209b118B *list, Unk0209b118 *node);

Unk0209b118 *func_0209b0fc(void *mgr, Unk0209b118B *list);

struct Unk0209b1a4B {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ u8 mUnk_04[4];
};

struct Unk0209b1a4 : public Unk0209b118B {
    /* 0x0c */ Unk0209b118B mUnk_0c;
    /* 0x18 */ void *mUnk_18;
    /* 0x1c */ Unk0209b1a4B **mUnk_1c;
    /* 0x20 */ void *mUnk_20;
    /* 0x24 */ s32 *mUnk_24;
    /* 0x28 */ s32 mUnk_28;
    /* 0x2c */ s32 mUnk_2c;
    /* 0x30 */ Unk0209b054B mUnk_30[0x80];
    /* 0x430 */ s32 mUnk_430;
    /* 0x434 */ s32 mUnk_434[8];
    /* 0x454 */ s32 mUnk_454;
    /* 0x458 */ s32 mUnk_458;
    /* 0x45c */ s32 mUnk_45c;
    /* 0x460 */ s32 mUnk_460;
    /* 0x464 */ s32 mUnk_464;
    /* 0x468 */ s16 mUnk_468;
    /* 0x46a */ u8 pad_46a[0x2];
};

void LinkListNodeAfter(void *mgr, Unk0209b118 *prevNode, Unk0209b118 *node);
u32 GetScriptSize(Unk0209b1a4 *mgr, s32 scriptId);
u8 *GetScriptCode(Unk0209b1a4 *mgr, s32 scriptId);

Unk0209b118 *InsertListNode(void *mgr, Unk0209b118B *list, Unk0209b118 *leadNode, Unk0209b118 *trailNode);

Unk0209b118 *func_0209b108(void *mgr, Unk0209b118B *list, Unk0209b118 *node);

struct ThreadOwnerRef : public Unk02003260G {
    ThreadOwnerRef() {
        mUnk_00 = 0;
    }
};

class MessageWindow;

struct Unk0209b244B {
    Unk0209b244B(Unk0209b1a4 *a, s32 b)
        : mUnk_00(0), mUnk_04(0), mUnk_08(a), mUnk_15c(b), mUnk_160(0), mUnk_164(0), mUnk_168(0), mUnk_16c(0) {
        mUnk_198 = 0;
        mUnk_19c = 0;
        mUnk_190 = 0;
        mUnk_194 = 0xff;
    }

    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }

    s32 func_0209c824(s32 b);
    s32 func_0209c508(s32 b);
    s32 func_0209c4d4(s32 b);
    s32 func_0209c498(s32 b);
    s32 func_0209c41c(s32 b);
    s32 func_0209c18c(s32 b);
    s32 func_0209c094(s32 b);
    s32 func_0209bc7c(s32 b);
    s32 func_0209bb10(s32 b);
    s32 func_0209e674(s32 b);
    s32 func_0209cfd4(s32 b);
    s32 func_020a0b14(s32 b);
    s32 func_0209cb24(s32 b);
    s32 func_0209f708(s32 b);
    s32 func_020a2fac(s32 b);
    s32 func_020a0b44(s32 b);
    s32 func_0209f828(s32 b);
    s32 func_0209f880(s32 b);
    s32 func_020a00e4(s32 b);
    s32 func_020a01d8(s32 b);
    s32 func_0209ced4(s32 b);
    s32 func_020a02a0(s32 b);
    s32 func_020a02e8(s32 b);
    s32 func_020a3a50(s32 b);
    s32 func_020a1650(s32 b);
    s32 func_020a1afc(s32 b);
    s32 func_020a3d48(s32 b);
    s32 func_020a3884(s32 b);
    s32 func_020a096c(s32 b);
    s32 func_020a3e20(s32 b);
    s32 func_020a1c54(s32 b);
    s32 func_0209f2ac(s32 b);
    s32 func_020a1ce4(s32 b);
    s32 func_020a3954(s32 b);
    s32 func_0209f4f0(s32 b);
    s32 func_0209f5d4(s32 b);
    s32 func_020a0454(s32 b);
    s32 func_020a2084(s32 b);
    s32 func_020a0ba4(s32 b);
    s32 func_020a0c24(s32 b);
    s32 func_020a0c28(s32 b);
    s32 func_020a0c6c(s32 b);
    s32 func_020a0ca8(s32 b);
    s32 func_020a0cdc(s32 b);
    s32 func_020a0d8c(s32 b);
    s32 func_020a0e3c(s32 b);
    s32 func_020a0e74(s32 b);
    s32 func_020a0f08(s32 b);
    s32 func_020a0238(s32 b);
    s32 func_020a1058(s32 b);
    s32 func_020a1094(s32 b);
    s32 func_020a10e0(s32 b);
    s32 func_020a1134(s32 b);
    s32 func_020a321c(s32 b);
    s32 func_020a0594(s32 b);
    s32 func_020a1910(s32 b);
    s32 func_020a3224(s32 b);
    s32 func_020a2fb4(s32 b);
    s32 func_020a3388(s32 b);
    s32 func_020a334c(s32 b);
    s32 func_020a30e8(s32 b);
    s32 func_020a3ddc(s32 b);
    s32 func_020a181c(s32 b);
    s32 func_020a3220(s32 b);
    s32 func_020a3b44(s32 b);
    s32 func_020a09ec(s32 b);
    s32 func_020a1c84(s32 b);
    s32 func_020a42fc(s32 b);
    s32 func_020a375c(s32 b);
    s32 func_020a3b40(s32 b);
    s32 func_020a1bc4(s32 b);
    s32 func_020a3a18(s32 b);
    s32 func_0209f2c4(s32 b);
    s32 func_020a08c4(s32 b);
    s32 func_020a1b34(s32 b);
    s32 func_020a3fec(s32 b);
    s32 func_020a0808(s32 b);
    s32 func_020a0a58(s32 b);
    s32 func_020a1e40(s32 b);
    s32 func_020a1ed4(s32 b);
    s32 func_020a0a80(s32 b);
    s32 func_020a200c(s32 b);
    s32 func_020a2064(s32 b);
    s32 func_020a45b4(s32 b);
    s32 func_020a212c(s32 b);
    s32 func_020a21c8(s32 b);
    s32 func_020a2268(s32 b);
    s32 func_020a2310(s32 b);
    s32 func_020a23ac(s32 b);
    s32 func_020a24c4(s32 b);
    s32 func_020a25c4(s32 b);
    s32 func_020a25f4(s32 b);
    s32 func_020a2624(s32 b);
    s32 func_020a2650(s32 b);
    s32 func_020a267c(s32 b);
    s32 func_020a26a8(s32 b);
    s32 func_020a26e4(s32 b);
    s32 func_020a26e8(s32 b);
    s32 func_020a2764(s32 b);
    s32 func_020a27e0(s32 b);
    s32 func_020a2844(s32 b);
    s32 func_020a2848(s32 b);
    s32 func_020a28ac(s32 b);
    s32 func_020a28e4(s32 b);
    s32 func_020a28fc(s32 b);
    s32 func_020a2964(s32 b);
    s32 func_020a0f7c(s32 b);
    s32 func_020a2a04(s32 b);
    s32 func_020a2a3c(s32 b);
    s32 func_020a2a7c(s32 b);
    s32 func_020a2aa8(s32 b);
    s32 func_020a2acc(s32 b);
    s32 func_020a2af8(s32 b);
    s32 func_020a2b1c(s32 b);
    s32 func_020a2b3c(s32 b);
    s32 func_020a18b8(s32 b);
    s32 func_0209dfa0(s32 b);
    s32 func_020a33c4(s32 b);
    s32 func_020a1828(s32 b);
    s32 func_020a19a4(s32 b);
    s32 func_020a03a4(s32 b);
    s32 func_020a36b0(s32 b);
    s32 func_020a2dfc(s32 b);
    s32 func_020a36e0(s32 b);
    s32 func_020a2eb8(s32 b);
    s32 func_020a2f00(s32 b);
    s32 func_020a077c(s32 b);
    s32 func_020a2fb0(s32 b);
    s32 func_020a06c0(s32 b);
    void func_020a5204();
    s32 func_0209f1a8(s32 b);
    s32 func_020a353c(s32 b);
    s32 func_020a3448(s32 b);
    s32 func_020a32f0(s32 b);
    s32 func_020a344c(s32 b);
    s32 func_020a195c(s32 b);
    s32 func_020a06f0(s32 b);
    s32 func_020a3e64(s32 b);
    s32 func_020a3e98(s32 b);
    s32 func_020a34cc(s32 b);
    s32 func_020a3580(s32 b);
    s32 func_020a3600(s32 b);
    s32 func_020a3710(s32 b);
    s32 func_020a1a8c(s32 b);
    s32 func_020a37e8(s32 b);
    s32 func_020a4550(s32 b);
    s32 func_020a3a90(s32 b);
    s32 func_020a3920(s32 b);
    s32 func_020a3988(s32 b);
    s32 func_020a1b68(s32 b);
    s32 func_020a3c78(s32 b);
    s32 func_020a3680(s32 b);
    s32 func_020a410c(s32 b);
    s32 func_020a33c8(s32 b);
    s32 func_020a3adc(s32 b);
    s32 func_020a3ed0(s32 b);
    s32 func_020a0a30(s32 b);
    s32 func_020a2c00(s32 b);
    s32 func_020a2c38(s32 b);
    s32 func_020a11d0(s32 b);
    s32 func_020a1d78(s32 b);
    s32 func_020a1cbc(s32 b);
    s32 func_020a1dd4(s32 b);
    s32 func_020a422c(s32 b);
    s32 func_020a4294(s32 b);
    s32 func_020a4358(s32 b);
    s32 func_020a43e4(s32 b);
    s32 func_020a4470(s32 b);
    s32 func_020a44e0(s32 b);
    s32 func_020a1f6c(s32 b);
    void func_020a5170();
    void func_020a514c();
    s32 func_020a4554(s32 b);
    s32 func_020a4558(s32 b);
    s32 func_020a2b8c(s32 b);
    s32 func_020a45fc(s32 b);
    s32 func_020a4618(s32 b);
    s32 func_020a4634(s32 b);
    s32 func_020a4660(s32 b);
    s32 func_020a46ac(s32 b);
    s32 func_020a4708(s32 b);
    s32 func_020a4744(s32 b);
    s32 func_020a47f0(s32 b);
    s32 func_020a485c(s32 b);
    s32 func_020a4950(s32 b);
    s32 func_020a4954(s32 b);
    s32 func_020a4958(s32 b);
    s32 func_020a495c(s32 b);
    s32 func_020a4960(s32 b);
    s32 func_020a4964(s32 b);
    s32 func_020a4968(s32 b);
    s32 func_020a496c(s32 b);
    s32 func_020a4988(s32 b);
    s32 func_020a49a4(s32 b);
    s32 func_020a49bc(s32 b);
    s32 func_020a49d4(s32 b);
    s32 func_020a49e8(s32 b);
    s32 func_020a4a10(s32 b);
    s32 func_020a4a60(s32 b);
    s32 func_020a4a7c(s32 b);
    s32 func_020a4a9c(s32 b);
    s32 func_020a4ac4(s32 b);
    s32 func_020a4ae4(s32 b);
    s32 func_020a4b10(s32 b);
    s32 func_020a4b3c(s32 b);
    s32 func_020a4b70(s32 b);
    s32 func_020a4ba4(s32 b);
    s32 func_020a4bd8(s32 b);
    s32 func_020a4c0c(s32 b);
    s32 func_020a4c40(s32 b);
    s32 func_020a4c74(s32 b);
    s32 func_020a4cac(s32 b);
    s32 func_020a4ce4(s32 b);
    s32 func_020a4d10(s32 b);
    s32 func_020a4d3c(s32 b);
    s32 func_020a4d68(s32 b);
    s32 func_020a4d9c(s32 b);
    s32 func_020a4dd0(s32 b);
    s32 func_020a4dfc(s32 b);
    s32 func_020a4e28(s32 b);
    s32 func_020a29b0(s32 b);
    void func_020a4ea8();
    void func_020a4f04();
    void func_020a4e88();
    void func_020a4e8c();
    void func_020a4e90();
    void func_020a4e94();
    void func_020a50b4();
    void func_020a5084();
    void func_020a50a8();
    void func_020a4e84();
    void func_020a4e9c();
    void func_020a4ea0();
    void func_020a4e98();
    void func_020a50c0();
    void func_020a4ea4();
    void func_020a4f14();
    void func_020a4f80();
    void func_020a5058();
    void func_020a4fec();
    s32 func_020a2b68(s32 b);
    s32 func_020a1188(s32 b);
    void func_020a5178();
    void func_020a519c();
    void func_020a51b4();
    void func_020a51e0();
    s32 func_020a0374(s32 b);
    void func_020a525c();
    s32 func_020a2c84(s32 b);
    s32 func_0209d900(s32 b);
    s32 func_020a2d4c(s32 b);
    s32 func_020a2d88(s32 b);
    s32 func_020a13f0(s32 b);
    s32 func_020a1790(s32 b);
    s32 func_020a1528(s32 b);
    s32 func_020a1a1c(s32 b);
    s32 func_020a03dc(s32 b);
    s32 func_020a16ec(s32 b);
    s32 func_020a15bc(s32 b);
    s32 func_020a39e0(s32 b);
    s32 func_020a123c(s32 b);

    /* 000 */ Unk0209b244B *mUnk_00;
    /* 004 */ Unk0209b244B *mUnk_04;
    /* 008 */ Unk0209b1a4 *mUnk_08;
    /* 00c */ u32 mUnk_0c;
    /* 010 */ s32 mUnk_10;
    /* 014 */ u8 *mUnk_14;
    /* 018 */ u8 pad_018[4];
    /* 01c */ u8 *mUnk_1c;
    /* 020 */ u32 mUnk_20;
    /* 024 */ s32 mUnk_24;
    /* 028 */ s32 mUnk_28;
    /* 02c */ s32 mUnk_2c;
    /* 030 */ s32 mUnk_30;
    /* 034 */ s32 mUnk_34[20];
    /* 084 */ s32 mUnk_84[30];
    /* 0fc */ s32 mUnk_fc[16];
    /* 13c */ s32 mUnk_13c;
    /* 140 */ s32 mUnk_140[4];
    /* 150 */ s32 mUnk_150;
    /* 154 */ ThreadOwnerRef mUnk_154;
    /* 15c */ s32 mUnk_15c;
    /* 160 */ s32 mUnk_160;
    /* 164 */ s32 mUnk_164;
    /* 168 */ s32 mUnk_168;
    /* 16c */ s32 mUnk_16c;
    /* 170 */ MapFgmHandle mUnk_170;
    /* 190 */ MessageWindow *mUnk_190;
    /* 194 */ u8 mUnk_194;
    /* 195 */ u8 pad_195[0x3];
    /* 198 */ s32 mUnk_198;
    /* 19c */ s32 mUnk_19c;
};

void func_0209b244(Unk0209b1a4 *mgr, Unk0209b244B *thread, s32 scriptId);

s32 func_0209b1dc(Unk0209b1a4 *mgr, s32 index);
s32 func_0209b1e4(Unk0209b1a4 *mgr, s32 threadNo);

void func_0209b284(Unk0209b1a4 *mgr, Unk0209b118 *thread);
Unk0209b244B *func_0209b2a4(Unk0209b1a4 *mgr, s32 scriptId, Unk02003260A *owner, u32 runByMgr);
