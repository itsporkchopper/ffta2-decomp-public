#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
extern u8 *UiElements_BuildFromLayout(u8 *, u32, int, u8 *);
extern void UiObj_SetRect(u8 *, int, int, int, int);
extern void UiObj_SetDrawPriority(u8 *, int);
extern void UiObj_ShowTree(u8 *);
extern int Stub_ReturnZero(u8 *, int);

int Auction_HandleRecordChoiceLayout0Message(u8 *obj, int *arg)
{
    if (*arg == 1) {
        u8 *r;
        u32 v = *(u32 *)(gAuction.p + 0x28);
        if (obj == 0) {
            r = 0;
        } else {
            r = UiElements_BuildFromLayout(obj + 0x24, v, 0, obj);
        }
        UiObj_SetRect(obj, *(s16 *)(r + 4), *(s16 *)(r + 6), *(u16 *)(r + 8), *(u16 *)(r + 10));
        UiObj_SetDrawPriority(obj, 0x64);
        UiObj_ShowTree(obj);
    } else {
        return Stub_ReturnZero(obj, 0);
    }
    return 0;
}
