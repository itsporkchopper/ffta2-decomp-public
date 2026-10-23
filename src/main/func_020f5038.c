#include "types.h"
extern void func_020f2478(u32 id, void *o);
u32 func_020f5038(u32 id)
{
    u16 buf[14];
    func_020f2478(id, buf);
    return buf[1];
}
