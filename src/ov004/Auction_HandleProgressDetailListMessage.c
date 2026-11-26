#include "types.h"

typedef struct {
    u8 pad[0x2c];
    void *f2c;
} Ctx;

typedef struct {
    u8 pad[0x8];
    Ctx *ctx;
} Glob;

typedef struct {
    u8 pad[4];
    s16 f4;
    s16 f6;
    u16 f8;
    u16 fa;
} Rec;

typedef struct {
    u8 pad[0x14];
    u8 *f14;
} Item;

typedef struct {
    u8 pad[0x24];
    u8 sub[0x58];
    u8 *f7c;
    u8 f80[1];
} Obj;

extern Glob gAuction;
extern Rec *UiElements_BuildFromLayout(void *, void *, s32, void *);
extern void UiObj_SetRect(Obj *, s32, s32, s32, s32);
extern Item *UiElement_FindById(void *, s32);
extern void UiList_SetItemDrawCallback(void *, void *);
extern void UiList_InitHitRects(void *, void *, s32, s32);
extern void Auction_UpdateProgressDetailText(Obj *);
extern void Auction_DrawProgressDetailListItem(void);
extern void UiObj_ShowTree(Obj *);
extern void HitRects_Register(void *);
extern void HitRects_Unregister(void *);
extern s32 Pad_GetPressed(void);
extern s32 Pad_GetRepeat(void);
extern s32 Pad_GetHeld(void);
extern s32 Touch_GetFlags(void);
extern void UiList_HandleInput(void *, s32, s32, s32, s32);
extern s32 Stub_ReturnZero(Obj *, s32);

s32 Auction_HandleProgressDetailListMessage(Obj *o, s32 *msg)
{
    s32 c = msg[0];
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
L1: {
        Rec *r;
        Item *it;
        void *f2c = gAuction.ctx->f2c;

        if (o == 0) {
            r = 0;
        } else {
            r = UiElements_BuildFromLayout(o->sub + 0, f2c, 8, o);
        }
        UiObj_SetRect(o, r->f4, r->f6, r->f8, r->fa);
        it = UiElement_FindById(o->sub + 0, 0x15);
        o->f7c = it->f14;
        UiList_SetItemDrawCallback(o->f7c, Auction_DrawProgressDetailListItem);
        if (o->f7c != 0) *(s8 *)(o->f7c + 0xb9) = -1;
        if (o->f7c != 0) *(s8 *)(o->f7c + 0xb8) = -1;
        UiList_InitHitRects(o->f7c, o->f80, 0xffff, 0);
        if (o->f7c != 0) o->f7c[0xbf] = 0x81;
        Auction_UpdateProgressDetailText(o);
        UiObj_ShowTree(o);
        goto Lend;
    }
L5:
    HitRects_Register(o->f80);
    goto Lend;
L4:
    HitRects_Unregister(o->f80);
    goto Lend;
L12: {
        u8 *p;
        s32 a, b, cc;
        *(u8 *)((u8 *)gAuction.ctx + 0xd63) = 0;
        p = o->f7c;
        a = Pad_GetPressed();
        b = Pad_GetRepeat();
        cc = Pad_GetHeld();
        UiList_HandleInput(p, a, b, cc, Touch_GetFlags());
        goto Lend;
    }
L13:
    Auction_UpdateProgressDetailText(o);
    switch (msg[1]) {
    case 0x8001:
        break;
    case 0x8002:
        *(u8 *)((u8 *)gAuction.ctx + 0xd63) = 1;
        break;
    }
    goto Lend;
Ldef:
    return Stub_ReturnZero(o, 0);
Lend:
    return 0;
}
