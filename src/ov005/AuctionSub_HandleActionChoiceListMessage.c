#include "types.h"

typedef struct { u16 h[8]; } T16;
typedef struct { s32 a, b, c, d; } R16;
typedef struct {
    u8 pad[0x24]; u8 sub24[0x58]; u8 *f7c; u8 sub80[0x50]; R16 r0; u32 padx; R16 r1;
} Obj;
typedef struct { u8 pad[4]; s16 s4; s16 s6; u16 h8; u16 ha; } P;

extern u8 *gAuctionSub;
extern T16 gAuctionSubActionChoiceTransitionStorage;

extern void UiElements_SetTextBufferSlotBlockCount(void *, u32);
extern P *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern u32 *UiElement_FindById(void *, u32);
extern void UiList_SetItemDrawCallback(void *, void *);
extern void UiList_ConfigureGrid(void *, s32, u32, u32);
extern void UiObj_SetRect(void *, s32, s32, u32, u32);
extern void UiText_SetMessage(void *, u32, u32);
extern void UiList_SetScrollAndSelection(void *, u32, u32, u32);
extern void UiObj_ConfigureTransitions(void *, void *);
extern void UiList_InitHitRects(void *, void *, u32, u32);
extern void UiObj_ShowTree(void *);
extern void UiTextPanel_SetGroupOffset(u32, u32, u32);
extern void UiTextPanel_Show(u32, u32, u32, u32);
extern void HitRects_Register(void *);
extern void UiTextPanel_HideById(u32);
extern void HitRects_Unregister(void *);
extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern u32 Pad_GetHeld(void);
extern u32 Touch_GetFlags(void);
extern void UiList_HandleInput(void *, u32, u32, u32, u32);
extern s32 Stub_ReturnZero(void *, u32);
extern s32 AuctionSub_DrawActionChoiceRow(void);

s32 AuctionSub_HandleActionChoiceListMessage(Obj *o, s32 *msg)
{
    s32 ra[4];
    T16 t;
    if (msg[0] <= 5) {
        if (msg[0] < 1) goto L_def;
        if (msg[0] == 1) goto L_1;
        if (msg[0] == 4) goto L_4;
        if (msg[0] != 5) goto L_def;
        goto L_5;
    } else {
        if (msg[0] > 13) goto L_def;
        if (msg[0] < 12) goto L_def;
        if (msg[0] == 12) goto L_c;
        if (msg[0] != 13) goto L_def;
        goto L_d;
    }
    {
    L_1: {
        P *p;
        if (o != 0) {
            UiElements_SetTextBufferSlotBlockCount(&o->pad[0x24], 0x28);
        }
        {
            u32 x = *(u32 *)(gAuctionSub + 0x38);
            if (o != 0) {
                p = UiElements_BuildFromLayout(&o->pad[0x24], x, 0, o);
            } else {
                p = 0;
            }
        }
        o->f7c = (u8 *)UiElement_FindById(&o->pad[0x24], 0x18)[5];
        UiList_SetItemDrawCallback(o->f7c, AuctionSub_DrawActionChoiceRow);
        UiList_ConfigureGrid(o->f7c, *(s16 *)(o->f7c + 0x9e), 6, 0);
        UiObj_SetRect(o, p->s4, p->s6, p->h8, p->ha);
        UiText_SetMessage(UiElement_FindById(&o->pad[0x24], 0x19), 0x3e89, 0);
        UiList_SetScrollAndSelection(o->f7c, 0, 4, 1);
        t = gAuctionSubActionChoiceTransitionStorage;
        UiObj_ConfigureTransitions(o, &t);
        UiList_InitHitRects(o->f7c, o->sub80, 0xffff, 0);
        *(R16 *)ra = o->r0;
        ra[1] += 0x10;
        ra[3] += 0x10;
        o->r0 = *(R16 *)ra;
        *(R16 *)ra = o->r1;
        ra[1] += 0x10;
        ra[3] += 0x10;
        o->r1 = *(R16 *)ra;
        if (o->f7c != 0) {
            *(u8 *)(o->f7c + 0xbf) = 1;
        }
        UiObj_ShowTree(o);
        UiTextPanel_SetGroupOffset(2, 0, 0x9d);
        UiTextPanel_Show(1, 1, 0x23de, 0);
        goto L_ret;
    }
    L_5:
        HitRects_Register(o->sub80);
        goto L_ret;
    L_4:
        UiTextPanel_HideById(1);
        HitRects_Unregister(o->sub80);
        goto L_ret;
    L_c: {
        u8 *s = o->f7c;
        u32 a = Pad_GetPressed();
        u32 b = Pad_GetRepeat();
        u32 c = Pad_GetHeld();
        UiList_HandleInput(s, a, b, c, Touch_GetFlags());
        goto L_ret;
    }
    L_d:
        switch (msg[1]) {
        case 0x8000:
            break;
        case 0x8001: {
            u8 *s = o->f7c;
            s32 idx;
            if (s == 0) {
                idx = 0;
            } else {
                idx = *(s16 *)(s + 0x9e) * (*(s16 *)(s + 0xa6) + *(s16 *)(s + 0xa4))
                      + (*(s16 *)(s + 0xa8) + *(s16 *)(s + 0xa2));
            }
            switch (idx) {
            case 0: case 1: case 2: case 3:
                *(s8 *)(gAuctionSub + 0x3ef) = idx;
                break;
            case 4:
                *(s8 *)(gAuctionSub + 0x3ef) = 4;
                break;
            case 5:
                *(s8 *)(gAuctionSub + 0x3ef) = 5;
                break;
            }
            break;
        }
        case 0x8002:
            UiList_SetScrollAndSelection(o->f7c, 0, 4, 1);
            break;
        }
        goto L_ret;
    L_def:
        return Stub_ReturnZero(o, 0);
    }
L_ret:
    return 0;
}
