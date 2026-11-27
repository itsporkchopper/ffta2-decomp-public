#include "types.h"

typedef struct {
    u8 pad[0x24];
    u8 f24[0x88];
    u32 fac;
} O;

typedef struct {
    u32 pad[2];
    u32 f8;
} P;

extern const u8 gUiWindowBattleClearSequenceChildCommands[];

extern void UiWindow_SetLayoutId(void *o, s32 v);
extern void UiSequence_SetCommands(void *o, const void *p, s32 n);
extern void UiWindow_OpenRequest(void *o);
extern P *UiElement_FindById(void *p, s32 v);

void UiWindow_BeginBattleClearSequenceChild(O *o)
{
    P *p;

    UiWindow_SetLayoutId(o, 0);
    UiSequence_SetCommands(o, gUiWindowBattleClearSequenceChildCommands, 4);
    UiWindow_OpenRequest(o);
    switch (o->fac) {
    case 0:
        p = UiElement_FindById(o->f24, 0);
        p->f8 &= ~0x400000;
        break;
    case 1:
        p = UiElement_FindById(o->f24, 1);
        p->f8 &= ~0x400000;
        break;
    }
}
