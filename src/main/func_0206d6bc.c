#include "types.h"
typedef struct { u8 pad[0xc930]; u32 f930; } G;
extern G *Battle_GetContext(void);
void func_0206d6bc(void)
{
    Battle_GetContext()->f930 |= 2;
}
