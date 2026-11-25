#include "types.h"
extern u8 *gWorldMap;
extern void TextObject_DestroyById(void);
void func_ov003_021337b4(void)
{
    if (*(s16 *)(gWorldMap + 0x837c) == -1) {
        return;
    }
    TextObject_DestroyById();
    *(s16 *)(gWorldMap + 0x837c) = -1;
}
