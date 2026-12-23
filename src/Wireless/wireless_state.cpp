#include "Wireless/wireless_state.h"
#include "cache_flush_and_invalidate.h"
#include "Wireless/wireless_link.h"
#include "processor_copy_and_fill_loops.h"

void InvalidateBeaconBuffer(void *buffer) {
    DC_InvalidateRange(buffer, 0xc0);
}

void NopParentTable(ParentTable *table) {}

void NopChildTable(ChildTable *table) {}

static u16 gPeerIdText[10];
static WirelessSession gWirelessSessionMemory;

static ParentParameter gParentParameter
    __attribute__((aligned(32))) = {0, 0, {0, 0}, WIRELESS_GGID, 0, 1, 9, 0, 0, 0, 200, {0}, 0, 0x40, 0x40};

void NopWirelessPacket(WirelessPacket *packet) {}

ParentParameter *GetParentParameter() {
    return &gParentParameter;
}

WirelessSession *GetWirelessSession() {
    return &gWirelessSessionMemory;
}

u8 GetWirelessState() {
    return GetWirelessSession()->mState;
}

void SetWirelessState(u8 state) {
    GetWirelessSession()->mState = state;
}

u8 GetRequestedState() {
    return GetWirelessSession()->mRequestedState;
}

void SetRequestedState(u8 state) {
    GetWirelessSession()->mRequestedState = state;
}

u8 GetWirelessRole() {
    return GetWirelessSession()->mRole;
}

void SetWirelessRole(u8 role) {
    GetWirelessSession()->mRole = role;
}

u32 GetDataPort() {
    return GetWirelessSession()->mDataPort;
}

WirelessScanParameter *GetScanParameter() {
    return (WirelessScanParameter *) GetWirelessSession()->mScanParameter;
}

u32 GetSendBufferSize() {
    return GetWirelessSession()->mSendBufferSize;
}

u32 GetRecvBufferSize() {
    return GetWirelessSession()->mRecvBufferSize;
}

void *GetSendBuffer() {
    return (void *) GetWirelessSession()->mSendBuffer;
}

void *GetRecvBuffer() {
    return (void *) GetWirelessSession()->mRecvBuffer;
}

ScannedBeacon *GetBeaconBuffer() {
    return (ScannedBeacon *) GetWirelessSession()->mBeaconBuffer;
}

void SetOwnAid(u16 aid) {
    GetWirelessSession()->mOwnAid = aid;
}

BOOL IsWirelessConnected() {
    return GetWirelessSession()->mIsConnected;
}

void SetWirelessConnected(BOOL connected) {
    GetWirelessSession()->mIsConnected = connected;
}

void SetWirelessWasDisconnected(BOOL disconnected) {
    GetWirelessSession()->mWasDisconnected = disconnected;
}

void SetWirelessFinished(BOOL finished) {
    GetWirelessSession()->mIsFinished = finished;
}

u8 *GetRoleTableArea() {
    return GetWirelessSession()->mRoleTableArea;
}

ParentTable *GetParentTable() {
    return (ParentTable *) GetRoleTableArea();
}

ChildTable *GetChildTable() {
    return (ChildTable *) GetRoleTableArea();
}

void ClearChildTable() {
    MI_CpuFill8(GetChildTable(), 0, sizeof(ChildTable));
}

WirelessTransfer *GetTransfer() {
    return &GetWirelessSession()->mTransfer;
}

void ClearTransferMode() {
    GetTransfer()->mMode = 0;
}

u32 GetWirelessGgid() {
    return GetWirelessSession()->mGgid;
}

u8 GetLinkTagProtocolId() {
    return GetWirelessSession()->mBeaconTags[0].mProtocolId;
}

u32 GetLinkTagVersion() {
    return GetWirelessSession()->mBeaconTags[0].mVersion;
}

u16 GetGameTagMatchId() {
    return GetWirelessSession()->mBeaconTags[1].mSeedOrMatchId;
}

u32 GetBeaconGameInfoSize() {
    return 0x38;
}

WirelessTag *GetBeaconTags() {
    return GetWirelessSession()->mBeaconTags;
}

u32 *GetConnectSsid() {
    return GetWirelessSession()->mSsid;
}

u32 ReadMacTail(u8 *address) {
    u32 tail = 0;
    for (u32 i = 0; i < 4; i++) {
        ((u8 *) &tail)[i] = (address + i)[2];
    }
    return tail;
}

s16 ReadMacHead(u8 *address) {
    u16 head = 0;
    for (u32 i = 0; i < 2; i++) {
        ((u8 *) &head)[i] = address[i];
    }
    return head;
}

void SplitPeerId(u32 peerId, u32 *lowPart, u32 *highPart) {
    *lowPart = peerId % 10000;
    *highPart = peerId / 10000 % 10000;
}

// The last eight digits of the peer id as two groups of four, low group first, with a comma between.
u16 *BuildPeerIdText(u32 peerId) {
    u32 lowPart;
    u32 highPart;
    SplitPeerId(peerId, &lowPart, &highPart);
    gPeerIdText[0] = lowPart / 1000 + '0';
    lowPart %= 1000;
    gPeerIdText[1] = lowPart / 100 + '0';
    lowPart %= 100;
    gPeerIdText[2] = lowPart / 10 + '0';
    lowPart %= 10;
    gPeerIdText[3] = lowPart + '0';
    gPeerIdText[4] = ',';
    gPeerIdText[5] = highPart / 1000 + '0';
    highPart %= 1000;
    gPeerIdText[6] = highPart / 100 + '0';
    highPart %= 100;
    gPeerIdText[7] = highPart / 10 + '0';
    highPart %= 10;
    gPeerIdText[8] = highPart + '0';
    gPeerIdText[9] = 0;
    return gPeerIdText;
}
