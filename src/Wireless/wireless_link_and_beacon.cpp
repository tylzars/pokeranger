#include "Wireless/wireless_link_and_beacon.h"
#include "Wireless/wireless_state.h"
#include "Wireless/wireless_error_and_state_nops.h"
#include "wireless_library_init_and_messaging.h"
#include "wireless_link_level_and_channels.h"
#include "terminate_by_endless_halt.h"
#include "Wireless/beacon_buffer_invalidate.h"
#include "cache_flush_and_invalidate.h"
#include "Wireless/packet_build_and_check.h"
#include "interrupt_and_copy_declarations.h"
#include "Wireless/packet_header_size.h"
#include "reset_request_and_mac_address.h"
#include "cpu_copy_fill.h"
#include "wireless_function_declarations.h"
#include "wireless_state_connection_and_data_requests.h"
#include "Commu/commu_mode.h"

static void (*gBeaconDebugPrint)(const char *, ...);
static BeaconDownload *gBeaconDownload;

static const char *gBeaconStateNames[10] = {"mywh_SYSSTATE_STOP",         "mywh_SYSSTATE_IDLE",
                                            "mywh_SYSSTATE_SCANNING",     "mywh_SYSSTATE_BUSY",
                                            "mywh_SYSSTATE_CONNECTED",    "mywh_SYSSTATE_DATASHARING",
                                            "mywh_SYSSTATE_KEYSHARING",   "mywh_SYSSTATE_MEASURECHANNEL",
                                            "mywh_SYSSTATE_CONNECT_FAIL", "mywh_SYSSTATE_ERROR"};

void AbortWireless() {
    SetWirelessState(WIRELESS_STATE_ERROR);
    ResetWireless();
}

MacTail GetMacTail(u8 *address) {
    MacTail tail;
    tail.mBytes = ReadMacTail(address);
    return tail;
}

MacHead GetMacHead(u8 *address) {
    MacHead head;
    head.mBytes = ReadMacHead(address);
    return head;
}

BOOL ResetIfEndRequested() {
    if (GetRequestedState() == WIRELESS_STATE_FINISHED) {
        WirelessControl *control = GetWirelessControl();
        if (control->mIsEndResetSent == FALSE) {
            ResetWireless();
            control->mIsEndResetSent = TRUE;
        }
        return TRUE;
    }
    return FALSE;
}

void ClearChildConnection(s32 aid) {
    ChildTable *table = GetChildTable();
    for (s32 i = 0; i < 8; i++) {
        if (table->mChildren[i].mMacTail != 0 && aid == table->mChildren[i].mAid) {
            table->mChildren[i].mIsReady = 0;
            table->mChildren[i].mIsConnected = 0;
        }
    }
}

u32 TakeMeasureChannel() {
    ChildTable *table = GetChildTable();
    u16 channels = table->mChannelsToMeasure;
    if (channels & 1) {
        table->mChannelsToMeasure &= ~1;
        return 1;
    }
    if (channels & 0x40) {
        table->mChannelsToMeasure &= ~0x40;
        return 7;
    }
    if (channels & 0x1000) {
        table->mChannelsToMeasure &= ~0x1000;
        return 13;
    }
    return 0;
}

BOOL InitChannelMeasure() {
    ChildTable *table = GetChildTable();
    table->mParentState = PARENT_STATE_OPENING;
    table->mChannelsToMeasure = WM_GetAllowedChannel();
    if (table->mChannelsToMeasure == 0 || table->mChannelsToMeasure == 0x8000) {
        return FALSE;
    }
    table->mBestBusyRatio = 102;
    table->mBestChannel = 0;
    return TRUE;
}

void SetBeaconPeriodAndTgid() {
    ParentParameter *parameter = GetParentParameter();
    parameter->mBeaconPeriod = WM_GetDispersionBeaconPeriod();
    parameter->mTgid = WM_GetNextTgid();
}

void InitScanParameter() {
    WirelessScanParameter *scan = GetScanParameter();
    scan->mScanBuffer = GetBeaconBuffer();
    scan->mChannel = GetParentParameter()->mChannel;
    scan->mScanPeriod = WM_GetDispersionScanPeriod();
    scan->mBssid0 = 0xff;
    scan->mBssid1 = 0xff;
    scan->mBssid2 = 0xff;
    scan->mBssid3 = 0xff;
    scan->mBssid4 = 0xff;
    scan->mBssid5 = 0xff;
}

void SetNextScanChannel() {
    WirelessScanParameter *scan = GetScanParameter();
    u16 allowed = WM_GetAllowedChannel();
    if (allowed != 0) {
        for (s32 i = 0; i < 16; i++) {
            s32 channel = (scan->mChannel + i) % 16;
            if (allowed & (1 << channel)) {
                scan->mChannel = channel + 1;
                break;
            }
        }
    }
}

void ReceiveWirelessIndication(WirelessMessage *message) {
    NopWirelessState(message->mState);
    if (message->mResultCode == 8) {
        NopWirelessError(message->mResultCode);
        AbortWireless();
    }
}

void ReceiveSendDataReply(WirelessMessage *message) {
    NopWirelessState(message->mReplyState);
    if (message->mResultCode != 0) {
        NopWirelessError(message->mResultCode);
    }
}

void ReceiveEnableReply(WirelessMessage *message) {
    if (message->mResultCode == 0) {
        SetWirelessState(WIRELESS_STATE_ENABLED);
        if (GetRequestedState() == WIRELESS_STATE_FINISHED) {
            DisableWireless();
            SetWirelessState(WIRELESS_STATE_ENABLED);
        } else if (!PowerOnWireless()) {
            DisableWireless();
            SetWirelessState(WIRELESS_STATE_ENABLED);
        }
    } else {
        NopWirelessError(message->mResultCode);
        DisableWireless();
    }
}

void ReceiveDisableReply(WirelessMessage *message) {
    if (message->mResultCode == 0) {
        if (GetRequestedState() == WIRELESS_STATE_FINISHED) {
            WM_Finish();
            SetWirelessState(WIRELESS_STATE_FINISHED);
            SetWirelessFinished(TRUE);
        } else {
            SetWirelessState(WIRELESS_STATE_DISABLED);
        }
    } else {
        NopWirelessError(message->mResultCode);
        SetWirelessState(WIRELESS_STATE_ERROR);
        OS_Terminate();
    }
}

void ReceiveMeasureReply(WirelessMessage *message) {
    if (message->mResultCode == 0) {
        ChildTable *table = GetChildTable();
        u16 busyRatio = message->mUnk_0a;
        if (table->mBestBusyRatio > busyRatio) {
            table->mBestBusyRatio = busyRatio;
            table->mBestChannel = message->mReplyState;
        }
        u32 channel = TakeMeasureChannel();
        if (channel) {
            if (!MeasureWirelessChannel(channel)) {
                AbortWireless();
            }
        } else if (table->mBestBusyRatio < 0x66) {
            SetBeaconPeriodAndTgid();
            if (!SetWirelessParentParameter()) {
                AbortWireless();
            }
        } else {
            AbortWireless();
        }
    } else {
        NopWirelessError(message->mResultCode);
        AbortWireless();
    }
}

void ReceiveSetParentReply(WirelessMessage *message) {
    if (message->mResultCode == 0) {
        if (!ResetIfEndRequested() && !StartWirelessParentMode()) {
            AbortWireless();
        }
    } else {
        NopWirelessError(message->mResultCode);
        AbortWireless();
    }
}

// Handles a reply while hosting: starts the exchange and keeps the list of connected children.
void ReceiveParentModeReply(WirelessMessage *message) {
    NopWirelessState(message->mReplyState);
    if (message->mResultCode == 0) {
        ChildTable *table = GetChildTable();
        SetWirelessState(WIRELESS_STATE_PARENT_OPEN);
        if (ResetIfEndRequested()) {
            return;
        }
        if (table->mParentState == PARENT_STATE_OPENING) {
            table->mParentState = PARENT_STATE_OPEN;
        }
        switch (message->mReplyState) {
            case 0:
                if (!StartWirelessMp()) {
                    AbortWireless();
                } else {
                    SetOwnAid(0);
                }
                break;
            case 2:
                break;
            case 7:
                NopChildTable(GetChildTable());
                // Only a child whose tags match this game is taken in.
                if (table->mParentState == PARENT_STATE_OPEN) {
                    WirelessTag *tags = (WirelessTag *) message->mPeerBytes;
                    if (tags[0].mProtocolId == GetLinkTagProtocolId() && tags[0].mVersion <= GetLinkTagVersion() &&
                        tags[1].mSeedOrMatchId == GetGameTagMatchId()) {
                        ChildTable *children = GetChildTable();
                        MacTail tail = GetMacTail(message->mMacAddress);
                        MacHeadPair heads;
                        heads.mHead = GetMacHead(message->mMacAddress).mBytes;
                        heads.mHeadCopy = heads.mHead;
                        for (s32 i = 0; i < 8; i++) {
                            WirelessChild *child = &children->mChildren[i];
                            if (child->mMacTail == tail.mBytes) {
                                child->mAid = message->mLength;
                                child->mIsConnected = 1;
                                break;
                            }
                            if (child->mMacTail == 0) {
                                child->mMacTail = tail.mBytes;
                                child->mMacHead = heads.mHeadCopy;
                                child->mAid = message->mLength;
                                child->mIsConnected = 1;
                                break;
                            }
                        }
                    }
                }
                break;
            case 9:
                ClearChildConnection(message->mLength);
                break;
        }
    } else {
        NopWirelessError(message->mResultCode);
        AbortWireless();
    }
}

BOOL AddFoundParent(WirelessMessage *message, ScannedBeacon *beacon) {
    ParentTable *table = GetParentTable();
    MacTail tail = GetMacTail(beacon->mBssid);
    MacHead head = GetMacHead(beacon->mBssid);
    for (s32 i = 0; i < 8; i++) {
        FoundParent *parent = &table->mParents[i];
        FoundParentExtra *extra = &parent->mExtra;
        if (parent->mMacTail == tail.mBytes && extra->mMacHead == head.mBytes) {
            return TRUE;
        }
        if (table->mParents[i].mMacTail == 0) {
            table->mParents[i].mMacTail = tail.mBytes;
            table->mParents[i].mFirstWords = beacon->mFirstWords;
            table->mParents[i].mSecondWords = beacon->mSecondWords;
            table->mParents[i].mExtra.mMacHead = head.mBytes;
            table->mParents[i].mExtra.mLinkLevel = message->mAid;
            return TRUE;
        }
    }
    return FALSE;
}

void ContinueParentScan() {
    SetNextScanChannel();
    if (!StartParentScan()) {
        AbortWireless();
    }
}

// Looks at one scan result and lists a matching host. TRUE once scanning is over.
BOOL CheckFoundBeacon(WirelessMessage *message) {
    ScannedBeacon *beacon = GetBeaconBuffer();
    ParentTable *table = GetParentTable();
    if (ResetIfEndRequested()) {
        return TRUE;
    }
    BOOL hasParent = FALSE;
    for (s32 i = 0; i < 8; i++) {
        if (table->mParents[i].mMacTail != 0) {
            hasParent = TRUE;
            break;
        }
    }
    if (hasParent && table->mScanTimer == 0) {
        if (!StopParentScan()) {
            AbortWireless();
        }
        return TRUE;
    }
    DC_InvalidateRange(beacon, 0xc0);
    NopParentTable(GetParentTable());
    if (message->mGameInfoLength >= 8 && beacon->mGgid == GetWirelessGgid()) {
        WirelessTag *tags = beacon->mBeaconTags;
        if (tags[0].mProtocolId == GetLinkTagProtocolId() && tags[0].mVersion <= GetLinkTagVersion() &&
            tags[1].mSeedOrMatchId == GetGameTagMatchId()) {
            if (AddFoundParent(message, beacon)) {
                u8 *count = &GetParentTable()->mFoundBeaconCount;
                *count = *count + 1;
                if (*count > 28 && !StopParentScan()) {
                    AbortWireless();
                    return TRUE;
                }
            } else {
                if (!StopParentScan()) {
                    AbortWireless();
                }
                return TRUE;
            }
        }
    }
    return FALSE;
}

void ReceiveScanReply(WirelessMessage *message) {
    NopWirelessState(message->mReplyState);
    if (message->mResultCode == 0) {
        InvalidateBeaconBuffer(GetBeaconBuffer());
        SetWirelessState(WIRELESS_STATE_SCANNING);
        if (ResetIfEndRequested()) {
            return;
        }
        if (GetWirelessRole() == WIRELESS_ROLE_CHILD) {
            GetParentTable()->mSearchState = PARENT_SEARCH_SCANNING;
        }
        switch (message->mReplyState) {
            case 5:
                if (CheckFoundBeacon(message)) {
                    return;
                }
            case 4:
                ContinueParentScan();
                break;
            default:
                NopWirelessError(message->mResultCode);
                AbortWireless();
                break;
        }
    } else {
        NopWirelessError(message->mResultCode);
        AbortWireless();
    }
}

void ReceiveScanEndReply(WirelessMessage *message) {
    if (message->mResultCode == 0) {
        SetWirelessState(WIRELESS_STATE_SCAN_ENDED);
        if (!ResetIfEndRequested() && GetWirelessRole() == WIRELESS_ROLE_CHILD &&
            GetParentTable()->mSearchState == PARENT_SEARCH_CONNECT) {
            if (!ConnectToParent()) {
                AbortWireless();
            } else {
                SetWirelessState(WIRELESS_STATE_BUSY);
            }
        }
    } else {
        NopWirelessError(message->mResultCode);
        AbortWireless();
    }
}

// Reply states 6 and 8 are ignored; a failed result or any state not handled here aborts.
void ReceiveConnectReply(WirelessMessage *message) {
    NopWirelessState(message->mReplyState);
    if (message->mResultCode == 0) {
        SetWirelessState(WIRELESS_STATE_CHILD_JOINED);
        if (!ResetIfEndRequested()) {
            switch (message->mReplyState) {
                case 6:
                case 8:
                    break;
                case 7:
                    SetOwnAid(message->mUnk_0a);
                    SetConnectedFlag(TRUE);
                    SetDisconnectedFlag(FALSE);
                    if (!StartWirelessMp()) {
                        AbortWireless();
                    }
                    break;
                case 9:
                    if (GetConnectedFlag()) {
                        SetDisconnectedFlag(TRUE);
                    }
                    SetConnectedFlag(FALSE);
                    break;
                default:
                    NopWirelessError(message->mResultCode);
                    AbortWireless();
                    break;
            }
        }
    } else {
        NopWirelessError(message->mResultCode);
        AbortWireless();
    }
}

void StartWirelessRole() {
    u8 role = GetWirelessRole();
    if (role != WIRELESS_ROLE_CHILD) {
        if (role == WIRELESS_ROLE_PARENT) {
            if (InitChannelMeasure() && MeasureWirelessChannel(TakeMeasureChannel())) {
                GetChildTable()->mParentState = PARENT_STATE_OPENING;
                SetWirelessState(WIRELESS_STATE_BUSY);
            } else {
                AbortWireless();
            }
        }
    } else {
        InitScanParameter();
        if (!StartParentScan()) {
            AbortWireless();
        } else {
            SetWirelessState(WIRELESS_STATE_BUSY);
        }
    }
}

void ReceiveDisconnectReply(WirelessMessage *message) {
    if (message->mResultCode == 0) {
        u16 aidBits = message->mUnk_0a;
        for (s32 i = 1; i < 16; i++) {
            if (aidBits & (1 << i)) {
                ClearChildConnection(i);
            }
        }
        if (ResetIfEndRequested() == FALSE) {
            return;
        }
    } else {
        NopWirelessError(message->mResultCode);
        AbortWireless();
    }
}

void ReceiveMpReply(WirelessMessage *message) {
    NopWirelessState(message->mState);
    if (message->mResultCode == 0) {
        if (message->mCommand == 14 && ResetIfEndRequested()) {
            return;
        }
        u8 role = GetWirelessRole();
        if (role != WIRELESS_ROLE_CHILD) {
            if (role == WIRELESS_ROLE_PARENT) {
                SetWirelessState(WIRELESS_STATE_PARENT_LINKED);
            }
        } else {
            SetWirelessState(WIRELESS_STATE_CHILD_LINKED);
        }
    } else if (message->mResultCode != 9 && message->mResultCode != 13 && message->mResultCode != 15) {
        AbortWireless();
    }
}

// While waiting, a reply with this transfer id ends it, or makes it ready again on a bad CRC or resend.
void ReceiveTransferReply(WirelessMessage *message) {
    WirelessTransfer *transfer = GetTransfer();
    if (transfer->mState == TRANSFER_STATE_WAITING_REPLY) {
        WirelessPacket *packet = transfer->mRecvPacket;
        DC_FlushRange(message->mData, message->mLength);
        MI_CpuCopy8(message->mData, transfer->mRecvPacket, message->mLength);
        if (packet->mLinkTag.mProtocolId == GetLinkTagProtocolId() &&
            packet->mLinkTag.mVersion <= GetLinkTagVersion()) {
            UnscrambleWirelessPacket(transfer->mRecvPacketView);
            if (packet->mTransferId == transfer->mTransferId) {
                NopWirelessPacket(transfer->mRecvPacket);
                if (IsPacketCrcOk(transfer->mRecvPacket) && packet->mResend != 1) {
                    transfer->mState = TRANSFER_STATE_DONE;
                } else {
                    transfer->mState = TRANSFER_STATE_READY;
                }
            }
        }
    }
}

// As parent, until the transfer is done, a ready packet marks its child for acks and restarts the timer.
void ReceiveReadyPacket(WirelessMessage *message) {
    WirelessTransfer *transfer = GetTransfer();
    if (GetWirelessRole() == WIRELESS_ROLE_PARENT && transfer->mState != TRANSFER_STATE_DONE) {
        WirelessPacket *packet = transfer->mRecvPacket;
        DC_FlushRange(message->mData, message->mLength);
        MI_CpuCopy8(message->mData, transfer->mRecvPacket, message->mLength);
        if (packet->mLinkTag.mProtocolId == GetLinkTagProtocolId() &&
            packet->mLinkTag.mVersion <= GetLinkTagVersion()) {
            UnscrambleWirelessPacket(transfer->mRecvPacketView);
            if (packet->mTransferId == TRANSFER_ID_READY) {
                ChildTable *table = GetChildTable();
                s32 i;
                for (i = 0; i < 8; i++) {
                    if (message->mAid == table->mChildren[i].mAid) {
                        table->mChildren[i].mIsReady = 1;
                        table->mChildren[i].mAckRemaining = 3;
                        transfer->mTimer = 180;
                        transfer->mState = TRANSFER_STATE_READY;
                        break;
                    }
                }
            }
        }
    }
}

void ReceiveTransferData(WirelessMessage *message) {
    WirelessTransfer *transfer = GetTransfer();
    if (transfer->mTransferId == TRANSFER_ID_READY) {
        ReceiveReadyPacket(message);
        return;
    }
    if (transfer->mState == TRANSFER_STATE_WAITING_REPLY ||
        *(const u8 *) &transfer->mState == TRANSFER_STATE_WAITING_FIRST) {
        if (transfer->mRepliesRemaining == 0) {
            WirelessPacket *packet = transfer->mRecvPacket;
            DC_FlushRange(message->mData, message->mLength);
            MI_CpuCopy8(message->mData, transfer->mRecvPacket, message->mLength);
            if (packet->mLinkTag.mProtocolId == GetLinkTagProtocolId() &&
                packet->mLinkTag.mVersion <= GetLinkTagVersion()) {
                UnscrambleWirelessPacket(transfer->mRecvPacketView);
                if (packet->mTransferId == transfer->mTransferId) {
                    NopWirelessPacket(transfer->mRecvPacket);
                    transfer->mState = TRANSFER_STATE_READY;
                    if (IsPacketCrcOk(transfer->mRecvPacket)) {
                        if (packet->mTransferId == TRANSFER_ID_READY) {
                            ReceiveReadyPacket(message);
                        } else {
                            MI_CpuCopy8(transfer->mRecvBytes + packet->mHeaderSize, transfer->mData, packet->mDataSize);
                        }
                        packet->mResend = 0;
                        transfer->mRepliesRemaining = 4;
                    } else {
                        packet->mResend = 1;
                    }
                }
            }
        }
    }
}

void ReceivePortMessage(WirelessMessage *message) {
    NopWirelessState(message->mState);
    if (message->mResultCode == 0) {
        switch (message->mState) {
            case 21:
                switch (GetWirelessState()) {
                    case WIRELESS_STATE_PARENT_LINKED:
                    case WIRELESS_STATE_CHILD_LINKED:
                        switch (GetTransfer()->mMode) {
                            case TRANSFER_MODE_SEND:
                                ReceiveTransferReply(message);
                                break;
                            case TRANSFER_MODE_RECEIVE:
                                ReceiveTransferData(message);
                                break;
                        }
                        break;
                }
                break;
            case 7:
                SetConnectedFlag(TRUE);
                SetDisconnectedFlag(FALSE);
                break;
            case 9:
                if (GetConnectedFlag()) {
                    SetDisconnectedFlag(TRUE);
                }
                switch (GetWirelessState()) {
                    case WIRELESS_STATE_PARENT_LINKED:
                        ClearChildConnection(message->mAid);
                        break;
                    case WIRELESS_STATE_CHILD_LINKED:
                        SetConnectedFlag(FALSE);
                        break;
                }
                break;
        }
    }
}

void ReceivePowerOnReply(WirelessMessage *message) {
    if (message->mResultCode == 0) {
        if (!ResetIfEndRequested()) {
            StartWirelessRole();
        }
    } else {
        NopWirelessError(message->mResultCode);
        SetWirelessState(WIRELESS_STATE_ERROR);
        OS_Terminate();
    }
}

void ReceivePowerOffReply(WirelessMessage *message) {
    if (message->mResultCode == 0) {
        if (!DisableWireless()) {
            OS_Terminate();
        } else {
            SetWirelessState(WIRELESS_STATE_ENABLED);
        }
    } else {
        NopWirelessError(message->mResultCode);
        AbortWireless();
    }
}

void ReceiveResetReply(WirelessMessage *message) {
    if (message->mResultCode == 0) {
        SetOwnAid(0);
        if (GetRequestedState() == WIRELESS_STATE_FINISHED) {
            if (!EndWireless()) {
                OS_Terminate();
            } else {
                SetWirelessState(WIRELESS_STATE_BUSY);
            }
        } else {
            if (!PowerOffWireless()) {
                OS_Terminate();
            } else {
                SetWirelessState(WIRELESS_STATE_BUSY);
            }
        }
    } else {
        NopWirelessError(message->mResultCode);
        SetWirelessState(WIRELESS_STATE_ERROR);
        OS_Terminate();
    }
}

void ReceiveEndReply(WirelessMessage *message) {
    if (message->mResultCode == 0) {
        SetWirelessState(WIRELESS_STATE_FINISHED);
        SetWirelessFinished(TRUE);
    } else {
        NopWirelessError(message->mResultCode);
        SetWirelessState(WIRELESS_STATE_ERROR);
        OS_Terminate();
    }
}

BOOL SendWirelessData(void *data, u32 size, u16 aidBits) {
    u16 port = GetDataPort();
    s32 result = SetMPDataToPortEx(ReceiveSendDataReply, 0, data, size, aidBits, port, 2);
    if (result != 2) {
        NopWirelessError(result);
        return FALSE;
    }
    return TRUE;
}

BOOL EnableWireless() {
    s32 result = WM_Enable(ReceiveEnableReply);
    if (result != 2) {
        NopWirelessError(result);
        return FALSE;
    }
    return TRUE;
}

BOOL DisableWireless() {
    s32 result = WM_Disable(ReceiveDisableReply);
    if (result != 2) {
        NopWirelessError(result);
        OS_Terminate();
        return FALSE;
    }
    return TRUE;
}

BOOL MeasureWirelessChannel(u32 channel) {
    s32 result = MeasureChannel(ReceiveMeasureReply, 3, 17, channel, 30);
    if (result != 2) {
        NopWirelessError(result);
        return FALSE;
    }
    return TRUE;
}

BOOL SetWirelessParentParameter() {
    ParentParameter *parameter = GetParentParameter();
    WirelessTag *tags = GetBeaconTags();
    parameter->mChannel = GetChildTable()->mBestChannel;
    parameter->mUserGameInfo = (UserGameInfo *) tags;
    parameter->mUserGameInfoLength = GetBeaconGameInfoSize();
    s32 result = WM_SetParentParameter(ReceiveSetParentReply, parameter);
    if (result != 2) {
        NopWirelessError(result);
        return FALSE;
    }
    return TRUE;
}

BOOL StartWirelessParentMode() {
    s32 result = StartParent(ReceiveParentModeReply);
    if (result != 2) {
        NopWirelessError(result);
        return FALSE;
    }
    return TRUE;
}

BOOL StartParentScan() {
    s32 result = StartScan(ReceiveScanReply, GetScanParameter());
    if (result != 2) {
        NopWirelessError(result);
        return FALSE;
    }
    return TRUE;
}

BOOL StopParentScan() {
    s32 result = WM_EndScan(ReceiveScanEndReply);
    if (result != 2) {
        NopWirelessError(result);
        return FALSE;
    }
    return TRUE;
}

BOOL ConnectToParent() {
    u32 *ssid = GetConnectSsid();
    ScannedBeacon *beacon = GetBeaconBuffer();
    s32 result = StartConnectEx(ReceiveConnectReply, beacon, ssid, 1, 0);
    if (result != 2) {
        NopWirelessError(result);
        return FALSE;
    }
    return TRUE;
}

BOOL DisconnectChildren(u16 aidBits) {
    s32 result = DisconnectWirelessChildren(ReceiveDisconnectReply, aidBits);
    if (result != 2) {
        NopWirelessError(result);
        return FALSE;
    }
    return TRUE;
}

BOOL StartWirelessMp() {
    s32 portResult = SetPortCallback(4, ReceivePortMessage, 0);
    if (portResult != 0) {
        NopWirelessError(portResult);
        return FALSE;
    }
    BOOL csOff = GetParentParameter()->mCsFlag == 0;
    u16 sendSize = GetSendBufferSize();
    void *sendBuffer = GetSendBuffer();
    u16 recvSize = GetRecvBufferSize();
    void *recvBuffer = GetRecvBuffer();
    s32 result = StartMPEx(ReceiveMpReply, recvBuffer, recvSize, sendBuffer, sendSize, csOff, 0, 0, 0, 0, 0);
    if (result != 2) {
        NopWirelessError(result);
        return FALSE;
    }
    return TRUE;
}

BOOL PowerOnWireless() {
    s32 result = WM_PowerOn(ReceivePowerOnReply);
    if (result != 2) {
        NopWirelessError(result);
        return FALSE;
    }
    return TRUE;
}

BOOL PowerOffWireless() {
    s32 result = WM_PowerOff(ReceivePowerOffReply);
    if (result != 2) {
        NopWirelessError(result);
        OS_Terminate();
        return FALSE;
    }
    return TRUE;
}

BOOL ResetWireless() {
    s32 result = WM_Reset(ReceiveResetReply);
    if (result != 2) {
        NopWirelessError(result);
        OS_Terminate();
        return FALSE;
    }
    return TRUE;
}

BOOL EndWireless() {
    s32 result = WM_End(ReceiveEndReply);
    if (result != 2) {
        NopWirelessError(result);
        OS_Terminate();
        return FALSE;
    }
    return TRUE;
}

BOOL SetWirelessIndicationCallback() {
    s32 result = SetIndCallback(ReceiveWirelessIndication);
    if (result != 0) {
        SetWirelessState(WIRELESS_STATE_ERROR);
        return FALSE;
    }
    return TRUE;
}

void EnableWirelessIfStopped() {
    switch (GetWirelessState()) {
        case WIRELESS_STATE_INIT:
        case WIRELESS_STATE_DISABLED:
        case WIRELESS_STATE_ENABLED:
            EnableWireless();
            break;
    }
}

void SendWirelessPacket(WirelessPacket *packet, u32 size, u16 aidBits) {
    if (size <= GetParentParameter()->mParentMaxSize) {
        DC_FlushRange(packet, size);
        SendWirelessData(packet, size, aidBits);
    }
}

u32 GetFixedSendBufferSize() {
    return 0x5c0;
}

u32 GetFixedRecvBufferSize() {
    return 0x5c0;
}

u32 GetWirelessWorkSize() {
    u32 size = 0xf00;
    size += GetFixedSendBufferSize() * 2;
    size += GetFixedRecvBufferSize() * 2;
    return size + 0x100;
}

enum BeaconTagWord {};

// Lays out the work memory of the link and fills in what its beacon announces; returns a group id.
u16 InitWireless(WirelessGameParameter *gameParameter, u32 workMemory) {
    u8 ownMac[8];
    GetParentParameter();
    WirelessControl *control = GetWirelessControl();
    u32 remainder = workMemory & 31;
    if (remainder != 0) {
        workMemory += 32 - remainder;
    }
    OS_GetMacAddress(ownMac);
    control->mState = WIRELESS_STATE_INIT;
    control->mRequestedState = 0;
    control->mRole = 0;
    control->mDataPort = 4;
    control->mGgid = WIRELESS_GGID;
    control->mOwnAid = 0;
    control->mWmBuffer = workMemory;
    workMemory += 0xf00;
    control->mSendBuffer = workMemory;
    control->mSendBufferSize = GetFixedSendBufferSize();
    workMemory += control->mSendBufferSize;
    control->mRecvBuffer = workMemory;
    control->mRecvBufferSize = GetFixedRecvBufferSize();
    workMemory += control->mRecvBufferSize;
    control->mBeaconBuffer = workMemory;
    control->mScanParameter = workMemory + 0xc0;
    workMemory += 0xe0;
    WM_Init((void *) control->mWmBuffer, 2);
    control->mIsCallbackSet = SetWirelessIndicationCallback();
    control->mIsConnected = FALSE;
    control->mWasDisconnected = FALSE;
    control->mIsEndResetSent = FALSE;
    control->mIsFinished = FALSE;
    control->mBeaconTags[0].mProtocolId = 15;
    control->mBeaconTags[0].mVersion = 1;
    control->mBeaconTags[0].mEncryption = WIRELESS_SCRAMBLED;
    control->mBeaconTags[1].mProtocolId = gameParameter->mGameTag.mProtocolId;
    control->mBeaconTags[1].mVersion = gameParameter->mGameTag.mVersion;
    control->mBeaconTags[1].mEncryption = gameParameter->mGameTag.mEncryption;
    control->mBeaconTags[1].mSeedOrMatchId = gameParameter->mGameTag.mSeedOrMatchId;
    u16 *firstWords = gameParameter->mFirstWords;
    u16 *secondWords = gameParameter->mSecondWords;
    u32 i = 0;
    for (; firstWords != NULL && i < 12; i++, firstWords++, secondWords++) {
        control->mFirstWords[i] = *firstWords;
        control->mSecondWords[i] = *secondWords;
    }
    BeaconTagWord linkTagWord = (BeaconTagWord) control->mBeaconTagWords[0];
    u32 gameTagWord = control->mBeaconTagWords[1];
    control->mSsid[0] = linkTagWord;
    control->mSsid[1] = gameTagWord;
    ClearTransferMode();
    GetTransfer()->mSendPacket = (WirelessPacket *) workMemory;
    workMemory += control->mSendBufferSize;
    GetTransfer()->mRecvPacket = (WirelessPacket *) workMemory;
    return WM_GetNextTgid();
}

void UpdateTransferSend() {
    WirelessTransfer *transfer = GetTransfer();
    if (transfer->mState == TRANSFER_STATE_WAITING_REPLY) {
        transfer->mTimer--;
        if (transfer->mTimer != 0) {
            return;
        }
        transfer->mState = TRANSFER_STATE_READY;
    }
    if (transfer->mState == TRANSFER_STATE_READY) {
        u32 size = 64 - GetPacketHeaderSize();
        transfer->mSendPacket->BuildPacket(transfer->mData, size, 3, transfer->mTransferId);
        SendWirelessPacket(transfer->mSendPacket, size + GetPacketHeaderSize(), 0xffff);
        transfer->mState = TRANSFER_STATE_WAITING_REPLY;
        transfer->mTimer = 60;
    }
}

void UpdateTransferReceive() {
    WirelessTransfer *transfer = GetTransfer();
    if (transfer->mState == TRANSFER_STATE_READY) {
        if (transfer->mTransferId == TRANSFER_ID_READY) {
            ChildTable *table = GetChildTable();
            s32 i;
            for (i = 0; i < 8; i++) {
                if (table->mChildren[i].mAckRemaining != 0) {
                    u16 aidBit = 1 << table->mChildren[i].mAid;
                    transfer->mSendPacket->BuildPacket(transfer->mData, 0, 0, TRANSFER_ID_READY);
                    SendWirelessPacket(transfer->mSendPacket, GetPacketHeaderSize(), aidBit);
                    table->mChildren[i].mAckRemaining--;
                    return;
                }
            }
            transfer->mTimer--;
            if (transfer->mTimer == 0) {
                transfer->mState = TRANSFER_STATE_DONE;
            }
        } else {
            GetPacketHeaderSize();
            GetFixedSendBufferSize();
            u8 resend = transfer->mRecvPacket->mResend;
            if (resend == 0) {
                if (transfer->mRepliesRemaining == 0) {
                    transfer->mState = TRANSFER_STATE_DONE;
                    return;
                }
                transfer->mRepliesRemaining--;
            }
            transfer->mSendPacket->BuildPacket(transfer->mData, 0, resend, transfer->mTransferId);
            SendWirelessPacket(transfer->mSendPacket, GetPacketHeaderSize(), 0xffff);
        }
    }
}

void UpdateTransfer() {
    switch (GetTransfer()->mMode) {
        case TRANSFER_MODE_SEND:
            UpdateTransferSend();
            break;
        case TRANSFER_MODE_RECEIVE:
            UpdateTransferReceive();
            break;
    }
}

void UpdateWirelessChild() {
    ParentTable *table = GetParentTable();
    switch (GetWirelessState()) {
        case WIRELESS_STATE_SCANNING:
            if (table->mScanTimer != 0) {
                table->mScanTimer--;
            }
            break;
        case WIRELESS_STATE_CHILD_LINKED:
            UpdateTransfer();
            break;
    }
}

void UpdateWirelessParent() {
    if (GetWirelessState() == WIRELESS_STATE_PARENT_LINKED) {
        UpdateTransfer();
    }
}

void UpdateWireless() {
    if (GetWirelessState() != WIRELESS_STATE_FINISHED) {
        if (GetRequestedState() == WIRELESS_STATE_FINISHED) {
            if (GetWirelessState() == WIRELESS_STATE_SCAN_ENDED) {
                ResetWireless();
            }
        } else {
            switch (GetWirelessRole()) {
                case WIRELESS_ROLE_CHILD:
                    UpdateWirelessChild();
                    break;
                case WIRELESS_ROLE_PARENT:
                    UpdateWirelessParent();
                    break;
                default:
                    GetWirelessControl();
                    GetWirelessState();
                    break;
            }
        }
    }
}

void StartWirelessParent() {
    ClearChildTable();
    SetWirelessRole(WIRELESS_ROLE_PARENT);
    EnableWirelessIfStopped();
}

u32 CountFoundParents() {
    u8 role = GetWirelessRole();
    u32 count = 0;
    if (role != WIRELESS_ROLE_CHILD) {
        OS_Terminate();
    }
    if (role == WIRELESS_ROLE_CHILD) {
        ParentTable *table = GetParentTable();
        if (table->mSearchState == PARENT_SEARCH_SCANNING) {
            u32 i;
            for (i = 0; i < 8; i++) {
                if (table->mParents[i].mMacTail != 0) {
                    count++;
                }
            }
        }
    }
    return count;
}

u32 GetParentPeerId(u32 index) {
    return GetParentTable()->mParents[index].mMacTail;
}

u32 CountConnectedChildren() {
    u8 role = GetWirelessRole();
    u32 count = 0;
    if (role != WIRELESS_ROLE_PARENT) {
        OS_Terminate();
    }
    if (role == WIRELESS_ROLE_PARENT) {
        ChildTable *table = GetChildTable();
        if (table->mParentState == PARENT_STATE_OPEN) {
            u32 i;
            for (i = 0; i < 8; i++) {
                if (table->mChildren[i].mMacTail != 0 && table->mChildren[i].mIsConnected != 0) {
                    count++;
                }
            }
        }
    }
    return count;
}

u32 CountReadyChildren() {
    u8 role = GetWirelessRole();
    u32 count = 0;
    if (role != WIRELESS_ROLE_PARENT) {
        OS_Terminate();
    }
    if (role == WIRELESS_ROLE_PARENT) {
        ChildTable *table = GetChildTable();
        if (table->mParentState == PARENT_STATE_OPEN) {
            u32 i;
            for (i = 0; i < 8; i++) {
                if (table->mChildren[i].mMacTail != 0 && table->mChildren[i].mIsReady != 0 &&
                    table->mChildren[i].mIsConnected != 0) {
                    count++;
                }
            }
        }
    }
    return count;
}

u32 GetReadyChildIndex(u32 rank) {
    ChildTable *table = GetChildTable();
    u32 count = 0;
    u32 i;
    for (i = 0; i < 8; i++) {
        if (table->mChildren[i].mMacTail != 0 && table->mChildren[i].mIsReady != 0 &&
            table->mChildren[i].mIsConnected != 0) {
            if (count == rank) {
                return i;
            }
            count++;
        }
    }
    return 0;
}

u32 GetChildPeerId(u32 index) {
    return GetChildTable()->mChildren[index].mMacTail;
}

void DisconnectOtherPeers(u32 peerId) {
    ChildTable *table = GetChildTable();
    u32 i;
    u32 aidBits = 0;
    for (i = 0; i < 8; i++) {
        if (table->mChildren[i].mMacTail != 0 && peerId != table->mChildren[i].mMacTail &&
            table->mChildren[i].mIsConnected != 0) {
            aidBits |= 1 << table->mChildren[i].mAid;
        }
    }
    if (aidBits != 0) {
        DisconnectChildren(aidBits);
    }
}

s32 GetLinkLevelUnlessFinished() {
    if (GetWirelessControl()->mIsFinished != FALSE) {
        return 0;
    }
    return GetLinkLevel();
}

u32 CountPeers() {
    switch (GetWirelessRole()) {
        case WIRELESS_ROLE_CHILD:
            return CountFoundParents();
        case WIRELESS_ROLE_PARENT:
            return CountConnectedChildren();
        default:
            return 0;
    }
}

u32 CountReadyPeers() {
    switch (GetWirelessRole()) {
        case WIRELESS_ROLE_CHILD:
            return 0;
        case WIRELESS_ROLE_PARENT:
            return CountReadyChildren();
        default:
            return 0;
    }
}

u32 GetPeerId(u32 index) {
    switch (GetWirelessRole()) {
        case WIRELESS_ROLE_CHILD:
            return GetParentPeerId(index);
        case WIRELESS_ROLE_PARENT:
            return GetChildPeerId(index);
        default:
            return 0;
    }
}

u32 GetReadyPeerId(s32 rank) {
    return GetPeerId(GetReadyChildIndex(rank));
}

void StartTransferSend(void *data, s32 size, s32 transferId) {
    WirelessTransfer *transfer = GetTransfer();
    if (transferId <= 240) {
        transfer->mMode = TRANSFER_MODE_SEND;
        transfer->mState = TRANSFER_STATE_READY;
        transfer->mBuffer = data;
        transfer->mData = data;
        transfer->mBufferSize = size;
        transfer->mDataSize = size;
        transfer->mTimer = 120;
        transfer->mRepliesRemaining = 0;
        transfer->mTransferId = transferId;
    }
}

void StartReadyReceive() {
    WirelessTransfer *transfer = GetTransfer();
    if (GetWirelessRole() == WIRELESS_ROLE_PARENT) {
        transfer->mMode = TRANSFER_MODE_RECEIVE;
        transfer->mState = TRANSFER_STATE_WAITING_FIRST;
        transfer->mBuffer = NULL;
        transfer->mData = NULL;
        transfer->mBufferSize = 0;
        transfer->mDataSize = 0;
        transfer->mTimer = 120;
        transfer->mRepliesRemaining = 0;
        transfer->mTransferId = TRANSFER_ID_READY;
    }
}

void StartTransferReceive(void *buffer) {
    WirelessTransfer *transfer = GetTransfer();
    transfer->mMode = TRANSFER_MODE_RECEIVE;
    transfer->mState = TRANSFER_STATE_WAITING_FIRST;
    transfer->mBuffer = buffer;
    transfer->mData = buffer;
    transfer->mBufferSize = 48;
    transfer->mDataSize = 0;
    transfer->mTimer = 120;
    transfer->mRepliesRemaining = 0;
    transfer->mTransferId = TRANSFER_ID_NONE;
}

BOOL IsTransferSendDone() {
    switch (GetWirelessRole()) {
        case WIRELESS_ROLE_CHILD:
        case WIRELESS_ROLE_PARENT:
            switch (GetWirelessState()) {
                case WIRELESS_STATE_PARENT_LINKED:
                case WIRELESS_STATE_CHILD_LINKED:
                    if (GetTransfer()->mState == TRANSFER_STATE_DONE) {
                        return TRUE;
                    }
                    break;
            }
            break;
    }
    return FALSE;
}

BOOL IsTransferReceiveDone() {
    switch (GetWirelessRole()) {
        case WIRELESS_ROLE_CHILD:
        case WIRELESS_ROLE_PARENT:
            switch (GetWirelessState()) {
                case WIRELESS_STATE_PARENT_LINKED:
                case WIRELESS_STATE_CHILD_LINKED:
                    if (GetTransfer()->mState == TRANSFER_STATE_DONE) {
                        return TRUE;
                    }
                    break;
            }
            break;
    }
    return FALSE;
}

BOOL HasConnectedPeer() {
    if (GetWirelessRole() == WIRELESS_ROLE_PARENT) {
        ChildTable *table = GetChildTable();
        s32 i;
        for (i = 0; i < 8; i++) {
            if (table->mChildren[i].mMacTail != 0 && table->mChildren[i].mIsConnected != 0) {
                return TRUE;
            }
        }
        return FALSE;
    }
    return GetConnectedFlag();
}

BOOL HasReadyPeer() {
    if (CountReadyPeers()) {
        return TRUE;
    }
    return FALSE;
}

void RequestWirelessEnd() {
    SetRequestedState(WIRELESS_STATE_FINISHED);
    switch (GetWirelessState()) {
        case WIRELESS_STATE_INIT:
        case WIRELESS_STATE_DISABLED:
            WM_Finish();
            SetWirelessFinished(TRUE);
            break;
        case WIRELESS_STATE_PARENT_OPEN:
        case WIRELESS_STATE_CHILD_JOINED:
            if (GetConnectedFlag() == FALSE) {
                WirelessControl *control = GetWirelessControl();
                ResetWireless();
                control->mIsEndResetSent = TRUE;
            }
            break;
    }
}

BOOL IsWirelessFinished() {
    return GetWirelessControl()->mIsFinished;
}

void SetBeaconState(u32 state) {
    if (gBeaconDebugPrint != NULL) {
        gBeaconDebugPrint("%s -> ", gBeaconStateNames[gBeaconDownload->mState]);
    }
    gBeaconDownload->mState = state;
    if (gBeaconDebugPrint != NULL) {
        gBeaconDebugPrint("%s\n", gBeaconStateNames[gBeaconDownload->mState]);
    }
}

void SetBeaconError(s32 errorCode) {
    if (gBeaconDownload->mState - BEACON_STATE_ERROR > 1) {
        gBeaconDownload->mErrorCode = errorCode;
    }
}

BOOL StartBeaconSearch() {
    if (gBeaconDownload->mState == BEACON_STATE_CONNECTED) {
        OS_Terminate();
    }
    SetBeaconState(BEACON_STATE_SCANNING);
    gBeaconDownload->mScanBssidHalves[2] = 0xffff;
    gBeaconDownload->mScanBssidHalves[1] = 0xffff;
    gBeaconDownload->mScanBssidHalves[0] = 0xffff;
    if (!StartBeaconScan()) {
        SetBeaconState(BEACON_STATE_ERROR);
        if (gBeaconDownload->mEventCallback != NULL) {
            gBeaconDownload->mEventCallback(BEACON_EVENT_ERROR);
        }
        return FALSE;
    }
    gBeaconDownload->mReceiveState = BEACON_RECEIVE_SEARCHING;
    if (gBeaconDownload->mEventCallback != NULL) {
        gBeaconDownload->mEventCallback(BEACON_EVENT_SEARCHING);
    }
    return TRUE;
}

// Starts a scan on one channel for a delivery, stepping through the allowed channels.
BOOL StartBeaconScan() {
    if (gBeaconDownload->mState != BEACON_STATE_SCANNING) {
        OS_Terminate();
    }
    u16 allowed = WM_GetAllowedChannel();
    s32 i;
    if (allowed == 0x8000) {
        SetBeaconError(3);
        return FALSE;
    }
    if (allowed == 0) {
        SetBeaconError(22);
        return FALSE;
    }
    u16 *cursor = &gBeaconDownload->mChannelCursor;
    s32 channel = *cursor;
    // A cursor above the channel numbers means no host yet: move on to the next allowed channel.
    if ((u32) channel >= 16) {
        channel -= 16;
        for (i = 0; i < 13; i++) {
            channel = (channel + 1) % 13;
            if (allowed & 1 << channel) {
                break;
            }
        }

        gBeaconDownload->mChannelCursor = channel + 16;
        gBeaconDownload->mScanChannel = channel + 1;
    } else {
        gBeaconDownload->mScanChannel = channel;
    }
    gBeaconDownload->mScanPeriod = 220;
    gBeaconDownload->mScanBuffer = gBeaconDownload->mBeaconBuffer;
    if (gBeaconDownload->mReceiveState == BEACON_RECEIVE_PARENT_CHOSEN) {
        s32 j;
        for (j = 0; j < 6; j++) {
            gBeaconDownload->mScanBssid[j] = gBeaconDownload->mParentMacAddress[j];
        }
    }
    s32 result = StartScan(ReceiveBeaconScanReply, &gBeaconDownload->mScanBuffer);
    if (result != 2) {
        SetBeaconError(result);
        return FALSE;
    }
    return TRUE;
}

// Handles one scan result: takes up a host with the right id and stores the chunk it sends.
void ReceiveBeaconScanReply(WirelessMessage *message) {
    if (message->mResultCode != 0) {
        SetBeaconError(message->mResultCode);
        SetBeaconState(BEACON_STATE_ERROR);
        if (gBeaconDownload->mEventCallback != NULL) {
            gBeaconDownload->mEventCallback(BEACON_EVENT_ERROR);
        }
        return;
    }
    if (gBeaconDownload->mState != BEACON_STATE_SCANNING) {
        if (!StopBeaconScan()) {
            SetBeaconState(BEACON_STATE_ERROR);
            if (gBeaconDownload->mEventCallback != NULL) {
                gBeaconDownload->mEventCallback(BEACON_EVENT_ERROR);
            }
        }
        return;
    }
    switch (message->mReplyState) {
        case 3:
            return;
        case 4:
            break;
        case 5:
            DC_InvalidateRange(gBeaconDownload->mBeaconBuffer, 0xc0);
            if (message->mGameInfoLength < 8 || message->mGameInfo.mGgid != BEACON_GGID) {
                if (gBeaconDebugPrint != NULL) {
                    gBeaconDebugPrint("not my parent ggid (%d != %d)\n", message->mGameInfo.mGgid, BEACON_GGID);
                }
            } else {
                gBeaconDownload->mLinkLevel = message->mAid;
                if (gBeaconDownload->mReceiveState == BEACON_RECEIVE_SEARCHING) {
                    s32 i;
                    ResetBeaconDownload(&message->mGameInfo.mUserGameInfo);
                    for (i = 0; i < 6; i++) {
                        gBeaconDownload->mParentMacAddress[i] = message->mMacAddress[i];
                    }
                    // From now on the scan stays on the channel of this host.
                    gBeaconDownload->mChannelCursor -= 15;
                    if (gBeaconDownload->mEventCallback != NULL) {
                        gBeaconDownload->mEventCallback(BEACON_EVENT_PARENT_FOUND);
                    }
                }
                if (StoreBeaconChunk(&message->mGameInfo.mUserGameInfo)) {
                    gBeaconDownload->mReceiveState = BEACON_RECEIVE_COMPLETE;
                    StopBeaconDownload();
                    return;
                }
            }
            break;
    }
    if (!StartBeaconScan()) {
        SetBeaconState(BEACON_STATE_ERROR);
        if (gBeaconDownload->mEventCallback != NULL) {
            gBeaconDownload->mEventCallback(BEACON_EVENT_ERROR);
        }
    }
}

BOOL StopBeaconScan() {
    s32 result = WM_EndScan(ReceiveBeaconScanEndReply);
    if (result != 2) {
        SetBeaconError(result);
        return FALSE;
    }
    return TRUE;
}

void ReceiveBeaconScanEndReply(WirelessMessage *message) {
    if (message->mResultCode != 0) {
        SetBeaconError(message->mResultCode);
    } else {
        SetBeaconState(BEACON_STATE_IDLE);
    }
}

void ReceiveBeaconEndReply(WirelessMessage *message) {
    if (message->mResultCode != 0) {
        SetBeaconState(10);
    } else {
        SetBeaconState(BEACON_STATE_STOP);
        if (gBeaconDownload->mEventCallback != NULL) {
            gBeaconDownload->mEventCallback(BEACON_EVENT_STOPPED);
        }
    }
}

BOOL StartBeaconRadio() {
    gBeaconDownload->mErrorCode = 0;
    if (InitBeaconRadio()) {
        return TRUE;
    }
    return FALSE;
}

void ReceiveBeaconIndication(WirelessMessage *message) {
    if (message->mResultCode == 8) {
        SetBeaconState(BEACON_STATE_ERROR);
        if (gBeaconDownload->mEventCallback != NULL) {
            gBeaconDownload->mEventCallback(BEACON_EVENT_ERROR);
        }
        OS_Terminate();
    }
}

BOOL InitBeaconRadio() {
    SetBeaconState(BEACON_STATE_BUSY);
    s32 result = WM_Initialize(gBeaconDownload, ReceiveBeaconInitReply, 2);
    if (result != 2) {
        SetBeaconError(result);
        SetBeaconState(10);
        return FALSE;
    }
    return TRUE;
}

void ReceiveBeaconInitReply(WirelessMessage *message) {
    if (message->mResultCode != 0) {
        SetBeaconError(message->mResultCode);
        SetBeaconState(10);
    } else {
        s32 result = SetIndCallback(ReceiveBeaconIndication);
        if (result != 0) {
            SetBeaconError(result);
            SetBeaconState(10);
        } else {
            SetBeaconState(BEACON_STATE_IDLE);
            StartBeaconSearch();
        }
    }
}

BOOL EndBeaconRadio() {
    if (gBeaconDownload->mState != BEACON_STATE_IDLE) {
        OS_Terminate();
    }
    SetBeaconState(BEACON_STATE_BUSY);
    if (WM_End(ReceiveBeaconEndReply) != 2) {
        SetBeaconState(BEACON_STATE_ERROR);
        if (gBeaconDownload->mEventCallback != NULL) {
            gBeaconDownload->mEventCallback(BEACON_EVENT_ERROR);
        }
        return FALSE;
    }
    return TRUE;
}

void StopBeaconDownload() {
    if (gBeaconDownload->mState == BEACON_STATE_IDLE) {
        EndBeaconRadio();
    } else {
        ResetBeaconRadio();
    }
}

BOOL ResetBeaconRadio() {
    SetBeaconState(BEACON_STATE_BUSY);
    s32 result = WM_Reset(ReceiveBeaconResetReply);
    if (result != 2) {
        SetBeaconError(result);
        return FALSE;
    }
    return TRUE;
}

void ReceiveBeaconResetReply(WirelessMessage *message) {
    if (message->mResultCode != 0) {
        SetBeaconState(BEACON_STATE_ERROR);
        SetBeaconError(message->mResultCode);
        if (gBeaconDownload->mEventCallback != NULL) {
            gBeaconDownload->mEventCallback(BEACON_EVENT_ERROR);
        }
    } else {
        SetBeaconState(BEACON_STATE_IDLE);
        EndBeaconRadio();
    }
}

BOOL StartBeaconDownload(u8 *dataBuffer, void (*eventCallback)(u32), u32 workMemory) {
    BeaconDownload *work = (BeaconDownload *) ((workMemory + 31) & ~31);
    gBeaconDownload = work;
    work->mState = BEACON_STATE_STOP;
    gBeaconDownload->mReceiveState = BEACON_RECEIVE_INIT;
    gBeaconDownload->mDataBuffer = dataBuffer;
    gBeaconDownload->mChunkCount = 0;
    gBeaconDownload->mReceivedChunkCount = 0;
    gBeaconDownload->mEventCallback = eventCallback;
    gBeaconDownload->mChannelCursor = 16;
    gBeaconDownload->mHasInfoChunk = FALSE;
    gBeaconDownload->mLinkLevel = -1;
    return StartBeaconRadio();
}

void ResetBeaconDownload(UserGameInfo *info) {
    gBeaconDownload->mHasInfoChunk = FALSE;
    gBeaconDownload->mReceiveState = BEACON_RECEIVE_PARENT_CHOSEN;
    gBeaconDownload->mChecksum = info->mUnk_00_h;
    gBeaconDownload->mDataSize = info->mUnk_04_w;
    BeaconDownload *work = gBeaconDownload;
    work->mChunkCount = (work->mDataSize - 1) / BEACON_CHUNK_SIZE + 1;
    gBeaconDownload->mReceivedChunkCount = 0;
    gBeaconDownload->mMismatchCount = 0;
    s32 i;
    for (i = 0; i < gBeaconDownload->mChunkCount; i++) {
        gBeaconDownload->mChunkReceived[i] = 0;
    }
}

// Stores one chunk of the delivery. TRUE once every chunk has arrived.
BOOL StoreBeaconChunk(UserGameInfo *info) {
    BeaconDownload *work = gBeaconDownload;
    if (work->mChecksum != info->mUnk_00_h || work->mDataSize != info->mUnk_04_w) {
        // Only after many chunks of another delivery does it start over with that one.
        u32 mismatches = work->mMismatchCount++;
        if (mismatches >= 16) {
            ResetBeaconDownload(info);
            if (gBeaconDownload->mEventCallback != NULL) {
                gBeaconDownload->mEventCallback(BEACON_EVENT_DATA_CHANGED);
            }
        } else {
            return FALSE;
        }
    }
    u32 chunk = info->mUnk_02_h;
    if (chunk == BEACON_INFO_CHUNK) {
        MIi_CpuCopy32(info->mUnk_08_b, &gBeaconDownload->mInfoChunk, BEACON_CHUNK_SIZE);
        gBeaconDownload->mHasInfoChunk = TRUE;
    } else {
        gBeaconDownload->mChunkIndex = chunk;
        work = gBeaconDownload;
        if (info->mUnk_02_h >= work->mChunkCount) {
            if (work->mEventCallback != NULL) {
                work->mEventCallback(BEACON_EVENT_ERROR);
            }
            SetBeaconState(BEACON_STATE_ERROR);
        }
        work = gBeaconDownload;
        u8 *flags = work->mChunkReceived;
        if (flags[info->mUnk_02_h] == 0) {
            flags[info->mUnk_02_h] = 1;
            work = gBeaconDownload;
            chunk = info->mUnk_02_h;
            if (chunk == work->mChunkCount - 1) {
                chunk *= BEACON_CHUNK_SIZE;
                MIi_CpuCopy32(info->mUnk_08_b, work->mDataBuffer + chunk, work->mDataSize - chunk);
            } else {
                MIi_CpuCopy32(info->mUnk_08_b, work->mDataBuffer + chunk * BEACON_CHUNK_SIZE, 104);
            }
            gBeaconDownload->mReceivedChunkCount++;
            work = gBeaconDownload;
            if (work->mReceivedChunkCount == work->mChunkCount) {
                if (work->mEventCallback != NULL) {
                    work->mEventCallback(BEACON_EVENT_COMPLETE);
                }
                return TRUE;
            }
        }
    }
    return FALSE;
}

u16 ComputeRotatingChecksum(u16 *data, u32 size) {
    u16 sum = 0;
    u16 i = 0;
    u32 halfCount = size >> 1;
    for (; i < halfCount; i++) {
        sum += data[i];
        sum = (sum << 1) | (sum >> 15);
    }
    return sum;
}

u16 GetReceivedChunkCount() {
    return gBeaconDownload->mReceivedChunkCount;
}

u16 GetDownloadChunkCount() {
    return gBeaconDownload->mChunkCount;
}

u32 GetDownloadSize() {
    return gBeaconDownload->mDataSize;
}

BOOL IsDownloadChecksumOk() {
    u16 sum = ComputeRotatingChecksum((u16 *) gBeaconDownload->mDataBuffer, gBeaconDownload->mDataSize);
    return gBeaconDownload->mChecksum == sum;
}

s32 GetBeaconLinkLevel() {
    return gBeaconDownload->mLinkLevel;
}

u32 GetBeaconDownloadWorkSize() {
    return 0x1300;
}

BeaconInfoChunk *GetBeaconInfoChunk() {
    if (gBeaconDownload->mHasInfoChunk != FALSE) {
        return &gBeaconDownload->mInfoChunk;
    }
    return NULL;
}
