#include "types.h"
typedef struct { u8 p[0x7c]; u8 f7c; } O;
extern void func_020b26d8(O *);
void func_020fc3fc(O *o)
{
    if (o == 0) return;
    if (o->f7c != 4) return;
    o->f7c = 5;
    func_020b26d8(o);
}
