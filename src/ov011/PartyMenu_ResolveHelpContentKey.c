#include "types.h"

typedef struct {
    u32 w0;
    u16 h4;
    u16 h6;
    u32 w8;
    s32 pad : 9;
    s32 f9 : 1;
    s32 f10 : 1;
    s32 pad2 : 3;
    s32 f14 : 1;
    s32 f15 : 1;
    s32 f16 : 1;
} Arg;

typedef struct {
    u8 pad0[0x6c];
    s32 *p6c;
    u8 pad70[0x5ec - 0x70];
    u16 h5ec;
} Self;

extern s32 Unit_GetProperty(s32, s32);
extern s32 UnitData_GetProperty(s32, s32, s32);

u16 PartyMenu_ResolveHelpContentKey(Self *self, s32 b, u32 c) {
    u16 r = 0xffff;
    switch (self->h5ec) {
    case 1:
        r = Unit_GetProperty(*self->p6c, 0xd);
        break;
    case 2:
    case 3:
    case 20:
        if (b == 0x1c) {
            if (self->h5ec == 3) {
                r = 0xcb9f;
            } else {
                r = 0xc360;
            }
        } else {
            r = ((u16 *)Unit_GetProperty(*self->p6c, 0x25))[b - 0x17] + 0x9858;
        }
        break;
    case 4:
    case 5:
        switch (b - 0x60) {
        case 0:
            r = (u8)Unit_GetProperty(*self->p6c, 0xa) + 0x7530;
            break;
        case 1:
            r = (u8)Unit_GetProperty(*self->p6c, 0xb) + 0x7530;
            break;
        case 2:
            r = 0x7586;
            break;
        case 3: {
            u16 v = Unit_GetProperty(*self->p6c, 0x28);
            if (v == 0) {
                r = v + 0x7530;
            } else {
                r = v + 0x7918;
            }
            break;
        }
        case 4: {
            u16 v = Unit_GetProperty(*self->p6c, 0x29);
            if (v == 0) {
                r = v + 0x7530;
            } else {
                r = v + 0x7918;
            }
            break;
        }
        }
        break;
    case 16:
        if (c == 0) {
            r = 0xcba3;
        } else {
            r = c + 0x7918;
        }
        break;
    case 13:
    case 15:
        r = c + 0x7918;
        break;
    case 17:
        if (c == 0) {
            r = 0xcba3;
        } else {
            r = c + 0x7530;
        }
        break;
    case 9:
        r = b + 0xa028;
        break;
    case 6: {
        Arg *a = (Arg *)c;
        if (a->f9 || a->f10) {
            r = UnitData_GetProperty((u8)Unit_GetProperty(*self->p6c, 4), (u8)a->h4, 0x4e);
        } else if (a->f14) {
            r = 0xcb28;
        } else if (a->f15) {
            r = 0xcb9b;
        } else if (a->f16) {
            r = 0xcb9c;
        } else {
            r = a->h6;
        }
        break;
    }
    }
    return r;
}
