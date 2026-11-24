#include "types.h"
extern void func_0202ac50(u8 *a, u8 *b, u8 *c, u32 d);
void func_020298a4(u8 *transform, u32 matrixOut)
{
    func_0202ac50(*(u8 **)(transform + 0xe0) + 0x130, transform, transform + 0x148, matrixOut);
}
