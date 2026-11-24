#include "types.h"

typedef struct R {
    u32 f0;
    u8 pad[0x40];
    u8 f44, f45;
    s8 f46, f47;
} R;

u32 BattleSlot_GetProperty(R *r, s32 id)
{
    if (r == 0) {
        return 0;
    }
    if (id < 0x2b) {
        id = 0x2b;
    } else if (id > 0x4a) {
        id = 0x4a;
    }
    switch (id - 0x2c) {
    case 0: return *(u16 *)((u8 *)r + 0x4);
    case 1: return *(u16 *)((u8 *)r + 0x6);
    case 2: return *(u8 *)((u8 *)r + 0x8);
    case 3: return *(u8 *)((u8 *)r + 0x9);
    case 4: return *(u8 *)((u8 *)r + 0xa);
    case 5: return *(u8 *)((u8 *)r + 0xb);
    case 6: return *(s16 *)((u8 *)r + 0x12);
    case 7: return *(s16 *)((u8 *)r + 0x10);
    case 8: return *(u8 *)((u8 *)r + 0xf);
    case 9: return *(u8 *)((u8 *)r + 0xc);
    case 10: return *(u8 *)((u8 *)r + 0xd);
    case 11: return *(u8 *)((u8 *)r + 0xe);
    case 12: return *(u32 *)((u8 *)r + 0x14);
    case 13: return *(u16 *)((u8 *)r + 0x18);
    case 14: return *(u8 *)((u8 *)r + 0x1a);
    case 15: return *(u8 *)((u8 *)r + 0x1c);
    case 16: return *(u8 *)((u8 *)r + 0x1e);
    case 17: return *(u8 *)((u8 *)r + 0x1f);
    case 18: return *(u8 *)((u8 *)r + 0x20);
    case 19: return *(u8 *)((u8 *)r + 0x1d);
    case 25: return (u32)r + 0x44;
    case 26: return r->f46;
    case 27: return r->f47;
    case 28: return r->f44;
    case 29: return r->f45;
    case 30: return r->f0;
    case 20: return (u32)r + 0x24;
    case 21: return (u32)r + 0x3c;
    case 22: return *(u8 *)((u8 *)r + 0x21);
    case 23: return *(u8 *)((u8 *)r + 0x22);
    case 24: return *(u8 *)((u8 *)r + 0x23);
    }
    return 0;
}
