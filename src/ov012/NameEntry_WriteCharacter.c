#include "types.h"

typedef struct O {
    u8 pad0[0x86];
    u8 b86;
    u8 b87;
    s32 w88;
    u32 w8c;
    u16 h90[1];
    u8 pad1[0xb4 - 0x92];
    u8 *p;
} O;

extern void Text_Copy(void *, void *);
extern void UiElements_ClearTextUploadMarks(void *);

void NameEntry_WriteCharacter(O *o, void *unused)
{
    u8 *w;
    Text_Copy(&o->h90[o->b87], unused);
    if (o->b87 < o->b86 - 1) o->b87 = o->b87 + 1;
    if (o->w88 != -1) o->w88 = o->b87;
    o->w8c |= 2;
    if (o->p != 0 && (w = *(u8 **)(o->p + 0x7c)) != 0) UiElements_ClearTextUploadMarks(w + 0x24);
}
