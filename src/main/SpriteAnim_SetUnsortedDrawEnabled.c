#include "types.h"

typedef struct { u8 pad[0x5fa8]; u32 managerFlags; } SpriteAnimUnsortedDrawManagerPrefixView;

void SpriteAnim_SetUnsortedDrawEnabled(SpriteAnimUnsortedDrawManagerPrefixView *manager, s32 enabled)
{
    manager->managerFlags = manager->managerFlags & ~8;
    if (enabled == 0) {
        manager->managerFlags = manager->managerFlags | 8;
    }
}
