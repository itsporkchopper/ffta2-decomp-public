#include "types.h"
extern s32 Map_IsInitialized();
extern void func_020d6294();
void func_0208ffa4(s32 a, s32 b)
{
    Map_IsInitialized();
    switch (a) {
    case 1:
    case 2:
        func_020d6294(a, b);
        break;
    }
}
