#include "types.h"

typedef struct { u8 pad[0x7c]; u8 *f7c; } W;
typedef struct { u8 pad[0x9c]; W *f9c; } A;
typedef struct { u8 pad[0x1e4]; A *a; u32 pad2; void *b; void *c; void *d; } O;

extern void NameEntry_SetKeyboardGridVariant(A *);
extern void func_020b1834(void *);
extern void NameEntry_SetActionVisualVariant(void *, u32);
extern void Sound_PlayMenuEffect(u32);

void NameEntry_SetKeyboardVariant(O *o, u8 v)
{
    u8 *p;
    if (*((u8 *)o + 0x87) == (u8)v) return;
    if (o->a != 0) {
        NameEntry_SetKeyboardGridVariant(o->a);
        if (o->a->f9c != 0 && (p = o->a->f9c->f7c) != 0) {
            func_020b1834(p + 0x24);
        }
    }
    if (o->c != 0) {
        NameEntry_SetActionVisualVariant(o->c, v);
    }
    Sound_PlayMenuEffect(1);
    *((u8 *)o + 0x87) = v;
}
