#include "types.h"
typedef struct { u8 *p; u32 pad[3]; } T;
typedef struct { u8 p0[8]; u8 f8; } L;
typedef struct { u8 p0[0xc]; u32 : 4; s32 f : 1; u8 p1[0xf0 - 0x10]; u8 p2[0x10]; L *f100; u8 p3[8]; T *f10c; } G;
extern G *gMapControl;
extern s32 Map_IsLoaded();
extern BOOL Map_ResumeTextureAnimation();
void Map_ResumeAllTextureAnimations(void)
{
    u8 i;
    if (Map_IsLoaded() == 0) return;
    if (gMapControl->f == 0 || gMapControl->f100 == 0) return;
    i = 0;
    goto cond;
body:
    Map_ResumeTextureAnimation(*gMapControl->f10c[i].p);
    i = i + 1;
cond:
    if (i < gMapControl->f100->f8) goto body;
}
