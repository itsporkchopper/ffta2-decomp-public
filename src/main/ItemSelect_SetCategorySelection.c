#include "types.h"
#pragma opt_propagation off
#pragma opt_common_subs off

typedef struct {
    u32 f0;
    u32 f4;
    u32 pad : 22;
    u32 f : 1;
} E;

typedef struct {
    u8 pad[0x24];
    u8 sub[0x1a5];
    u8 b1c9;
    u8 b1ca;
    u8 b1cb[8];
} O;

extern E *UiElement_FindById(void *p, u32 id);
extern void UiText_SetMessage(void *p, u32 v, u32 z);
extern const u8 data_0211b82a[];
extern const u8 data_0211b82c[];

void ItemSelect_SetCategorySelection(O *o, u32 sel)
{
    s32 n;
    s32 i;

    if (o == 0) return;
    if (sel >= o->b1ca) return;
    o->b1c9 = sel;
    UiText_SetMessage(UiElement_FindById(o->sub, 0x26), (u16)(o->b1cb[o->b1c9] + 0x46b4), 0);
    i = 0;
    n = 8 - o->b1ca;
    goto cond;
body:
    {
        s32 off = (i + n) * 6;
        E *e;
        e = UiElement_FindById(o->sub, *(const u16 *)(data_0211b82a + off));
        e->f = i == sel;
        e = UiElement_FindById(o->sub, *(const u16 *)(data_0211b82c + off));
        e->f = i == sel ? 0 : (i = i, 1);
    }
    i++;
cond:
    if (i < o->b1ca) goto body;
}
