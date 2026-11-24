#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211dd0c[];
typedef struct { u8 pad[0x9d94]; u32 f; } G;
extern G *Battle_GetContext(void);
s32 func_020d8cd0(void *s)
{
    s32 a;
    func_01ff9218(s, data_0211dd0c, &a);
    if (a != 0) {
        Battle_GetContext()->f &= ~2;
    } else {
        Battle_GetContext()->f |= 2;
    }
    return 2;
}
