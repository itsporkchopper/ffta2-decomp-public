#include "types.h"

typedef struct { u8 pad[0x98]; u32 f98 : 1; } A;
typedef struct { u8 pad[0x8c]; u32 f8c : 1; } B;
typedef struct { u8 pad[0x1e4]; A *a; u32 pad2; B *b; void *c; B *d; } O;

extern void NameEntry_SetActionInputBlocked(void *, u32);

void NameEntry_SetInputBlocked(O *o, u32 v)
{
    if (o->a != 0) {
        o->a->f98 = v;
    }
    if (o->b != 0) {
        o->b->f8c = v;
    }
    if (o->c != 0) {
        NameEntry_SetActionInputBlocked(o->c, v);
    }
    if (o->d != 0) {
        o->d->f8c = v;
    }
}
