#include "types.h"
extern void *UiWindow_GetNumericWindowForDisplayType(void *a, void *b);
extern void *UiObj_Create(s32 a, s32 b, void *c, void *d);
extern void UiWindow_HandleNumericWindowMessage(void);
void *UiWindow_GetOrCreateNumericWindow(void *a, void *b)
{
    struct { u32 x; void *a; void *b; } s;
    void *r = UiWindow_GetNumericWindowForDisplayType(a, b);
    if (r != 0) {
        return r;
    }
    s.a = a;
    s.b = b;
    return UiObj_Create(0, 0xcc, UiWindow_HandleNumericWindowMessage, &s);
}
