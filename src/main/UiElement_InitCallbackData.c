#include "types.h"
extern void UiElement_SetDrawCallback(void *, u32, u32, u32);
typedef struct { u8 pad[0x10]; u8 f10; } A;
typedef struct { A *a; u8 pad[0x19]; u8 f1d; } C;
void UiElement_InitCallbackData(C *c)
{
    c->f1d = c->a->f10;
    UiElement_SetDrawCallback(c, 0, 0, 0);
}
