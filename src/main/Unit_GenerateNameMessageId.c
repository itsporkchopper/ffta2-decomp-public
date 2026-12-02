#include "types.h"

extern u32 Unit_GetDataProperty(void *unit, u32 n);
extern u32 Rand_NextU32(u32 n);

u16 Unit_GenerateNameMessageId(void *unit)
{
    u32 messageBase;
    u32 messageCount;

    switch (Unit_GetDataProperty(unit, 0x7f) & 0xff) {
    case 0:
    default:
        messageBase = 0x44;
        messageCount = 0xc6;
        break;
    case 1:
        messageBase = 0x119;
        messageCount = 0x95;
        break;
    case 2:
        messageBase = 0x1bd;
        messageCount = 0xcc;
        break;
    }
    return messageBase + Rand_NextU32(0) % messageCount;
}
