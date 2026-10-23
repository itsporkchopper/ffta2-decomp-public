#include "types.h"
typedef struct { u8 p0[0x10]; u8 f10[8]; } X;
typedef struct { u8 p0[0x1a]; u16 f1a; } G;
typedef struct { u8 n : 4; } E;
extern G *data_0212eea8;
extern s32 func_0208f200();
extern E *func_0208b158();
void func_02090588(s32 a, s32 b, u8 c)
{
    E *e;
    s32 n;
    if (func_0208f200() == 0) return;
    e = func_0208b158((u8 *)data_0212eea8 + 0x10, a, b);
    if (e == 0) return;
    n = e->n;
    if (n == c) return;
    if (n == 0) {
        data_0212eea8->f1a++;
    } else if (c == 0) {
        data_0212eea8->f1a--;
    }
    e->n = c;
}
