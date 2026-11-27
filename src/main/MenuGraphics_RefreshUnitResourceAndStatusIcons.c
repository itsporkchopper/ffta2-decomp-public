#include "types.h"
typedef struct { u8 pad[0x2e0]; u32 key; u32 f2e4; u32 f2e8; u32 f2ec; u8 pad2[0x2f4 - 0x2f0]; } B;
typedef struct { u8 e[0x90]; B b[0x18]; } G;
typedef struct { u32 f0; u8 f4[0x2c]; } Slot;
extern G *gMenuGraphicsUnitResourceState;
extern Slot gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix[];
extern u32 MenuGraphics_BeginUnitResourceRead(u32, u32 *, u32 *, s32);
extern s32 MenuGraphics_FindUnitResourceSlot(u32);
extern void MenuGraphics_ResetUnitResourceSlot(void);
extern void MenuGraphics_RebuildUnitStatusIconSelection(void *);
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void MenuGraphics_RefreshUnitResourceAndStatusIcons(u32 a) {
    s32 i;
    i = 0;
    goto cond;
body:
    {
        B *b = &gMenuGraphicsUnitResourceState->b[i];
        if (a == b->key && b->key != 0) {
            if (b->f2e4 == 0 && b->f2ec == 0) {
                b->f2ec = MenuGraphics_BeginUnitResourceRead(a, &b->f2e4, &b->f2e8, 0);
                if (MenuGraphics_FindUnitResourceSlot(a) != 0) {
                    MenuGraphics_ResetUnitResourceSlot();
                }
            }
            goto second;
        }
    }
    i++;
cond:
    if (i < 0x18) goto body;
second:
    i = 0;
    goto cond2;
body2:
    {
        Slot *s = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix[i];
    if (s->f0 == a) {
        MenuGraphics_RebuildUnitStatusIconSelection(&s->f4[0xc]);
        return;
    }
    }
    i++;
cond2:
    if (i < 9) goto body2;
}
