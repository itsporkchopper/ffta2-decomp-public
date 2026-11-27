#include "types.h"
typedef struct {
    u32 f0, f4, f8, fc;
    s16 f10, f12;
    u32 f14, f18, f1c;
    u32 a : 3;
    u32 b : 1;
    u32 x : 1;
    u32 c : 1;
    u32 c2 : 1;
    u32 pad : 25;
    s16 f24, f26;
    u32 f28, f2c;
    u32 d : 2;
    u32 e : 1;
    u32 pad2 : 29;
} S;
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 UiWindow_CreateMessageRequest(void *p);
extern void UiWindow_OpenRequest(void);
void MenuWidget_SubmitHostMessageRequest(u8 *a, u16 b)
{
    S s;
    MI_CpuFill8(&s, 0, 0x34);
    s.f28 = (u32)a;
    s.f24 = b;
    s.e = 1;
    MI_CpuFill8(&s, 0, 0x24);
    s.f0 = 1;
    s.f4 = 0;
    s.fc = 0;
    s.f1c = 1;
    s.f10 = 0x7fff;
    s.f12 = 0x7fff;
    s.f8 = 1;
    s.f0 = 1;
    s.b = 1;
    s.b = 0;
    s.c = 1;
    s.c2 = 1;
    s.f18 = 0;
    *(u32 *)(a + 0x88) = UiWindow_CreateMessageRequest(&s);
    UiWindow_OpenRequest();
}
