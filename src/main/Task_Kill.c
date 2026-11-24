#include "types.h"

typedef struct T { s16 id; u8 p2; s8 st; s8 pause; } T;

void Task_Kill(T *t)
{
    *(s8 *)((u8 *)t + 2) = 1;
}
