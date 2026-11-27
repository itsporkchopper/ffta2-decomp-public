#include "types.h"

typedef struct Ent7c { u32 w0; u32 w4; u32 w8; u8 pad[0x7c - 12]; } Ent7c;
typedef struct Sx {
    u8 pad0[0xa8];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 b4 : 1;
    s32 b5 : 1;
    u8 pad1[0x2bc - 0xac];
    u32 f2bc;
} Sx;

extern Ent7c *ClanPub_GetSelectedEntry(Sx *a);
extern BOOL MenuGraphics_RequestUnitSelection(u32 a);

void ClanPub_RequestSelectedEntryUnitSelection(Sx *a)
{
    Ent7c *p = ClanPub_GetSelectedEntry(a);
    if (p == 0) {
        a->b3 = 0;
        return;
    }
    if (p->w8 != 0) {
        a->f2bc = p->w8;
        if (MenuGraphics_RequestUnitSelection(p->w8) == 0) {
            a->b3 = 1;
        }
    } else {
        a->b3 = 0;
    }
}
