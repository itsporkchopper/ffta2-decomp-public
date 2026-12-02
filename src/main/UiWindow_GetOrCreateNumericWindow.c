#include "types.h"
extern void *UiWindow_GetNumericWindowForDisplayType(void *a, void *b);
extern void *UiObj_Create(s32 objectStorage, s32 size, void *handlerAddress, void *initMessage);
extern void UiWindow_HandleNumericWindowMessage(void);
void *UiWindow_GetOrCreateNumericWindow(void *a, void *configuration)
{
    struct { u32 x; void *a; void *b; } s;
    void *r = UiWindow_GetNumericWindowForDisplayType(a, configuration);
    if (r != 0) {
        return r;
    }
    s.a = a;
    s.b = configuration;
    return UiObj_Create(0, 0xcc, UiWindow_HandleNumericWindowMessage, &s);
}
