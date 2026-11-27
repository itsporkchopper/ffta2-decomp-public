#include "types.h"

extern void TextObject_DestroyThunk(void *p);
extern void TextObject_DestroyById(s32 v);

typedef struct {
    u8 pad0[0x274];
    void *a[0x80];
    void *b[0x80];
    u8 pad1[0x674 - 0x674];
    s16 f674;
    u8 pad2[0x16];
    u8 f68c;
} S;

#pragma opt_lifetimes off
void Obj_DestroyListTextObjects(S *a)
{
    s32 i = 0;
    S *s = a;
    s32 z = i;
    goto c1;
b1:
    if (s->a[i] == 0) goto e1;
    TextObject_DestroyThunk(s->a[i]);
    s->a[i] = (void *)z;
    i++;
c1:
    if (i < s->f68c) goto b1;
e1:
    i = 0;
    z = i;
    goto c2;
b2:
    TextObject_DestroyThunk(s->b[i]);
    s->b[i] = (void *)z;
    i++;
c2:
    if (i < s->f68c) goto b2;
    TextObject_DestroyById(s->f674);
    s->f674 = -1;
}
