#include "types.h"
typedef struct { u8 pad[0x80]; u32 pad0 : 3; s32 f3 : 1; } O;
extern void UiObj_Destroy(O *);
void *MenuWidget_DestroyTimedMessageHostIfClosed(O *o)
{
    if (o == 0) return 0;
    if (!o->f3) return o;
    UiObj_Destroy(o);
    return 0;
}
