#include "types.h"

typedef struct { s32 f0; u8 p4[4]; s32 f8; } Q;
typedef struct { u8 p0[4]; s16 f4; s16 f6; u16 f8; u16 fa; } R;
extern Q *gWirelessUi;

extern R *UiElements_BuildFromLayout(u8 *a, s32 b, s32 c, u8 *d);
extern void UiObj_SetRect(u8 *a, s32 b, s32 c, s32 d, s32 e);
extern void UiObj_ShowTree(u8 *a);
extern s32 UiElement_FindById(u8 *a, s32 b);
extern void UiImage_SetTextureRectIndex(s32 a, s32 b);
extern s32 Stub_ReturnZero(u8 *a, s32 b);

s32 Wireless_HandleUiMessage(u8 *self, s32 *msg)
{
    switch (*msg) {
    case 1:
    {
        R *p;
        s32 v = gWirelessUi->f0;
        if (self == 0) {
            p = 0;
        } else {
            p = UiElements_BuildFromLayout(self + 0x24, v, 0, self);
        }
        UiObj_SetRect(self, p->f4, p->f6, p->f8, p->fa);
        UiObj_ShowTree(self);
        break;
    }
    case 8:
        UiImage_SetTextureRectIndex(UiElement_FindById(self + 0x24, 0), (u8)gWirelessUi->f8);
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
