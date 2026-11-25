#include "types.h"

typedef struct {
    u8 pad[0x86];
    u8 f86;
} O;

extern void NameEntry_SetKeyboardLayout(O *, u32);

void NameEntry_HandleLayoutSelectionRequest(O *o, s32 msg, u32 v)
{
    if (msg != 0x10000005) return;
    if (v == o->f86) return;
    NameEntry_SetKeyboardLayout(o, (u8)v);
}
