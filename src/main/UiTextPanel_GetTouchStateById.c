#include "types.h"
typedef struct { u8 pad[0x78]; u32 f0 : 2; u32 f : 1; } P;
extern P *UiTextPanel_FindById(s32);
extern s32 UiTextPanel_PollTouchState(P *);
s32 UiTextPanel_GetTouchStateById(s32 a)
{
    P *p = UiTextPanel_FindById(a);
    if (p == 0) return 0;
    if (p->f == 0) return 0;
    return UiTextPanel_PollTouchState(p);
}
