#include "types.h"
typedef struct { u8 pad[0xc91c]; u32 f91c; } G;
extern G *Battle_GetContext(void);
extern void func_0207270c(u32);
void func_0206d530(void)
{
    if (Battle_GetContext() == 0) return;
    if (Battle_GetContext()->f91c == 0) return;
    func_0207270c(Battle_GetContext()->f91c);
    Battle_GetContext()->f91c = 0;
}
