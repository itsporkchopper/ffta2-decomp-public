#include "types.h"

typedef struct { u8 p0[2]; u16 f2; u16 f4; u16 f6; u8 p8[8]; u32 f10; u16 f14; u16 f16; u32 f18; u32 f1c; } G;
extern G gWirelessSession;

void Wireless_SetPhase(u32 v)
{
    if (gWirelessSession.f1c == v) return;
    gWirelessSession.f1c = v;
    gWirelessSession.f10 = 0;
    gWirelessSession.f6 = 0;
    gWirelessSession.f2 = 0;
}
