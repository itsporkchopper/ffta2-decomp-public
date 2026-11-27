#include "types.h"
typedef struct { u8 pad[0x20]; u8 f : 1; } E;
typedef struct {
    u8 p0[0x270];
    u32 : 2; u32 fl : 1;
    E *a[128];
    E *b[128];
    u8 p1[0x68c - 0x674 - 0x4 + 0x4 - 0x0];
} O;
extern void TextObject_SetVisibleById(s32 v, s32 w);
void Obj_SetListWindowTextVisible(O *o, u8 v)
{
    s32 i;
    if (o->fl == 0 && v == 1) return;
    i = 0;
    goto cond;
body:
    if (o->a[i] != 0) o->a[i]->f = v;
    if (o->b[i] != 0) o->b[i]->f = v;
    i++;
cond:
    if (i < *((u8 *)o + 0x68c)) goto body;
    TextObject_SetVisibleById(*(s16 *)((u8 *)o + 0x674), v);
}
