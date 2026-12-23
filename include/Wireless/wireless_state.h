#pragma once

#include "types.h"
#include "wireless_state_connection_and_data_requests.h"

u16 *BuildPeerIdText(u32 peerId);
void SplitPeerId(u32 peerId, u32 *lowPart, u32 *highPart);
u32 *GetConnectSsid();
u32 ReadMacTail(u8 *address);
s16 ReadMacHead(u8 *address);

struct WirelessTag;

WirelessTag *GetBeaconTags();

u32 GetBeaconGameInfoSize();
u16 GetGameTagMatchId();

u32 GetLinkTagVersion();
u8 GetLinkTagProtocolId();

u32 GetWirelessGgid();
void ClearTransferMode();

struct WirelessTransfer;

WirelessTransfer *GetTransfer();

void ClearChildTable();

struct ChildTable;
struct ParentTable;

ChildTable *GetChildTable();
ParentTable *GetParentTable();

struct ScannedBeacon;

u8 *GetRoleTableArea();
void SetWirelessFinished(BOOL finished);
void SetWirelessWasDisconnected(BOOL disconnected);
void SetWirelessConnected(BOOL connected);
BOOL IsWirelessConnected();
void SetOwnAid(u16 aid);
ScannedBeacon *GetBeaconBuffer();

void *GetRecvBuffer();
void *GetSendBuffer();
u32 GetRecvBufferSize();
u32 GetSendBufferSize();

struct WirelessScanParameter;

WirelessScanParameter *GetScanParameter();

u32 GetDataPort();
void SetWirelessRole(u8 role);

u8 GetWirelessRole();

void SetRequestedState(u8 state);

u8 GetRequestedState();
void SetWirelessState(u8 state);

u8 GetWirelessState();

struct WirelessPacket;
struct WirelessSession;

WirelessSession *GetWirelessSession();
ParentParameter *GetParentParameter();
void NopWirelessPacket(WirelessPacket *packet);

struct ChildTable;
struct ParentTable;

void NopChildTable(ChildTable *table);
void NopParentTable(ParentTable *table);
void InvalidateBeaconBuffer(void *buffer);
