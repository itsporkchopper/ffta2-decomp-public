#include "types.h"

typedef struct {
    u8 pad0[0x94];
    u8 h94[4];
    u32 a98;
    u32 a9c;
    u32 aa0;
    u32 aa4;
    s32 aa8;
    s32 aac;
    s32 ab0;
    s32 ab4;
    s32 ab8;
    s32 abc;
    s32 n : 4;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
} S;

extern S gSndPlayers[];

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u32 fl;
    u8 b8;
    u8 b9;
    u8 ba;
    u8 bb;
} P;

u32 Map_GetTileSurfaceConnectionFlags(P *a, P *b, s8 c, s8 d)
{
    u32 fa = a->fl;
    u32 r = 0;
    u32 fb;
    if (fa & 2) {
        r |= 0x8000;
    }
    fb = b->fl;
    if (fb & 2) {
        r |= 0x4000;
    }
    if ((fa & 0x40) != 0 && (fb & 0x40) != 0) {
        u32 k = a->b9;
        u32 ob = b->b9;
        u32 y1;
        u32 x1;
        if (k != ob) {
            return r;
        }
        y1 = b->b1;
        x1 = a->b1;
        if (x1 == y1) {
            if (a->b8 != b->b8) {
                return r;
            }
            switch (k) {
            case 0:
            case 2:
                if (d != 0) {
                    return r;
                }
                break;
            case 1:
            case 3:
                if (c != 0) {
                    return r;
                }
                break;
            }
            return r | 3;
        }
        if (x1 > y1) {
            if (y1 != x1 - a->b8) {
                return r;
            }
        } else {
            if (x1 != y1 - b->b8) {
                return r;
            }
        }
        switch (k) {
        case 0:
        case 2:
            if (c != 0) {
                return r;
            }
            break;
        case 1:
        case 3:
            if (d != 0) {
                return r;
            }
            break;
        }
        return r | 3;
    } else if ((fa & 0x40) != 0) {
        u32 y1 = b->b1;
        u32 x1 = a->b1;
        if (x1 == y1) {
            switch (a->b9) {
            case 0:
                if (c != 0 || d < 0) {
                    return r;
                }
                break;
            case 1:
                if (d != 0 || c > 0) {
                    return r;
                }
                break;
            case 2:
                if (c != 0 || d > 0) {
                    return r;
                }
                break;
            case 3:
                if (d != 0 || c < 0) {
                    return r;
                }
                break;
            }
            return r | 1;
        }
        if (y1 != x1 - a->b8) {
            return r;
        }
        switch (a->b9) {
        case 0:
            if (c != 0 || d > 0) {
                return r;
            }
            break;
        case 1:
            if (d != 0 || c < 0) {
                return r;
            }
            break;
        case 2:
            if (c != 0 || d < 0) {
                return r;
            }
            break;
        case 3:
            if (d != 0 || c > 0) {
                return r;
            }
            break;
        }
        return r | 1;
    } else if ((fb & 0x40) != 0) {
        if (Map_GetTileSurfaceConnectionFlags(b, a, -c, -d) & ~0xc000) {
            r |= 2;
        }
        return r;
    } else {
        if (a->b1 == b->b1) {
            r |= 4;
        }
        return r;
    }
}
