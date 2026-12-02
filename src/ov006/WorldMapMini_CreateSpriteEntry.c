#include "types.h"

typedef struct SpriteEntryView {
    u8 active;
    u8 priority;
    u16 x;
    u16 y;
    u16 metadataIndex;
    u16 groupId;
} SpriteEntryView;

extern SpriteEntryView *WorldMapMini_FindFreeSpriteEntry(void);

SpriteEntryView *WorldMapMini_CreateSpriteEntry(s32 metadataIndex, s32 x, s32 y, s32 priority, u32 groupId)
{
    SpriteEntryView *spriteEntry = WorldMapMini_FindFreeSpriteEntry();
    spriteEntry->active = 1;
    spriteEntry->x = x;
    spriteEntry->y = y;
    spriteEntry->metadataIndex = metadataIndex;
    spriteEntry->priority = priority;
    spriteEntry->groupId = groupId;
    return spriteEntry;
}
