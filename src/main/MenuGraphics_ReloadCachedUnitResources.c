#include "types.h"
typedef struct { u8 pad[0x2e0]; u32 key; u32 f2e4; u32 f2e8; u32 f2ec; u8 pad2[0x2f4 - 0x2f0]; } B;
typedef struct { u8 e[0x90]; B b[0x18]; } G;
extern G *gMenuGraphicsUnitResourceState;
extern struct { u8 pad[0xc0]; u32 fc0; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern u32 MenuGraphics_BeginUnitResourceRead(u32, u32 *, u32 *, s32);
extern s32 MenuGraphics_FindUnitResourceSlot(u32);
extern void MenuGraphics_ResetUnitResourceSlot(void);
extern void MenuGraphics_RebuildStripStatusIconSelections(void);
extern void MenuGraphics_RebuildUnitPropertyIconStates(u32, s32);
#pragma opt_strength_reduction off
void MenuGraphics_ReloadCachedUnitResources(void) {
    s32 i;
    if (gMenuGraphicsUnitResourceState == 0) return;
    i = 0;
    goto cond;
body:
    {
        B *b = &gMenuGraphicsUnitResourceState->b[i];
        if (b->key != 0 && b->f2e4 == 0 && b->f2ec == 0) {
            b->f2ec = MenuGraphics_BeginUnitResourceRead(b->key, &b->f2e4, &b->f2e8, 0);
            if (MenuGraphics_FindUnitResourceSlot(b->key) != 0) {
                MenuGraphics_ResetUnitResourceSlot();
            }
        }
    }
    i++;
cond:
    if (i < 0x18) goto body;
    MenuGraphics_RebuildStripStatusIconSelections();
    MenuGraphics_RebuildUnitPropertyIconStates(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.fc0, 1);
}
