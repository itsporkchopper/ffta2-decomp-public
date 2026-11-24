#include "types.h"

typedef struct N { u8 pad0[4]; struct N *next; s16 id; } N;
extern N *gTextObjectLists;
extern void TextObject_Destroy(N *n);

void TextObject_DestroyById(s32 id)
{
    N *n;
    if (id == -1) return;
    n = gTextObjectLists;
    goto cond;
body:
    if (id == n->id) {
        TextObject_Destroy(n);
        return;
    }
    n = n->next;
cond:
    if (n != 0) goto body;
}
