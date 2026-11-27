#include "types.h"
extern struct { u32 pad[3]; u32 fc; } data_02130174;
extern void MenuGraphics_BeginSharedSubResourceLoads(void);
void MenuGraphics_EnableAndLoadSharedSubResources(void)
{
    data_02130174.fc = 1;
    MenuGraphics_BeginSharedSubResourceLoads();
}
