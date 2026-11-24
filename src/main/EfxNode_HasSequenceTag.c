#include "types.h"

typedef struct L { struct L *prev; struct L *next; u8 pad[0x10a - 8]; u8 b10a; } L;
typedef struct G { s32 f0; L *head; L *tail; } G;
extern G *data_02128b80;

u32 EfxNode_HasSequenceTag(s32 k)
{
    L *l = data_02128b80->head;
    goto c;
b:
    {
        u8 v = l->b10a;
        l = l->next;
        if (v == k) return 1;
    }
c:
    if (l != 0) goto b;
    return 0;
}
