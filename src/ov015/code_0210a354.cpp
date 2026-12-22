#include "ov015/code_0210a354.h"
#include "ov015/code_02108400.h"
#include "cpu_copy_fill_2.h"

static u16 gPeerIdText[10];
static u8 gWirelessControlMemory[0x284];

static ParentParameter gParentParameter
    __attribute__((aligned(32))) = {0, 0, {0, 0}, WIRELESS_GGID, 0, 1, 9, 0, 0, 0, 200, {0}, 0, 0x40, 0x40};

void NopWirelessPacket(WirelessPacket *packet) {}

ParentParameter *GetParentParameter() {
    return &gParentParameter;
}

u8 *GetWirelessControl() {
    return gWirelessControlMemory;
}

u8 GetWirelessState() {
    return *GetWirelessControl();
}

void SetWirelessState(u8 state) {
    *GetWirelessControl() = state;
}

u8 GetRequestedState() {
    return *(GetWirelessControl() + 1);
}

void SetRequestedState(u8 state) {
    *(GetWirelessControl() + 1) = state;
}

u8 GetWirelessRole() {
    return *(GetWirelessControl() + 2);
}

void SetWirelessRole(u8 role) {
    *(GetWirelessControl() + 2) = role;
}

u32 GetDataPort() {
    return *(GetWirelessControl() + 3);
}

WirelessScanParameter *GetScanParameter() {
    return *(WirelessScanParameter **) (GetWirelessControl() + 0x24);
}

u32 GetSendBufferSize() {
    return *(u32 *) (GetWirelessControl() + 0x2c);
}

u32 GetRecvBufferSize() {
    return *(u32 *) (GetWirelessControl() + 0x30);
}

void *GetSendBuffer() {
    return *(void **) (GetWirelessControl() + 0x38);
}

void *GetRecvBuffer() {
    return *(void **) (GetWirelessControl() + 0x3c);
}

ScannedBeacon *GetBeaconBuffer() {
    return *(ScannedBeacon **) (GetWirelessControl() + 0x28);
}

void SetOwnAid(u16 aid) {
    *(u16 *) (GetWirelessControl() + 0xc) = aid;
}

u32 GetConnectedFlag() {
    return *(u32 *) (GetWirelessControl() + 0x14);
}

void SetConnectedFlag(u32 connected) {
    *(u32 *) (GetWirelessControl() + 0x14) = connected;
}

void SetDisconnectedFlag(u32 disconnected) {
    *(u32 *) (GetWirelessControl() + 0x18) = disconnected;
}

void SetWirelessFinished(u32 finished) {
    *(u32 *) (GetWirelessControl() + 0x20) = finished;
}

u8 *GetRoleTableArea() {
    return GetWirelessControl() + 0x90;
}

ParentTable *GetParentTable() {
    return (ParentTable *) GetRoleTableArea();
}

ChildTable *GetChildTable() {
    return (ChildTable *) GetRoleTableArea();
}

void ClearChildTable() {
    MI_CpuFill8(GetChildTable(), 0, 0x68);
}

WirelessTransfer *GetTransfer() {
    return (WirelessTransfer *) (GetWirelessControl() + 0x254);
}

void ClearTransferMode() {
    GetTransfer()->mMode = 0;
}

u32 GetWirelessGgid() {
    return *(u32 *) (GetWirelessControl() + 4);
}

struct WirelessTagView {
    u32 mProtocolId : 8;
    u32 mVersion : 4;
};

u8 GetLinkTagProtocolId() {
    return *(GetWirelessControl() + 0x40);
}

u32 GetLinkTagVersion() {
    return ((WirelessTagView *) (GetWirelessControl() + 0x40))->mVersion;
}

u16 GetGameTagMatchId() {
    return *(u16 *) (GetWirelessControl() + 0x46);
}

u32 GetBeaconGameInfoSize() {
    return 0x38;
}

Unk0210a210B *GetBeaconTags() {
    return (Unk0210a210B *) (GetWirelessControl() + 0x40);
}

u8 *GetConnectSsid() {
    return GetWirelessControl() + 0x78;
}

u32 ReadMacTail(void *address) {
    u32 tail = 0;
    for (u32 i = 0; i < 4; i++) {
        ((u8 *) &tail)[i] = ((u8 *) address + i)[2];
    }
    return tail;
}

s16 ReadMacHead(void *address) {
    u16 head = 0;
    for (u32 i = 0; i < 2; i++) {
        ((u8 *) &head)[i] = ((u8 *) address)[i];
    }
    return head;
}

void SplitPeerId(u32 peerId, u32 *lowPart, u32 *highPart) {
    *lowPart = peerId % 10000;
    *highPart = peerId / 10000 % 10000;
}

u16 *func_ov015_0210a354(u32 peerId) {
    u32 lowPart;
    u32 highPart;
    SplitPeerId(peerId, &lowPart, &highPart);
    gPeerIdText[0] = lowPart / 1000 + 48;
    lowPart %= 1000;
    gPeerIdText[1] = lowPart / 100 + 48;
    lowPart %= 100;
    gPeerIdText[2] = lowPart / 10 + 48;
    lowPart %= 10;
    gPeerIdText[3] = lowPart + 48;
    gPeerIdText[4] = 44;
    gPeerIdText[5] = highPart / 1000 + 48;
    highPart %= 1000;
    gPeerIdText[6] = highPart / 100 + 48;
    highPart %= 100;
    gPeerIdText[7] = highPart / 10 + 48;
    highPart %= 10;
    gPeerIdText[8] = highPart + 48;
    gPeerIdText[9] = 0;
    return gPeerIdText;
}
