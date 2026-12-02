#include "sprite_resource.h"


void SpriteAnim_SetUnsortedDrawEnabled(SpriteAnimManager *manager, s32 enabled)
{
    manager->managerFlags = manager->managerFlags & ~8;
    if (enabled == 0) {
        manager->managerFlags = manager->managerFlags | 8;
    }
}
