#include "types.h"

typedef struct E { u16 id; u8 m; u8 lo : 4; } E;
typedef struct S { u8 pad[0x7c]; u8 mode; u8 pad2[0xb]; E e[400]; } S;

extern s32 MenuWidget_FindEntryGridCellIndex(void *s, u32 id);

u32 MenuWidget_GetEntryGridDisplayCode(S *s, u32 id)
{
    s32 i;
    if (s == 0) return 0;
    if (s->mode != 10) return 0;
    i = MenuWidget_FindEntryGridCellIndex(s, id);
    if (i == -1) return 11;
    return s->e[i].lo;
}
