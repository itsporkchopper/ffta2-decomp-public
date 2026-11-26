#include "types.h"
#pragma opt_lifetimes off

typedef struct C { u8 pad[0xc]; void (*cb)(s32); } C;
typedef struct O { u8 pad[0x7c]; void *p; } O;
typedef struct G { u8 pad[0x3ee]; s8 f3ee; u8 pad1[4]; s8 f3f3; s32 v3f4; } G;
extern G *gAuctionSub;
extern O *UiObj_Create(s32, s32, void *, s32);
extern void AuctionSub_HandleCounterListMessage(void);
extern void AuctionSub_HandleFlagChoiceListMessage(void);
extern void AuctionSub_HasAnyProgressChoiceFlag(void);
extern void UiTextPanel_SetGroupOffset(s32, s32, s32);
extern void UiTextPanel_Show(s32, s32, s32, s32);
extern void UiObj_SetHitTestEnabled(void *, s32);
extern void UiObj_SetVisible(void *, s32);
extern u32 Pad_GetPressed(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern void func_020ca4ac(void);
extern void Sound_PlayMenuEffect(s32);
extern void UiTextPanel_SetNormalBrightnessById(s32, s32);
extern void Pad_ClearPressed(void);
extern void UiTextPanel_HideById(s32);
extern void UiObj_RequestDestroy(void *);
extern s32 UiObj_TestRegistryAbsence(void *);

void AuctionSub_RunCounterAndFlagLists(C *c)
{
    O *a, *b;
    u32 r;
    gAuctionSub->f3ee = 0;
    gAuctionSub->v3f4 = 1;
    a = UiObj_Create(0, 0x1c4, AuctionSub_HandleCounterListMessage, 0);
    b = UiObj_Create(0, 0x1c4, AuctionSub_HandleFlagChoiceListMessage, 0);
    AuctionSub_HasAnyProgressChoiceFlag();
    UiTextPanel_SetGroupOffset(0, 0, -0xac);
    UiTextPanel_Show(0, 0x80, 0x3e98, 0);
    UiTextPanel_SetGroupOffset(2, 0, 0xad);
    UiTextPanel_Show(1, 0x81, 0x23de, 0);
    UiObj_SetHitTestEnabled(b->p, 0);
    UiObj_SetVisible(b, 0);
    for (;;) {
        s32 s = gAuctionSub->f3ee;
        if (s > 1) break;
        if (s == 1) {
            r = Pad_GetPressed();
            if (UiTextPanel_GetTouchStateById(0x80) == 3) {
                r = 0x400;
                func_020ca4ac();
                c->cb(1);
            }
            if (r & 0x400) {
                Sound_PlayMenuEffect(0xc);
                UiObj_SetVisible(b, 1);
                UiTextPanel_SetNormalBrightnessById(0x80, 0);
                UiObj_SetHitTestEnabled(a->p, 0);
                UiObj_SetHitTestEnabled(b->p, 1);
                gAuctionSub->v3f4 = 0;
                Pad_ClearPressed();
                for (;;) {
                    r = Pad_GetPressed();
                    if (gAuctionSub->f3f3 != 0) {
                        r = 2;
                        func_020ca4ac();
                        c->cb(1);
                    }
                    if (r & 2) {
                        Sound_PlayMenuEffect(4);
                        break;
                    }
                    c->cb(1);
                }
                Pad_ClearPressed();
                gAuctionSub->v3f4 = 1;
                UiObj_SetHitTestEnabled(b->p, 0);
                UiObj_SetHitTestEnabled(a->p, 1);
                UiObj_SetVisible(b, 0);
                UiTextPanel_SetNormalBrightnessById(0x80, 1);
            }
        }
        c->cb(1);
    }
    UiTextPanel_HideById(0x80);
    UiTextPanel_HideById(0x81);
    UiObj_RequestDestroy(a);
    UiObj_RequestDestroy(b);
w1:
    if (UiObj_TestRegistryAbsence(a) == 0) {
        c->cb(1);
        goto w1;
    }
w2:
    if (UiObj_TestRegistryAbsence(b) == 0) {
        c->cb(1);
        goto w2;
    }
}

#pragma opt_lifetimes reset
