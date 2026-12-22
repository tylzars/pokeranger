#pragma once

#include "types.h"

s32 IsPacketCrcOk(u8 *packet);

struct WirelessPacketView;
void UnscrambleWirelessPacket(WirelessPacketView *packet);

struct WirelessPacket;

u32 XorWithRandom(u32 seed, u32 size, u32 *data);
