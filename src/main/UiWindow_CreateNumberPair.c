#include "types.h"

extern s32 gUiWindows[];
extern void UiWindow_HandleNumberPairMessage(void);
extern void UiObj_Create(s32 objectStorage, s32 size, void *handlerAddress, void *initMessage);

void UiWindow_CreateNumberPair(s32 a, s32 b)
{
    struct { s32 a; s32 b; s32 c; } t;

    if (gUiWindows[10] != 0) return;
    t.b = a;
    t.c = b;
    UiObj_Create(0, 0x80, UiWindow_HandleNumberPairMessage, &t);
}
