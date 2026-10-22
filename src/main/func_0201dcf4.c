#include "types.h"

typedef struct T { s16 id; s8 st; s8 pad3; s8 pause; u8 pad5[7]; void (*f0c)(u32); } T;
extern T *data_02125a2c;

void func_0201dcf4(T *t)
{
    t->pause = 1;
    if (data_02125a2c == t) {
        t->f0c(1);
    }
}
