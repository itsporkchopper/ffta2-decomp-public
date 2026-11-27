#include "types.h"

typedef struct M { s32 type; s32 v; } M;
typedef struct Pc { u8 pad[0xb9]; u8 b9; u8 pad2; s8 bb; u8 pad3[8]; s32 b4 : 4; s32 b5 : 1; s32 b6 : 1; s32 b7 : 26; } Pc;
typedef struct T { u8 p0[4]; s16 s4; s16 s6; u16 u8; u16 ua; } T;
typedef struct O { u8 pad[0x7c]; Pc *p; } O;
typedef struct G { u8 pad0[0x38]; s32 v38; u8 pad1[0x3ee - 0x3c]; u8 f3ee; } G;
typedef struct Pair { u16 a,b; } Pair;
typedef struct H { Pair p[4]; } H;
extern G *gAuctionSub;
extern H gAuctionSubCounterListTransitionPreset;
extern T *UiElements_BuildFromLayout(void *, s32, s32, void *);
extern void UiObj_SetRect(void *, s32, s32, s32, s32);
extern u8 *UiElement_FindById(void *, s32);
extern void UiList_SetItemDrawCallback(void *, void *);
extern void UiObj_ConfigureTransitions(void *, void *);
extern void UiObj_ShowTree(void *);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern u32 Pad_GetRepeat(void);
extern u32 Pad_GetHeld(void);
extern void UiList_HandleInput(void *, u32, u32, u32, u32);
extern s32 Stub_ReturnZero(void *, s32);
extern s32 AuctionSub_DrawCounterRow(void *, void *, void *, u32);

s32 AuctionSub_HandleCounterListMessage(O *o, M *m)
{
    s32 t = m->type;
    if (t > 5) goto hi;
    if (t < 1) goto Ldef;
    switch (t) { case 1: goto L1; }
    switch (t) { case 4: goto L4; }
    switch (t) { case 5: goto L5; }
    goto Ldef;
hi:
    if (t > 13) goto Ldef;
    if (t < 12) goto Ldef;
    switch (t) { case 12: goto L12; }
    switch (t) { case 13: goto L13; }
    goto Ldef;
L1:
    {
        T *t;
        H loc;
        s32 v;
        G *g = gAuctionSub;
        v = g->v38;
        if (o == 0) {
            t = 0;
        } else {
            t = UiElements_BuildFromLayout((u8 *)o + 0x24, v, 6, o);
        }
        UiObj_SetRect(o, t->s4, t->s6, t->u8, t->ua);
        o->p = *(Pc **)(UiElement_FindById((u8 *)o + 0x24, 0x15) + 0x14);
        UiList_SetItemDrawCallback(o->p, AuctionSub_DrawCounterRow);
        if (o->p != 0) o->p->bb = -1;
        if (o->p != 0) o->p->b9 = 4;
        {
            u32 count=4;
            Pair *dst = loc.p;
            const Pair *src = gAuctionSubCounterListTransitionPreset.p;
            do { *dst = *src; src++; dst++; } while (--count != 0);
        }
        UiObj_ConfigureTransitions(o, &loc);
        UiObj_ShowTree(o);
        goto Lend;
    }
L4:
        goto Lend;
L5:
        gAuctionSub->f3ee = 1;
        goto Lend;
L12:
    {
        u32 r4 = Pad_GetPressed();
        u32 r5 = Touch_GetFlags();
        u32 r7;
        if (o->p->b5 && o->p->b6 && (r5 & 2)) {
            if (UiTextPanel_GetTouchStateById(0x81) == 3) r4 = 2;
        }
        r7 = Pad_GetRepeat();
        UiList_HandleInput(o->p, r4, r7, Pad_GetHeld(), r5);
        goto Lend;
    }
L13:
        switch (m->v) {
        case 0x8000: break;
        case 0x8001: gAuctionSub->f3ee = 2; break;
        case 0x8002: gAuctionSub->f3ee = 2; break;
        }
        goto Lend;
Ldef:
        return Stub_ReturnZero(o, 0);
Lend:
    return 0;
}
