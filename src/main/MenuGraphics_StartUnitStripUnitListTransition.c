#include "types.h"
typedef struct { u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 b4 : 1; } Fl;
typedef struct { u8 on; u8 cnt; u8 pad[2]; u32 w[12]; u8 pad2[0x58 - 0x34]; Fl fl[12]; } G;
extern G gMenuGraphicsUnitListTransitionHeader;
extern struct { u8 pad[0xc]; s32 fc; u8 pad2[4]; s32 f14; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern struct { u8 pad[0xc0]; u32 fc0; u8 pad2[0x864 - 0xc4]; u32 f864; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern void MenuGraphics_ResumeUnitStripUpdates(void);
extern void MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers(void);
extern u32 Unit_GetProperty(u32, s32);
extern s32 Unit_TestFlagSafe(u32, s32);
extern void Battle_CopyCachedUnitOrder(void *, s32, s32);
static inline BOOL t1(u32 a) { return (Unit_GetProperty(a, 8) & 1) != 0; }
static inline BOOL t4(u32 a) { return (Unit_GetProperty(a, 8) & 4) != 0; }
#pragma opt_strength_reduction off
#pragma opt_common_subs off
void MenuGraphics_StartUnitStripUnitListTransition(u32 *list, s32 n, u8 flag) {
    G *g = (G *)(u32)&gMenuGraphicsUnitListTransitionHeader;
    u32 cur;
    s32 i;
    Fl *f;
    cur = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.fc0;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.fc == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 6) return;
    MenuGraphics_ResumeUnitStripUpdates();
    MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers();
    g->on = 1;
    g->cnt = n;
    i = 0;
    goto cond;
body:
    if (list[i] == 0) {
        g->on = 0;
        return;
    }
    g->w[i] = list[i];
    if (t1(list[i])) {
        g->fl[i].b0 = 1;
        f = &g->fl[i];
    } else {
        g->fl[i].b0 = 0;
        f = &g->fl[i];
    }
    if (t4(list[i])) {
        f->b1 = 1;
    } else {
        f->b1 = 0;
    }
    if (Unit_TestFlagSafe(list[i], 1) != 0) {
        g->fl[i].b3 = 1;
        g->fl[i].b2 = 0;
    } else if (Unit_TestFlagSafe(list[i], 9) != 0) {
        g->fl[i].b3 = 0;
        g->fl[i].b2 = 1;
    } else {
        g->fl[i].b3 = 0;
        g->fl[i].b2 = 0;
    }
    f->b4 = flag;
    { u32 w = list[i]; if (w == cur) {
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f864 |= 0x400;
    }}
    i++;
cond:
    if (i < n) goto body;
    Battle_CopyCachedUnitOrder((u8 *)g + 0x34, -4, 9);
}
