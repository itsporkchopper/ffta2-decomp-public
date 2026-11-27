#include "types.h"

typedef struct {
    u8 pad[0x9e];
    s16 f9e;
    s16 fa0;
    s16 fa2;
    s16 fa4;
    s16 fa6;
    s16 fa8;
} Inner;

typedef struct {
    u8 pad[0x9f];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
    u8 c0 : 1;
} Flags;

typedef struct {
    u8 pad[0x7c];
    Inner *inner;
} Obj;

extern void *UiElement_FindById(void *, s32);
extern Flags *Auction_GetSavedState(void);
extern void *Msg_GetString(u16, s32, s32 *);
extern void UiText_SetString(void *, void *, s32);
extern void *Text_GetNextSegment(void *);

void Auction_UpdateProgressDetailText(Obj *o)
{
    s32 v = 0xac37;
    s32 cur;
    Inner *p = o->inner;
    Flags *r;
    s32 out;
    void *items[3];
    s32 i;
    void *h;

    cur = (p == 0) ? 0 : p->f9e * (p->fa6 + p->fa4) + (p->fa8 + p->fa2);
    r = Auction_GetSavedState();
    switch (cur) {
    case 0: v = r->b4 ? 0xac38 : 0xac3e; break;
    case 1: v = r->b3 ? 0xac39 : 0xac3f; break;
    case 2: v = r->b5 ? 0xac3a : 0xac40; break;
    case 3: v = r->b6 ? 0xac3b : 0xac41; break;
    case 4: v = r->b7 ? 0xac3c : 0xac42; break;
    case 5: v = r->c0 ? 0xac3d : 0xac43; break;
    }
    items[0] = UiElement_FindById((u8 *)o + 0x24, 0x16);
    items[1] = UiElement_FindById((u8 *)o + 0x24, 0x17);
    items[2] = UiElement_FindById((u8 *)o + 0x24, 0x18);
    h = Msg_GetString((u16)v, 0, &out);
    i = 0;
    goto cond;
body:
    UiText_SetString(items[i], h, out);
    if (h != 0) {
        h = Text_GetNextSegment(h);
    }
    i++;
cond:
    if (i < 3) goto body;
}
