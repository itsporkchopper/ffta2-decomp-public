#include "types.h"

typedef struct M { s32 type; s32 v; } M;
typedef struct Pc { u8 pad[0xb8]; s8 b8; s8 b9; u8 pad2[5]; u8 bf; } Pc;
typedef struct T { u8 p0[4]; s16 s4; s16 s6; u16 u8; u16 ua; } T;
typedef struct O { u8 pad[0x7c]; Pc *p; u8 p80[1]; } O;
typedef struct G { u8 pad0[0x38]; s32 v38; u8 pad1[0x3f3 - 0x3c]; u8 f3f3; } G;
extern G *gAuctionSub;
extern T *UiElements_BuildFromLayout(void *, s32, s32, void *);
extern void UiObj_SetRect(void *, s32, s32, s32, s32);
extern u8 *UiElement_FindById(void *, s32);
extern void UiList_SetItemDrawCallback(void *, void *);
extern void UiList_InitHitRects(void *, void *, s32, s32);
extern void UiObj_ShowTree(void *);
extern void AuctionSub_UpdateFlagChoiceHelpText(void *);
extern void HitRects_Register(void *);
extern void HitRects_Unregister(void *);
extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern u32 Pad_GetHeld(void);
extern u32 Touch_GetFlags(void);
extern void UiList_HandleInput(void *, u32, u32, u32, u32);
extern s32 Stub_ReturnZero(void *, s32);
extern s32 AuctionSub_DrawFlagChoiceRow(void);

s32 AuctionSub_HandleFlagChoiceListMessage(O *o, M *m)
{
    s32 c = m->type;
    if (c > 5) goto hi;
    if (c < 1) goto Ldef;
    switch (c) { case 1: goto L1; }
    switch (c) { case 4: goto L4; }
    switch (c) { case 5: goto L5; }
    goto Ldef;
hi:
    if (c > 13) goto Ldef;
    if (c < 12) goto Ldef;
    switch (c) { case 12: goto L12; }
    switch (c) { case 13: goto L13; }
    goto Ldef;
L1:
    {
        T *t;
        s32 v;
        G *g = gAuctionSub;
        v = g->v38;
        if (o == 0) {
            t = 0;
        } else {
            t = UiElements_BuildFromLayout((u8 *)o + 0x24, v, 8, o);
        }
        UiObj_SetRect(o, t->s4, t->s6, t->u8, t->ua);
        o->p = *(Pc **)(UiElement_FindById((u8 *)o + 0x24, 0x15) + 0x14);
        UiList_SetItemDrawCallback(o->p, AuctionSub_DrawFlagChoiceRow);
        if (o->p != 0) o->p->b9 = -1;
        if (o->p != 0) o->p->b8 = -1;
        UiList_InitHitRects(o->p, (u8 *)o + 0x80, 0xffff, 0);
        if (o->p != 0) o->p->bf = 0x81;
        AuctionSub_UpdateFlagChoiceHelpText(o);
        UiObj_ShowTree(o);
        goto Lend;
    }
L5:
    HitRects_Register((u8 *)o + 0x80);
    goto Lend;
L4:
    HitRects_Unregister((u8 *)o + 0x80);
    goto Lend;
L12:
    {
        Pc *p;
        u32 a, b, c2;
        gAuctionSub->f3f3 = 0;
        p = o->p;
        a = Pad_GetPressed();
        b = Pad_GetRepeat();
        c2 = Pad_GetHeld();
        UiList_HandleInput(p, a, b, c2, Touch_GetFlags());
        goto Lend;
    }
L13:
    AuctionSub_UpdateFlagChoiceHelpText(o);
    if (m->v != 0x8001) {
        if (m->v == 0x8002) gAuctionSub->f3f3 = 1;
    }
    goto Lend;
Ldef:
    return Stub_ReturnZero(o, 0);
Lend:
    return 0;
}
