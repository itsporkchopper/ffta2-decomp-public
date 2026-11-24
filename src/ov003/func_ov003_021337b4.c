#include "types.h"
extern u8 *gWorldMap;
extern void func_0204c884(void);
void func_ov003_021337b4(void)
{
    if (*(s16 *)(gWorldMap + 0x837c) == -1) {
        return;
    }
    func_0204c884();
    *(s16 *)(gWorldMap + 0x837c) = -1;
}
