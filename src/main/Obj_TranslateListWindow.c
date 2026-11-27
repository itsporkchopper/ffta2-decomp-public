#include "types.h"

extern void TextObject_TranslateArray(void *a, u32 b, s32 c, s32 d);
extern void TextObject_TranslateIdArray(void *a, u32 b, s32 c, s32 d);

typedef struct {
    u8 pad0[0x10];
    s16 x;
    s16 y;
    u8 pad1[0x274 - 0x14];
    u8 a[0x400];
    u8 b[0x18];
    u8 f68c;
} S;

void Obj_TranslateListWindow(S *s, s32 dx, s32 dy)
{
    s->x = s->x + dx;
    s->y = s->y + dy;
    TextObject_TranslateArray(&s->a[0], s->f68c, dx, dy);
    TextObject_TranslateArray((u8 *)s + 0x474, s->f68c, dx, dy);
    TextObject_TranslateIdArray((u8 *)s + 0x674, 1, dx, dy);
}
