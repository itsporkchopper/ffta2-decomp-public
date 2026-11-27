#include "types.h"

typedef struct {
    u8 a;
    s32 b;
} A;

typedef struct {
    s32 f0;
    A *f4;
    s32 f8;
} B;

extern void MenuWidget_HandleValueChoiceHostMessage(void);
extern void UiObj_Create(s32, s32, void *, void *);

void MenuWidget_CreateValueChoiceHost(u8 a, s32 b)
{
    B y;
    A x;
    x.a = a;
    x.b = b;
    y.f4 = &x;
    UiObj_Create(0, 0x90, MenuWidget_HandleValueChoiceHostMessage, &y);
}
