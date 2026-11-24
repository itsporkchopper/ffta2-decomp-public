#include "types.h"
typedef struct { u8 pad[0xc]; void (*fn)(s32); } S;
extern s32 FileEntry_HasFreeSlot(void);
void func_0203c134(S *s)
{
    for (;;) {
        if (FileEntry_HasFreeSlot() > 0) return;
        s->fn(1);
    }
}
