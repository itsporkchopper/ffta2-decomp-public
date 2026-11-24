#include "types.h"
typedef struct { u8 opcode; u8 pad[6]; u8 graphicsId; u8 pad2[8]; } T;
typedef struct { s16 commandCount; s16 pad; T commands[1]; } A;
typedef struct { u8 pad[8]; s32 refCount; } R;
typedef struct {
    u8 pad[8];
    s32 refCount; u32 key; A *animationData; R *paletteEntry; R *frameTableEntry;
} X;
typedef struct { u8 pad[0x3dc4]; void *graphicsList; } C;
extern R *List_FindByKey(void *l, u32 k);
void SpriteResource_RetainAnimation(X *animationEntry, C *cache, u32 resourceId)
{
    T *command;
    s32 i = 0;
    animationEntry->refCount++;
    animationEntry->paletteEntry->refCount++;
    animationEntry->frameTableEntry->refCount++;
    command = (T *)((u8 *)animationEntry->animationData + 4);
    goto cond;
body:
    if (command->opcode == 1) {
        R *graphicsEntry = List_FindByKey(cache->graphicsList, command->graphicsId | (resourceId << 16));
        if (graphicsEntry != 0) graphicsEntry->refCount++;
    }
    command++;
    i++;
cond:
    if (i < animationEntry->animationData->commandCount) goto body;
}
