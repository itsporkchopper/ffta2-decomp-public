#include "types.h"
typedef struct { u8 pad[0xc918]; s32 f918; } G;
extern G *Battle_GetContext(void);
extern void func_02061370(s32);
void func_0206d598(s32 a)
{
    if (Battle_GetContext() != 0) Battle_GetContext()->f918 = 0;
    func_02061370(a);
    if (Battle_GetContext() == 0) return;
    Battle_GetContext()->f918 = a;
}
