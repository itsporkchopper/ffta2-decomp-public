#include "types.h"
extern s16 *func_02083348(void);
void func_02091a18(s16 *a, s16 *b)
{
    if (a != 0) *a = func_02083348()[0];
    if (b != 0) *b = func_02083348()[1];
}
