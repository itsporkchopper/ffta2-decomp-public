#include "types.h"

typedef struct EfxAuxKeyedPlaybackNodeView {
    u32 f0;
    struct EfxAuxKeyedPlaybackNodeView *next;
    u8 key;
} EfxAuxKeyedPlaybackNodeView;

extern struct { EfxAuxKeyedPlaybackNodeView *p0; u32 p4; } gEfxAuxSharedPlaybackHeadAndResource;
extern u8 gAudioStreamThreadStackTop[];
extern void DList_Remove(EfxAuxKeyedPlaybackNodeView *, u8 *);
extern void Mem_FreeAny(EfxAuxKeyedPlaybackNodeView *);
extern void EfxAux_FreeSharedPlaybackBuffersAndNodes(void);

s32 EfxAux_RemoveTilePositionedPlaybackNodeByKey(u8 key)
{
    EfxAuxKeyedPlaybackNodeView *node;
    EfxAuxKeyedPlaybackNodeView *matchedNode;

    node = gEfxAuxSharedPlaybackHeadAndResource.p0;
    goto c;
b:
    if (node->key == key) {
        matchedNode = node;
        goto e;
    }
    node = node->next;
c:
    if (node != 0) goto b;
e:
    if (node == 0) return 0;
    DList_Remove(matchedNode, gAudioStreamThreadStackTop + 4);
    if (gEfxAuxSharedPlaybackHeadAndResource.p0 == 0) EfxAux_FreeSharedPlaybackBuffersAndNodes();
    Mem_FreeAny(matchedNode);
    return 1;
}
