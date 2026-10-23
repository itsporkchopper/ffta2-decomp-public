#include "types.h"

extern BOOL func_020e5540(u8 *o);
extern void func_020e5560(u8 *o);

u8 *func_020e5574(u8 *o)
{
    if (o == 0) return 0;
    if (func_020e5540(o) == 0) return o;
    func_020e5560(o);
    return 0;
}
