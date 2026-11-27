#include "types.h"
#pragma opt_lifetimes off

typedef struct {
    s16 x;
    s16 pad;
    s32 p4;
    s32 p8;
    void (*cb)(s32);
} C;

typedef struct {
    u8 pad[0x7c];
    void *f7c;
} Obj;

typedef struct {
    u16 a;
    u16 b;
} Pr;

typedef struct {
    u8 pad[8];
    u8 *g;
} Glob;

extern Glob gAuction;
extern void Auction_RunScreenFade(C *, s32);
extern void Pad_ClearPressed(void);
extern Obj *UiObj_Create(s32, s32, void *, s32);
extern void UiObj_SetHitTestEnabled(void *, s32);
extern void Auction_ProcessProgressThresholdEvents(C *);
extern void Auction_HandleProgressCounterListMessage(void);
extern void Auction_HandleProgressDetailListMessage(void);
extern void UiTextPanel_SetGroupOffset(s32, s32, s32);
extern void UiTextPanel_Show(s32, s32, s32, s32);
extern void UiObj_SetVisible(Obj *, s32);
extern void Sound_PlayMenuEffect(s32);
extern void UiTextPanel_SetNormalBrightnessById(s32, s32);
extern s32 Pad_GetPressed(void);
extern void Touch_ClearFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern void UiTextPanel_HideById(s32);
extern void UiObj_RequestDestroy(Obj *);
extern s32 UiObj_TestRegistryAbsence(Obj *);
extern u8 *SaveData_GetMainBlock(void);

void Auction_RunProgressCounterResults(C *a)
{
    s32 i;
    s32 z;
    Obj *r11;
    Obj *r4;
    s32 flag2;
    s32 flag;
    Pr *src;
    u32 n;
    Pr *dst;
    s32 k;

    Auction_RunScreenFade(a, 0x20);
    Pad_ClearPressed();
    i = 0;
    z = i;
    goto c1;
b1:
    *(u8 *)(gAuction.g + i + 0xd64) = z;
    *(u8 *)(gAuction.g + i + 0xd6e) = z;
    *(u8 *)(gAuction.g + i + 0xd78) = z;
    i++;
c1:
    if (i < 10) goto b1;
    *(u8 *)(gAuction.g + 0xd62) = 0;
    *(u8 *)(gAuction.g + 0xd61) = 0;
    *(u8 *)(gAuction.g + 0xd60) = 0;
    k = 1;
    *(s32 *)(gAuction.g + 0x8ef0) = k;
    r11 = UiObj_Create(0, 0x1c4, Auction_HandleProgressCounterListMessage, 0);
    UiObj_SetHitTestEnabled(r11->f7c, 0);
w1:
    if (*(s8 *)(gAuction.g + 0xd60) == 0) {
        a->cb(k);
        goto w1;
    }
    Auction_ProcessProgressThresholdEvents(a);
    r4 = UiObj_Create(0, 0x1c4, Auction_HandleProgressDetailListMessage, 0);
    flag = flag2 = *(s8 *)(gAuction.g + 0x8d9d);
    if (flag != 0) {
        UiTextPanel_SetGroupOffset(0, 0, -0xac);
        UiTextPanel_Show(0, 0x80, 0x3e98, 0);
    }
    UiTextPanel_SetGroupOffset(2, 0, 0xad);
    UiTextPanel_Show(1, 0x81, 0x23de, 0);
    UiObj_SetHitTestEnabled(r4->f7c, 0);
    UiObj_SetVisible(r4, 0);
    if (flag2 == 0) {
        UiObj_SetHitTestEnabled(r11->f7c, 1);
    }
loop:
    if (*(s8 *)(gAuction.g + 0xd61) != 0) {
        Sound_PlayMenuEffect(4);
        goto done;
    }
    if (flag != 0) {
        Sound_PlayMenuEffect(0xc);
        UiObj_SetVisible(r4, 1);
        UiTextPanel_SetNormalBrightnessById(0x80, 0);
        UiObj_SetHitTestEnabled(r4->f7c, 1);
        *(s32 *)(gAuction.g + 0x8ef0) = 0;
        Pad_ClearPressed();
        for (;;) {
            k = Pad_GetPressed();
            if (*(s8 *)(gAuction.g + 0xd63) != 0) {
                k = 2;
                Touch_ClearFlags();
                a->cb(1);
            }
            if (k & 2) {
                Sound_PlayMenuEffect(4);
                break;
            }
            a->cb(1);
        }
        Pad_ClearPressed();
        *(s32 *)(gAuction.g + 0x8ef0) = 1;
        UiObj_SetHitTestEnabled(r11->f7c, 1);
        UiObj_SetHitTestEnabled(r4->f7c, 0);
        UiObj_SetVisible(r4, 0);
        UiTextPanel_SetNormalBrightnessById(0x80, 1);
        flag = 0;
    }
    k = Pad_GetPressed();
    if (flag2 != 0) {
        if (UiTextPanel_GetTouchStateById(0x80) == 3) {
            k = 0x400;
            Touch_ClearFlags();
            a->cb(1);
        }
    }
    if (flag2 != 0 && (k & 0x400)) {
        Sound_PlayMenuEffect(0xc);
        UiObj_SetVisible(r4, 1);
        UiTextPanel_SetNormalBrightnessById(0x80, 0);
        UiObj_SetHitTestEnabled(r11->f7c, 0);
        UiObj_SetHitTestEnabled(r4->f7c, 1);
        *(s32 *)(gAuction.g + 0x8ef0) = 0;
        Pad_ClearPressed();
        for (;;) {
            k = Pad_GetPressed();
            if (*(s8 *)(gAuction.g + 0xd63) != 0) {
                k = 2;
                Touch_ClearFlags();
                a->cb(1);
            }
            if (k & 2) {
                Sound_PlayMenuEffect(4);
                break;
            }
            a->cb(1);
        }
        Pad_ClearPressed();
        *(s32 *)(gAuction.g + 0x8ef0) = 1;
        UiObj_SetHitTestEnabled(r11->f7c, 1);
        UiObj_SetHitTestEnabled(r4->f7c, 0);
        UiObj_SetVisible(r4, 0);
        UiTextPanel_SetNormalBrightnessById(0x80, 1);
    }
    a->cb(1);
    goto loop;
done:
    Auction_RunScreenFade(a, 1);
    UiTextPanel_HideById(0x80);
    UiTextPanel_HideById(0x81);
    UiObj_RequestDestroy(r11);
    UiObj_RequestDestroy(r4);
    k = 1;
w2:
    if (UiObj_TestRegistryAbsence(r11) == 0) {
        a->cb(k);
        goto w2;
    }
    k = 1;
w3:
    if (UiObj_TestRegistryAbsence(r4) == 0) {
        a->cb(k);
        goto w3;
    }
    src = (Pr *)(gAuction.g + 0x9f4);
    dst = (Pr *)(SaveData_GetMainBlock() + 0x29ec);
    n = 5;
    do {
        *dst = *src;
        src++;
        dst++;
    } while (--n != 0);
}
