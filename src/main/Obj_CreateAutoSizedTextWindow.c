#include "types.h"
typedef struct { u8 n; u8 pad[3]; u8 *s[1]; } Lst;
typedef struct { u8 pad[8]; s32 id; u8 pad1[0x384 - 0xc]; s32 f384; } Obj;

extern Obj *Obj_CreateFramedWindow(void *p, s32 a, s32 b);
extern s32 EventMessage_GetTokenAdvance(u8 *s, s32 z);
extern s32 Text_IsControlCode(s32 c);
extern void Obj_SetFramedWindowTextLines(Obj *o, Lst *l);

s32 Obj_CreateAutoSizedTextWindow(void *p, Lst *l)
{
    u32 maxw = 0;
    u32 i = 0;
    u32 z = 0;
    u32 w, j;
    u8 *str;
    Obj *o;
    goto cond;
body:
    w = 0;
    j = w;
    goto icond;
ibody:
    w = (u8)(w + EventMessage_GetTokenAdvance(str + j, z));
    if (Text_IsControlCode(str[j]) != 0) j++;
    j++;
icond:
    str = l->s[i];
    if (str[j] != 0) goto ibody;
    if (w > maxw) maxw = w;
    i++;
cond:
    if (i < l->n) goto body;
    o = Obj_CreateFramedWindow(p, maxw, l->n);
    o->f384 = 1;
    Obj_SetFramedWindowTextLines(o, l);
    return o->id;
}
