#include "types.h"
extern struct { u32 pad[3]; u32 fc; } data_02130174;
extern void MenuGraphics_ReleaseSharedSubResources(void);
extern void MenuGraphics_ReleaseStateWhenReadsComplete(void);
void func_020a978c(void)
{
    data_02130174.fc = 0;
    MenuGraphics_ReleaseSharedSubResources();
    MenuGraphics_ReleaseStateWhenReadsComplete();
}
