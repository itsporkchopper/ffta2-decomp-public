#include "types.h"

typedef struct {
    u8 pad[0x84];
    u8 f : 1;
    u8 pad85[3];
    u32 w88;
    u32 w8c;
    u32 w90;
} S;

extern u8 *gShop;
extern u32 Msg_GetString(u32 a, u32 b, u32 c);
extern void UiText_SetString(u32 a, u32 b, u32 c);
extern u32 Text_GetNextSegment(u32 a);

void Shop_UpdateRecipeGroupHelpText(S *s)
{
    u32 r;
    if (s->f == 0) {
        return;
    }
    s->f = 0;
    r = Msg_GetString((u16)(*(u16 *)(gShop + gShop[0x1715] * 0x30 + 0x334) + 0xcf08), 0, 0);
    UiText_SetString(s->w88, r, 0);
    if (r != 0) {
        r = Text_GetNextSegment(r);
    }
    UiText_SetString(s->w8c, r, 0);
    if (r != 0) {
        r = Text_GetNextSegment(r);
    }
    UiText_SetString(s->w90, r, 0);
}
