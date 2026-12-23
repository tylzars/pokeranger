#pragma once

#include "types.h"

BOOL IsPacketCrcOk(struct WirelessPacket *packet);

struct WirelessPacketView;
void UnscrambleWirelessPacket(WirelessPacketView *packet);

struct WirelessPacket;

u32 ScramblePacketWords(u32 seed, u32 size, u32 *data);
