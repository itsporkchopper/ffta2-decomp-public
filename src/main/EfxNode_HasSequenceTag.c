#include "types.h"

typedef struct L { struct L *prev; struct L *next; u8 pad[0x10a - 8]; u8 tag; } L;
typedef struct G { s32 f0; L *head; L *tail; } G;
extern G *gEfxCurrentNodeContext;

u32 EfxNode_HasSequenceTag(s32 tag)
{
    L *node = gEfxCurrentNodeContext->head;
    goto c;
b:
    {
        u8 nodeTag = node->tag;
        node = node->next;
        if (nodeTag == tag) return 1;
    }
c:
    if (node != 0) goto b;
    return 0;
}
