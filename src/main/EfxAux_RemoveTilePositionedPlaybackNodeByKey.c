#include "types.h"

typedef struct Node {
    u32 f0;
    struct Node *next;
    u8 f8;
} Node;

extern struct { Node *p0; u32 p4; } gEfxAuxSharedPlaybackHeadAndResource;
extern u8 gAudioStreamThreadStackTop[];
extern void DList_Remove(Node *, u8 *);
extern void Mem_FreeAny(Node *);
extern void EfxAux_FreeSharedPlaybackBuffersAndNodes(void);

s32 EfxAux_RemoveTilePositionedPlaybackNodeByKey(u8 key)
{
    Node *n;
    Node *m;

    n = gEfxAuxSharedPlaybackHeadAndResource.p0;
    goto c;
b:
    if (n->f8 == key) {
        m = n;
        goto e;
    }
    n = n->next;
c:
    if (n != 0) goto b;
e:
    if (n == 0) return 0;
    DList_Remove(m, gAudioStreamThreadStackTop + 4);
    if (gEfxAuxSharedPlaybackHeadAndResource.p0 == 0) EfxAux_FreeSharedPlaybackBuffersAndNodes();
    Mem_FreeAny(m);
    return 1;
}
