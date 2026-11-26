#include "types.h"

typedef struct {
    u8 pad0[4];
    u16 v[1];
    u8 pad1[0x19c - 6];
    u8 f19c;
    u8 f19d;
} P;
typedef struct { u32 a; P *p; } G;
typedef struct {
    u8 pad[0x84];
    u8 f : 1;
    u8 pad2[3];
    u32 o88;
    u32 o8c;
    u32 o90;
} O;
extern G gShop;
extern u32 Msg_GetString(u32 a, u32 b, u32 c);
extern void UiText_SetString(u32 a, u32 b, u32 c);
extern u32 Text_GetNextSegment(u32 a);

void Shop_UpdateSellItemHelpText(O *o)
{
    u32 r;
    P *p;
    u16 *q;
    u32 fl;
    u32 x;
    if (!o->f) {
        return;
    }
    o->f = 0;
    p = gShop.p;
    q = &p->v[p->f19d];
    fl = p->f19c;
    x = *q;
    if (fl != 0) {
        r = Msg_GetString((u16)(x + 0x9858), 0, 0);
    } else {
        r = Msg_GetString(0x9858, 0, 0);
    }
    UiText_SetString(o->o88, r, 0);
    if (r != 0) {
        r = Text_GetNextSegment(r);
    }
    UiText_SetString(o->o8c, r, 0);
    if (r != 0) {
        r = Text_GetNextSegment(r);
    }
    UiText_SetString(o->o90, r, 0);
}
