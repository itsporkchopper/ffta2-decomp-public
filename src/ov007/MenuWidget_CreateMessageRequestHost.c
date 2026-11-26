#include "types.h"
typedef struct { u16 a; } A;
typedef struct { u32 x; A *p; u32 y; } B;
extern void MenuWidget_HandleMessageRequestHostMessage(void);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void UiObj_Create(u32 a, u32 b, void *c, void *d);
void MenuWidget_CreateMessageRequestHost(u16 a)
{
    A s;
    B t;
    MI_CpuFill8(&s, 0, 2);
    s.a = a;
    t.p = &s;
    UiObj_Create(0, 0x8c, MenuWidget_HandleMessageRequestHostMessage, &t);
}
