#include "types.h"
typedef struct { u8 pad[0x13c2]; u8 f; } S;
extern S *func_020bca7c();
void func_020f5e20(u8 v)
{
    func_020bca7c()->f = v;
}
