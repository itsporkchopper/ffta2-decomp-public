#include "types.h"

typedef struct {
    u8 b0, b1, b2, b3;
    u16 h4, h6, h8, ha, hc, he, h10, h12, h14, h16, h18;
} O;
typedef struct {
    u8 b0, b1;
    u8 pad2[2];
    u16 h4, h6, h8;
    u8 pad[0x1a - 0xa];
    u8 b1a;
    u8 pad1b[0x24 - 0x1b];
    u16 h24, h26, h28, h2a, h2c, h2e, h30;
} I;

extern s32 UnitData_GetProperty(s32 a, s32 b, s32 c);

void Unit_BuildPlacementConfigFromEventTemplate(O *o, I *i)
{
    u8 v;

    if (o == 0 || i == 0) {
        return;
    }
    o->b0 = i->b0;
    o->b1 = i->b1;
    v = i->b1a;
    if (UnitData_GetProperty(i->b0, i->b1, 0x8e) != 0) {
        if (i->b1a == 0x56) {
            v = 0;
        }
    }
    o->b2 = v;
    o->h4 = i->h24;
    o->h6 = i->h26;
    o->h10 = i->h28;
    o->h12 = i->h2a;
    o->h14 = i->h2c;
    o->h16 = i->h2e;
    o->h18 = i->h30;
    o->h8 = i->h4;
    o->ha = i->h6;
    o->hc = i->h8;
}
