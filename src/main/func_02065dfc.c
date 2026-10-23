#include "types.h"
extern u32 func_0205d820(void);
extern BOOL func_02065ea8(u32);
extern BOOL func_02065d94(u32);
extern BOOL func_02065fb4(u32);
typedef struct { u8 pad[0x10]; u8 *p; } O;
BOOL func_02065dfc(u32 a, O *o, u32 c)
{
    u32 h = func_0205d820();
    if (func_02065ea8(h) || func_02065d94(h) || func_02065fb4(h)) return 1;
    return o->p[0x143] == c;
}
