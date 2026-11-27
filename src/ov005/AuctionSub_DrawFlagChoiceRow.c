#include "types.h"

typedef struct B { u8 pad[0x9f]; u8 x : 3; u8 f3 : 1; u8 f4 : 1; u8 f5 : 1; u8 f6 : 1; u8 f7 : 1; u8 g0 : 1; } B;
typedef struct P { u8 pad[0x9e]; s16 s9e; u8 p1[2]; s16 sa2; s16 sa4; s16 sa6; s16 sa8; } P;
typedef struct O { u8 pad[0x7c]; P *p; } O;
extern B *Auction_GetSavedState(void);
extern void *UiElement_FindById(void *, s32);
extern void UiElement_SetVisibleWithChildren(void *, u8);
extern void UiText_SetMessage(void *, u16, s32);

s32 AuctionSub_DrawFlagChoiceRow(O *o, void *w, s32 unused, u32 id)
{
    P *p = o->p;
    u32 v;
    u32 eq;
    u32 r4 = 0x3e99;
    B *b;
    if (p == 0) {
        v = 0;
    } else {
        v = p->s9e * (p->sa6 + p->sa4) + (p->sa8 + p->sa2);
    }
    if (v == id) eq = 1;
    else eq = 0;
    UiElement_SetVisibleWithChildren(UiElement_FindById(w, 0), eq);
    b = Auction_GetSavedState();
    switch (id) {
    case 0:
        if (b->f4) r4 = 0x1be3;
        break;
    case 1:
        if (b->f3) r4 = 0x1be2;
        break;
    case 2:
        if (b->f5) r4 = 0x1be4;
        break;
    case 3:
        if (b->f6) r4 = 0x1be5;
        break;
    case 4:
        if (b->f7) r4 = 0x1be6;
        break;
    case 5:
        if (b->g0) r4 = 0x1be7;
        break;
    }
    UiText_SetMessage(UiElement_FindById(w, 5), r4, 0);
    return 1;
}
