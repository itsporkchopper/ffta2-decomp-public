#include "types.h"

typedef struct {
    u8 pad0[0x94];
    u8 h94[4];
    u32 a98;
    u32 a9c;
    u32 aa0;
    u32 aa4;
    s32 aa8;
    s32 aac;
    s32 ab0;
    s32 ab4;
    s32 ab8;
    s32 abc;
    s32 n : 4;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
} S;

extern S gSndPlayers[];

typedef struct {
    u16 key;
    u16 entryIndex;
    u16 greaterChildIndex;
    u16 lesserChildIndex;
} PackedResourceNode;

PackedResourceNode *PackedResource_FindNode(PackedResourceNode *nodes, u32 key)
{
    PackedResourceNode *node = nodes;
    for (;;) {
        if (node->key == key) {
            return node;
        }
        if (node->key < key) {
            if (node->greaterChildIndex == 0xffff) {
                goto fail;
            }
            node = nodes + node->greaterChildIndex;
        } else {
            if (node->lesserChildIndex != 0xffff) {
                node = nodes + node->lesserChildIndex;
                continue;
            }
            goto fail;
        }
    }
fail:
    return 0;
}
