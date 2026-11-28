#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
typedef struct { u32 w[2]; u32 a : 22; u32 f : 1; } F;
extern u8 *UiElements_BuildFromLayout(u8 *, u32, int, u8 *);
extern void UiObj_SetRect(u8 *, int, int, int, int);
extern void UiObj_SetDrawPriority(u8 *, int);
extern void UiObj_ShowTree(u8 *);
extern int Stub_ReturnZero(u8 *, int);
extern F *UiElement_FindById(u8 *, int);
extern void Auction_UpdateSelectedRecordText(u8 *);

int Auction_HandleRecordChoiceLayout4Message(u8 *obj, int *arg)
{
    switch (*arg) {
    case 1: {
        u8 *r;
        u32 v = *(u32 *)(gAuction.p + 0x28);
        if (obj == 0) {
            r = 0;
        } else {
            r = UiElements_BuildFromLayout(obj + 0x24, v, 4, obj);
        }
        UiObj_SetRect(obj, *(s16 *)(r + 4), *(s16 *)(r + 6), *(u16 *)(r + 8), *(u16 *)(r + 10));
        UiObj_SetDrawPriority(obj, 0x64);
        gAuction.p[0x8d9c] = 0;
        Auction_UpdateSelectedRecordText(obj);
        UiElement_FindById(obj + 0x24, 3)->f = 0;
        UiElement_FindById(obj + 0x24, 2)->f = 1;
        UiObj_ShowTree(obj);
        break;
    }
    case 8:
        {
            u8 *b = gAuction.p;
            if (*(s8 *)(b + 0x8d00 + 0x9c) != 0) {
                *(u8 *)(b + 0x8000 + 0xd9c) = 0;
                Auction_UpdateSelectedRecordText(obj);
            }
        }
        break;
    default:
        return Stub_ReturnZero(obj, 0);
    }
    return 0;
}
