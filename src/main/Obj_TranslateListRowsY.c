#include "types.h"

extern void TextObject_TranslateArray(void *a, u32 b, s32 c, s32 d);

typedef struct {
    u8 pad[0x274];
    u8 a[0x400];
    u8 pad2[0x18];
    u8 f68c;
} S;

void Obj_TranslateListRowsY(S *s, s32 d)
{
    TextObject_TranslateArray(&s->a[0], s->f68c, 0, d);
    TextObject_TranslateArray((u8 *)s + 0x474, s->f68c, 0, d);
}
