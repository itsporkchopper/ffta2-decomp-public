#include "types.h"

typedef struct { s32 f0 : 1; s32 f1 : 1; } Fl;
typedef struct { u32 a, b, c, d; Fl fl; } A;
typedef struct { u32 x; void *p; u32 y; } B;

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 UiObj_Create(u32 a, u32 b, void *c, void *d);
extern void MenuWidget_HandleMaskedIconListMessage();

u32 MenuWidget_CreateMaskedIconList(u32 a, u32 b, u32 c, u32 d, Fl *e)
{
    B t;
    A s;
    MI_CpuFill8(&s, 0, 0x14);
    s.a = a;
    s.b = b;
    s.c = c;
    s.d = d;
    if (e != 0) {
        s.fl.f0 = e->f0;
        s.fl.f1 = e->f1;
    }
    t.p = &s;
    return UiObj_Create(0, 0xa4, MenuWidget_HandleMaskedIconListMessage, &t);
}
