#include "types.h"

void GX_VRAMCNT_SetLCDC_(u32 bankMask)
{
    if (bankMask & 0x1) {
        *(volatile u8 *)0x04000240 = 0x80;
    }
    if (bankMask & 0x2) {
        *(volatile u8 *)0x04000241 = 0x80;
    }
    if (bankMask & 0x4) {
        *(volatile u8 *)0x04000242 = 0x80;
    }
    if (bankMask & 0x8) {
        *(volatile u8 *)0x04000243 = 0x80;
    }
    if (bankMask & 0x10) {
        *(volatile u8 *)0x04000244 = 0x80;
    }
    if (bankMask & 0x20) {
        *(volatile u8 *)0x04000245 = 0x80;
    }
    if (bankMask & 0x40) {
        *(volatile u8 *)0x04000246 = 0x80;
    }
    if (bankMask & 0x80) {
        *(volatile u8 *)0x04000248 = 0x80;
    }
    if (bankMask & 0x100) {
        *(volatile u8 *)0x04000249 = 0x80;
    }
}
