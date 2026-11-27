#include "types.h"

typedef struct O {
    u8 pad0[0x86];
    u8 b86;
    u8 b87;
    s32 w88;
    u32 w8c;
    u16 h90[1];
    u8 pad1[0xb0 - 0x92];
    u16 hb0[2];
    u8 *p;
} O;

extern void Text_Copy(void *, void *);
extern s32 NameEntry_IsBlankSlotCode(u32);
extern void UiElements_ClearTextUploadMarks(void *);

#pragma opt_strength_reduction off
void NameEntry_DeleteCharacter(O *o)
{
    u8 *w;
    s32 i;
    s32 n;
    s32 f = 1;
    if (o->b87 == 0) {
        f = 0;
    } else if (o->b87 == o->b86 - 1) {
        if (NameEntry_IsBlankSlotCode(*(u8 *)&o->h90[o->b86 - 1]) == 0) f = 0;
    }
    if (f != 0) o->b87 = o->b87 - 1;
    if (o->w88 != -1) o->w88 = o->b87;
    Text_Copy(&o->h90[o->b87], o->hb0);
    i = o->b87;
    goto cond;
body:
    Text_Copy(&o->h90[i], &o->h90[i + 1]);
    i++;
cond:
    n = o->b86 - 1;
    if (i < n) goto body;
    Text_Copy(&o->h90[n], o->hb0);
    o->w8c |= 2;
    if (o->p != 0 && (w = *(u8 **)(o->p + 0x7c)) != 0) UiElements_ClearTextUploadMarks(w + 0x24);
}
