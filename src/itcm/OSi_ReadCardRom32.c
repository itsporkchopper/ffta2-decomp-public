#include "types.h"

void OSi_ReadCardRom32(u32 rom, u8 *dst, s32 len) {
    u32 ctrl = (*(u32 *)0x27ffe60 & ~0x7000000) | 0xa1000000;
    s32 off = -(s32)(rom & 0x1ff);
    u32 st;
    u32 hi;
    while (*(vu32 *)0x40001a4 & 0x80000000) {
    }
    *(vu8 *)0x40001a1 = 0x80;
    rom += off;
    if (off >= len) {
        return;
    }
    hi = rom >> 8;
    do {
        *(vu8 *)0x40001a8 = 0xb7;
        *(vu8 *)0x40001a9 = rom >> 24;
        *(vu8 *)0x40001aa = rom >> 16;
        *(vu8 *)0x40001ab = hi;
        *(vu8 *)0x40001ac = rom;
        *(vu8 *)0x40001ad = 0;
        *(vu8 *)0x40001ae = 0;
        *(vu8 *)0x40001af = 0;
        *(vu32 *)0x40001a4 = ctrl;
        do {
            st = *(vu32 *)0x40001a4;
            if (st & 0x800000) {
                u32 word = *(vu32 *)0x4100010;
                if (off >= 0 && off < len) {
                    *(u32 *)(dst + off) = word;
                }
                off += 4;
            }
        } while (st & 0x80000000);
        hi += 2;
        rom += 0x200;
    } while (off < len);
}
