#include "types.h"

typedef struct { u16 h[8]; } T16;
typedef struct { u8 pad[0x24]; u8 sub24[0x20]; } Obj;
typedef struct { u8 pad[4]; s16 s4; s16 s6; u16 h8; u16 ha; } P;

extern u8 *gAuctionSub;
extern T16 gAuctionSubChargeAmountWindowTransitions;
extern u32 data_02131cd8;

extern P *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern void *UiElement_FindById(void *, u32);
extern void UiNumber_SetValue(void *, u32, u32);
extern void UiObj_SetRect(void *, s32, s32, u32, u32);
extern void UiObj_ConfigureTransitions(void *, void *);
extern void UiObj_ShowTree(void *);
extern s32 Stub_ReturnZero(void *, u32);

s32 AuctionSub_HandleChargeAmountWindowMessage(Obj *o, s32 *msg)
{
    T16 t;
    P *p;

    if (msg[0] == 1) {
        u32 x = *(u32 *)(gAuctionSub + 0x38);
        if (o != 0) {
            p = UiElements_BuildFromLayout(o->sub24, x, 3, o);
        } else {
            p = 0;
        }
        UiNumber_SetValue(UiElement_FindById(o->sub24, 2), 0, data_02131cd8);
        UiObj_SetRect(o, p->s4, p->s6, p->h8, p->ha);
        t = gAuctionSubChargeAmountWindowTransitions;
        UiObj_ConfigureTransitions(o, &t);
        UiObj_ShowTree(o);
    } else {
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
