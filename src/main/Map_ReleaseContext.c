#include "types.h"
extern struct { u32 p[3]; u32 f0c; } *gMapControl;
extern s32 Map_IsContextMissing(void);
extern s32 Map_IsUnloadedOrUninitialized(void);
extern void Map_RequestUnload(void);
extern void Mem_Free(void *);
void Map_ReleaseContext(void)
{
    if (Map_IsContextMissing() != 0) return;
    if (Map_IsUnloadedOrUninitialized() == 0) {
        Map_RequestUnload();
        gMapControl->f0c |= 2;
    } else {
        if (gMapControl != 0) Mem_Free(gMapControl);
        gMapControl = 0;
    }
}
