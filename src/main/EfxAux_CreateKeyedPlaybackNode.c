#include "types.h"

typedef struct EfxAuxKeyedPlaybackNodeView {
    u32 f0;
    struct EfxAuxKeyedPlaybackNodeView *next;
    u8 key;
} EfxAuxKeyedPlaybackNodeView;

extern struct { EfxAuxKeyedPlaybackNodeView *p0; u32 p4; } gEfxAuxSharedPlaybackHeadAndResource;
extern u8 gAudioStreamThreadStackTop[];
extern void EfxAux_AllocPlaybackBuffers(u32);
extern EfxAuxKeyedPlaybackNodeView *Mem_AllocByCategory(u32, u32);
extern void DList_Append(EfxAuxKeyedPlaybackNodeView *, void *);

EfxAuxKeyedPlaybackNodeView *EfxAux_CreateKeyedPlaybackNode(u8 key)
{
    EfxAuxKeyedPlaybackNodeView *node;
    EfxAuxKeyedPlaybackNodeView *newNode;

    node = gEfxAuxSharedPlaybackHeadAndResource.p0;
    if (node == 0) {
        EfxAux_AllocPlaybackBuffers(gEfxAuxSharedPlaybackHeadAndResource.p4);
    } else {
        goto c;
    b:
        if (key == node->key) return 0;
        node = node->next;
    c:
        if (node != 0) goto b;
    }
    newNode = Mem_AllocByCategory(0x18, 2);
    newNode->key = key;
    DList_Append(newNode, gAudioStreamThreadStackTop + 4);
    return newNode;
}
