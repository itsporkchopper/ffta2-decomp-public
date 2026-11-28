#include "types.h"

typedef struct Node {
    u32 f0;
    struct Node *next;
    u8 f8;
} Node;

extern struct { Node *p0; u32 p4; } gEfxAuxSharedPlaybackHeadAndResource;
extern u8 gAudioStreamThreadStackTop[];
extern void EfxAux_AllocPlaybackBuffers(u32);
extern Node *Mem_AllocByCategory(u32, u32);
extern void DList_Append(Node *, void *);

Node *EfxAux_CreateKeyedPlaybackNode(u8 key)
{
    Node *n;
    Node *m;

    n = gEfxAuxSharedPlaybackHeadAndResource.p0;
    if (n == 0) {
        EfxAux_AllocPlaybackBuffers(gEfxAuxSharedPlaybackHeadAndResource.p4);
    } else {
        goto c;
    b:
        if (key == n->f8) return 0;
        n = n->next;
    c:
        if (n != 0) goto b;
    }
    m = Mem_AllocByCategory(0x18, 2);
    m->f8 = key;
    DList_Append(m, gAudioStreamThreadStackTop + 4);
    return m;
}
