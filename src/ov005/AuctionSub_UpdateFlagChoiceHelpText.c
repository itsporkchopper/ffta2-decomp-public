#include "types.h"

typedef struct B { u8 pad[0x9f]; u8 x : 3; u8 f3 : 1; u8 f4 : 1; u8 f5 : 1; u8 f6 : 1; u8 f7 : 1; u8 g0 : 1; } B;
typedef struct P { u8 pad[0x9e]; s16 s9e; u8 p1[2]; s16 sa2; s16 sa4; s16 sa6; s16 sa8; } P;
typedef struct O { u8 pad[0x7c]; P *p; } O;
extern B *Auction_GetSavedState(void);
extern void *UiElement_FindById(void *, s32);
extern void *Msg_GetString(u16, s32, s32 *);
extern void UiText_SetString(void *, void *, s32);
extern void *Text_GetNextSegment(void *);

void AuctionSub_UpdateFlagChoiceHelpText(O *o)
{
    P *p = o->p;
    u32 id;
    u32 r4 = 0xac37;
    B *b;
    void *w[3];
    s32 out;
    s32 i;
    void *h;
    if (p == 0) {
        id = 0;
    } else {
        id = p->s9e * (p->sa6 + p->sa4) + (p->sa8 + p->sa2);
    }
    b = Auction_GetSavedState();
    switch (id) {
    case 0:
        if (b->f4) r4 = 0xac38; else r4 = 0xac3e;
        break;
    case 1:
        if (b->f3) r4 = 0xac39; else r4 = 0xac3f;
        break;
    case 2:
        if (b->f5) r4 = 0xac3a; else r4 = 0xac40;
        break;
    case 3:
        if (b->f6) r4 = 0xac3b; else r4 = 0xac41;
        break;
    case 4:
        if (b->f7) r4 = 0xac3c; else r4 = 0xac42;
        break;
    case 5:
        if (b->g0) r4 = 0xac3d; else r4 = 0xac43;
        break;
    }
    w[0] = UiElement_FindById((u8 *)o + 0x24, 0x16);
    w[1] = UiElement_FindById((u8 *)o + 0x24, 0x17);
    w[2] = UiElement_FindById((u8 *)o + 0x24, 0x18);
    h = Msg_GetString(r4, 0, &out);
    i = 0;
    goto c;
b:
    UiText_SetString(w[i], h, out);
    if (h != 0) h = Text_GetNextSegment(h);
    i++;
c:
    if (i < 3) goto b;
}
