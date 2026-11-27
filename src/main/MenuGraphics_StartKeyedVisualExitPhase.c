#include "types.h"

typedef struct N { u32 f0; struct N *next; u32 f8; u32 key; u32 f10; u32 f14; s32 f18; } N;
extern struct { u32 pad[2]; N *head; } gMenuGraphicsIconAnimationIndexStorage;

BOOL MenuGraphics_StartKeyedVisualExitPhase(u32 a)
{
    N *n = gMenuGraphicsIconAnimationIndexStorage.head;
    goto cond;
body:
    if (a == n->key) {
        n->f18 = 2;
        n->f14 = 0;
        return 1;
    }
    n = n->next;
cond:
    if (n != 0) goto body;
    return 0;
}
