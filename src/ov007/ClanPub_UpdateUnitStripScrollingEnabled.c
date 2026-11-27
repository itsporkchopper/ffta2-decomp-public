#include "types.h"

typedef struct Sx {
    u8 pad0[0xa8];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 b4 : 1;
    s32 b5 : 1;
} Sx;

extern u32 MenuGraphics_IsUnitStripScrollDisplayEnabled(void);
extern void MenuGraphics_SetUnitStripScrollingEnabled(u32 a);

void ClanPub_UpdateUnitStripScrollingEnabled(Sx *a, u32 x)
{
    if (a->b5 != 0) {
        return;
    }
    if (x != MenuGraphics_IsUnitStripScrollDisplayEnabled()) {
        MenuGraphics_SetUnitStripScrollingEnabled(x);
    }
}
