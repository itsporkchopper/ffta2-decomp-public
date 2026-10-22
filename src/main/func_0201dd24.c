#include "types.h"

typedef struct T { s16 id; s8 st; s8 pad3; s8 pause; u8 pad5[0x0f]; struct T *next; } T;
extern T *data_02125a28;

void func_0201dd24(s32 id)
{
    T *t = data_02125a28;
    for (;;) {
        if (t == 0) return;
        if (t->id == id) {
            t->pause = 1;
        }
        t = t->next;
    }
}
