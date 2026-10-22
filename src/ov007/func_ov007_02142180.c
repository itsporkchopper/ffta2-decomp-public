#include "types.h"

typedef struct E { u16 id; u8 m; u8 lo : 4; } E;
typedef struct S { u8 pad[0x7c]; u8 mode; u8 pad2[0xb]; E e[400]; } S;

extern s32 func_ov007_02141c14(void *s, u32 id);

u32 func_ov007_02142180(S *s, u32 id)
{
    s32 i;
    if (s == 0) return 0;
    if (s->mode != 10) return 0;
    i = func_ov007_02141c14(s, id);
    if (i == -1) return 11;
    return s->e[i].lo;
}
