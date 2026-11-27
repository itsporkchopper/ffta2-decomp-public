#include "types.h"

typedef struct { s32 f0 : 1; s32 f1 : 1; } Fl;
typedef struct { u32 a; Fl fl; } A;
typedef struct { u32 x; void *p; u32 y; } B;

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 UiObj_Create(u32 a, u32 b, void *c, void *d);
extern void MenuWidget_HandleListHostMessage();

u32 MenuWidget_CreateListHost(u32 a, Fl *e)
{
    B t;
    A s;
    MI_CpuFill8(&s, 0, 8);
    s.a = a;
    if (e != 0) {
        s.fl.f0 = e->f0;
        s.fl.f1 = e->f1;
    }
    t.p = &s;
    return UiObj_Create(0, 0x9c, MenuWidget_HandleListHostMessage, &t);
}
