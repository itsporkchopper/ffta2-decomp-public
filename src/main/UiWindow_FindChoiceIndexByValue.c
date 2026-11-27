#include "types.h"

typedef struct {
    u8 n;
    u8 pad;
    u8 e[1][2];
} L;

s32 UiWindow_FindChoiceIndexByValue(L *l, u32 v)
{
    s32 i = 0;
    goto cond;
body:
    if (v == l->e[i][0]) {
        return i;
    }
    i++;
cond:
    if (i < ((volatile L *)l)->n) goto body;
    return -1;
}
