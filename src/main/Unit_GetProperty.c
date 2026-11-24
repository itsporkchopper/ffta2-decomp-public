#include "types.h"

typedef struct R {
    u32 f0;
    u8 f4, f5, f6, f7, f8, f9;
    u16 fa;
    u16 fc;
    u8 fe, ff;
    u16 f10, f12;
    u8 f14;
    u8 pad15[3];
    u16 f18;
    u8 f1a, f1b, f1c, f1d, f1e, f1f, f20, f21, f22, f23, f24, f25;
    u8 pad26[0x0e];
    u16 f34, f36, f38, f3a, f3c, f3e, f40, f42;
    u8 f44[10];
    u16 f4e, f50;
} R;

u32 Unit_GetProperty(R *r, s32 id)
{
    if (r == 0) {
        return 0;
    }
    if (id < 0) {
        id = 0;
    } else if (id > 0x29) {
        id = 0x29;
    }
    if (r->fa & 0x40) {
        if (id > 0xd) {
            return 0;
        }
    }
    switch (id) {
    case 1: return r->f0;
    case 2: return r->f4;
    case 3: return r->f8;
    case 9: return r->fc & 0x7fff;
    case 4: return r->f5;
    case 5: return r->f7;
    case 6: return r->f6;
    case 7: return r->f9;
    case 10: return r->fe;
    case 11: return r->ff;
    case 8: return r->fa;
    case 12: return r->f10;
    case 13: return r->f12;
    case 14: return r->f1a;
    case 15: return r->f1b;
    case 16: return r->f14;
    case 18: return r->f18;
    case 17: return r->f1c;
    case 19: return (u32)&r->f1d;
    case 20: return r->f1d;
    case 21: return r->f1e;
    case 22: return r->f1f;
    case 23: return r->f20;
    case 24: return r->f21;
    case 25: return r->f22;
    case 26: return r->f23;
    case 27: return r->f24;
    case 28: return r->f25;
    case 29: return r->f34;
    case 30: return r->f36;
    case 31: return r->f38;
    case 32: return r->f3a;
    case 33: return r->f3c;
    case 34: return r->f3e;
    case 35: return r->f40;
    case 36: return r->f42;
    case 37: return (u32)r->f44;
    case 38: return (u32)r + 0x4e;
    case 39: return (u32)r + 0x28;
    case 40: return r->f4e;
    case 41: return r->f50;
    }
    return 0;
}
