#include "types.h"
extern u8 *gWorldMap;
BOOL func_ov003_0213ec1c(void)
{
    switch (*(u32 *)(gWorldMap + 0x1b8)) { default: return 0; case 0: return 1; }
}
