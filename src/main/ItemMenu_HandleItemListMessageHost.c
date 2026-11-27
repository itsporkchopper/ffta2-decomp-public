#include "types.h"
typedef struct { u8 pad[0x84]; u8 b84; } O;
extern void UiTextPanel_Show(s32 a, s32 b, s32 c, s32 d);
extern void UiTextPanel_HideById(s32 a);
extern s32 Stub_ReturnZero(void *o, s32 a);
s32 ItemMenu_HandleItemListMessageHost(O *o, s32 *m)
{
    switch (*m) {
    case 1:
        o->b84 &= ~2;
        break;
    case 3:
        UiTextPanel_Show(1, 0x49, 0x23c3, 0);
        break;
    case 5:
        o->b84 |= 2;
        break;
    case 4:
        UiTextPanel_HideById(0x49);
        o->b84 &= ~2;
        o->b84 &= ~4;
        break;
    case 6:
        o->b84 |= 4;
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
