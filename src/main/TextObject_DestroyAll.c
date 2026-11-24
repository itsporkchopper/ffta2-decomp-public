#include "types.h"

typedef struct N { u8 pad0[4]; struct N *next; } N;
extern N *gTextObjectLists;
extern void TextObject_Destroy(N *n);

void TextObject_DestroyAll(void)
{
    N *n = gTextObjectLists;
    N *nx;
    goto cond;
body:
    nx = n->next;
    TextObject_Destroy(n);
    n = nx;
cond:
    if (n != 0) goto body;
}
