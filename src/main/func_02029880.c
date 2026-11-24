#include "types.h"
extern void func_0202ac50(u8 *a, u8 *b, u8 *c, u32 d);
void func_02029880(u8 *transform, u32 matrixOut)
{
    func_0202ac50(*(u8 **)(transform + 0xe0) + 0xac, transform, transform + 0xfc, matrixOut);
}
