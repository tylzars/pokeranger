#include "Wireless/wireless_packet.h"
#include "Wireless/packet_scramble_seed.h"
#include "Wireless/packet_header_size.h"
#include "Wireless/wireless_state.h"
#include "Save/save_store.h"
#include "interrupt_and_copy_declarations.h"
#include "Wireless/wireless_link.h"

// XORs the words with a linear congruential stream; the same call scrambles and unscrambles.
u32 ScramblePacketWords(u32 seed, u32 size, u32 *data) {
    u32 i = 0;
    u32 wordCount = size >> 2;
    u32 *word = data;
    for (; i < wordCount; i++) {
        u16 high;
        u16 low;
        seed = seed * 0x5d588b65 + 0x269ec3;
        high = seed >> 16;
        seed = seed * 0x5d588b65 + 0x269ec3;
        low = seed >> 16;
        *word ^= (high << 16) | low;
        word++;
    }
    return seed;
}

// All after the link tag is scrambled when the beacon's link tag asks for it.
void WirelessPacket::BuildPacket(void *data, u32 size, u32 resend, u32 transferId) {
    WirelessTag *tags = GetBeaconTags();
    mLinkTag.mProtocolId = tags[0].mProtocolId;
    mLinkTag.mVersion = tags[0].mVersion;
    mLinkTag.mScrambleMode = tags[0].mScrambleMode;
    mLinkTag.mSeedOrMatchId = MakeScrambleSeed();
    mGameTag.mProtocolId = tags[1].mProtocolId;
    mGameTag.mVersion = tags[1].mVersion;
    mGameTag.mScrambleMode = tags[1].mScrambleMode;
    mGameTag.mSeedOrMatchId = 0;
    mTransferId = transferId;
    mResend = resend;
    mCrc = GetCRC16(0, data, size);
    mHeaderSize = GetPacketHeaderSize();
    mDataSize = size;
    if (size != 0) {
        MI_CpuCopy8(data, (u8 *) this + mHeaderSize, size);
    }
    NopWirelessPacket(this);
    if (tags[0].mScrambleMode == WIRELESS_SCRAMBLED) {
        ScramblePacketWords(mLinkTag.mSeedOrMatchId, size + mHeaderSize - sizeof(WirelessTag), (u32 *) &mGameTag);
    }
}

struct WirelessPacketView {
    u32 mIdAndVersion : 12;
    u32 mScrambleMode : 4;
    u32 mSeed : 16;
    u32 mScrambledHeader[2];
    u32 mHeaderSize : 8;
    u32 mDataSize : 24;
    u32 mData[1];
};

void UnscrambleWirelessPacket(WirelessPacketView *packet) {
    GetBeaconTags();
    if (packet->mScrambleMode == WIRELESS_SCRAMBLED) {
        u32 seed = ScramblePacketWords(packet->mSeed, 12, packet->mScrambledHeader);
        ScramblePacketWords(seed, packet->mHeaderSize + packet->mDataSize - 16, packet->mData);
    }
}

BOOL IsPacketCrcOk(WirelessPacket *packet) {
    if (packet->mCrc == GetCRC16(0, (u8 *) packet + packet->mHeaderSize, packet->mDataSize)) {
        return TRUE;
    }
    return FALSE;
}
