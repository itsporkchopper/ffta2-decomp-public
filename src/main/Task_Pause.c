#include "types.h"

typedef struct T { s16 id; s8 st; s8 pad3; s8 pause; u8 pad5[7]; void (*f0c)(u32); } T;
extern T *gCurrentTask;

void Task_Pause(T *t)
{
    t->pause = 1;
    if (gCurrentTask == t) {
        t->f0c(1);
    }
}
