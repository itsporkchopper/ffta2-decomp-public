#include "types.h"

typedef struct E { u16 id; u8 m; u8 lo : 4; } E;
typedef struct S { u8 pad[0x88]; E e[400]; } S;

s32 MenuWidget_FindEntryGridCellIndex(S *s, u32 id)
{
    s32 i;
    if (s == 0) return -1;
    i = 0;
    goto cond;
body:
    if (id == s->e[i].id) return i;
    i++;
cond:
    if (i < 400) goto body;
    return -1;
}
