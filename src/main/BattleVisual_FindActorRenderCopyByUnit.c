#include "types.h"

typedef struct N { struct N *next; u8 pad[0x68]; u32 f6c; } N;

N *BattleVisual_FindActorRenderCopyByUnit(N *n, u32 v) {
    n = n->next;
    goto cond;
body:
    if (n->f6c == v) return n;
    n = n->next;
cond:
    if (n != 0) goto body;
    return 0;
}
