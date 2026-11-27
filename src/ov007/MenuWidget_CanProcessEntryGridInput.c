#include "types.h"

extern u32 MenuWidget_CanProcessGridInput(void *s);

u32 MenuWidget_CanProcessEntryGridInput(u8 *s)
{
    if (s == 0) return 0;
    if (s[0x7c] != 10) return 0;
    return MenuWidget_CanProcessGridInput(s);
}
