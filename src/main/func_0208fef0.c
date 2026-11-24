#include "types.h"
typedef struct { u8 p0[0xd3]; u8 fd3; } G;
extern G *data_0212eea8;
extern s32 Map_IsInitialized();
extern u8 func_020d620c();
u8 func_0208fef0(s32 a)
{
    if (Map_IsInitialized() == 0) return 0;
    switch (a) {
    case 0:
        return data_0212eea8->fd3;
    case 1:
    case 2:
        return func_020d620c(a);
    }
    return 0;
}
