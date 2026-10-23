#include "types.h"
extern void func_02091fe4(s16 *, s16 *, s16 *, s16, s16, s16);
void func_020921c0(s16 *a, s16 *b, s16 *c, s16 d, s16 e, s16 f)
{
    func_02091fe4(a, b, c, d * 32 + 16, e * 16, f * 32 + 16);
}
