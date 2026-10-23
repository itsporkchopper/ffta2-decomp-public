#include "types.h"
extern s32 func_0208f048();
extern s32 func_020d62ac();
s32 func_0208ffd0(s32 a)
{
    if (func_0208f048() == 0) return 0;
    switch (a) {
    case 0:
        return 0x1f;
    case 1:
    case 2:
        return func_020d62ac(a);
    }
    return 0;
}
