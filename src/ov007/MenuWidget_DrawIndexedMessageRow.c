#include "types.h"

typedef struct { u32 pad[2]; u32 pad2 : 22; u32 f : 1; s16 x; s16 y; } B;

extern B *UiElement_FindById(void *p, u32 i);
extern void UiText_SetMessage(B *b, u32 id, u32 z);

u32 MenuWidget_DrawIndexedMessageRow(u8 *p, void *l, u32 unused, u32 idx)
{
    u32 v = *(u8 *)(idx + *(u32 *)(p + 0x90));
    B *a = UiElement_FindById(l, 5);
    B *b;
    UiText_SetMessage(a, (u16)(v + 0x1f40), 0);
    b = UiElement_FindById(l, 0x18);
    a->x = b->x;
    a->y = b->y;
    return 1;
}
