#include "types.h"

typedef struct {
    u8 pad[0x80];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
} O;

extern void UiObj_Destroy(void);

s32 UiWindow_DestroyChoiceHostIfClosed(O *o)
{
    if (o == 0) return 0;
    if (o->b3 == 0) return;
    UiObj_Destroy();
    return 0;
}
