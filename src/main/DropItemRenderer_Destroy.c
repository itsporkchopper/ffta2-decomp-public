#include "types.h"
typedef struct { u8 pad[0xc93c]; s8 b; } G;
typedef struct { u8 pad[0xe0]; s32 h; void *t; } O;
extern void Task_Kill(void *a);
extern void SpriteFrame_FreeRuntime(s32 h);
extern G *Battle_GetContext(void);
void DropItemRenderer_Destroy(O *o)
{
    s32 h;
    Task_Kill(o->t);
    h = o->h;
    if (h == -1 && h == 0) {} else SpriteFrame_FreeRuntime(h);
    Battle_GetContext()->b--;
}
