#include "types.h"
typedef struct { u8 pad[0xc930]; u32 f930; } G;
extern G *Battle_GetContext(void);
extern s32 func_020e0934(void);
extern void func_020e0900(void);
void func_0206d6d8(void)
{
    Battle_GetContext()->f930 &= ~2;
    if (func_020e0934() == 6) return;
    if (func_020e0934() == 0) return;
    func_020e0900();
}
