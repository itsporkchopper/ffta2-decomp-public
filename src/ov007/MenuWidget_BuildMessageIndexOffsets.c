#include "types.h"

extern u32 func_021069fc(u32 a, u32 b);
extern u32 func_02106a60(u32 a, u32 b);

u32 MenuWidget_BuildMessageIndexOffsets(u32 sel, u32 a, u32 b)
{
    u32 r = 0;
    switch (sel) {
    case 0:
        r = func_021069fc(a, b);
        break;
    case 1:
        r = func_02106a60(a, b);
        break;
    }
    return r;
}
