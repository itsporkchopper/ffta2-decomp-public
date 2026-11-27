#include "types.h"

extern void func_ov011_02140788(void *, u16);
extern void Sound_PlayMenuHenseiEffect(s32);

s32 PartyMenu_ApplySelectedUnitSort(u8 *self) {
    if (*(u16 *)(self + 0x59a) != 0xe) {
        *(u32 *)(self + 0x5a0) = (*(u32 *)(self + 0x5a0) & ~1) | 1;
        func_ov011_02140788(*(void **)(self + 0x7c), *(u16 *)(self + 0x59a));
        Sound_PlayMenuHenseiEffect(3);
    }
    return 4;
}
