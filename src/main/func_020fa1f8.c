#include "types.h"
typedef struct { u8 p[0x1a4]; u32 f1a4 : 1; } Q;
typedef struct { u8 p[0x10]; Q *f10; } O;
extern void func_020f9948(void);
extern void G3X_SetClearColor(u32, u32, u32, u32, u32);
void func_020fa1f8(O *o)
{
    if (o->f10->f1a4 != 0) return;
    func_020f9948();
    G3X_SetClearColor(0, 0x1f, 0x7fff, 0x3f, 0);
}
