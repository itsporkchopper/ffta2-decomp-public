#include "types.h"

extern const u8 data_0211c378[];
extern void UiTexture_FindByName(const void *p);
extern void func_020a2d04(void);

void func_0204b7b4(void)
{
    UiTexture_FindByName(data_0211c378);
    func_020a2d04();
}
