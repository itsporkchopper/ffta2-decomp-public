#include "types.h"
extern s32 Map_IsInitialized();
extern s32 func_020d62ac();
s32 func_0208ffd0(s32 a)
{
    if (Map_IsInitialized() == 0) return 0;
    switch (a) {
    case 0:
        return 0x1f;
    case 1:
    case 2:
        return func_020d62ac(a);
    }
    return 0;
}
