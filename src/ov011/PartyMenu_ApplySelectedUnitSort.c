#include "types.h"

extern void PartyMenu_SortUnitGridEntries(void *, u16);
extern void Sound_PlayMenuHenseiEffect(s32);

s32 PartyMenu_ApplySelectedUnitSort(u8 *self) {
    if (*(u16 *)(self + 0x59a) != 0xe) {
        *(u32 *)(self + 0x5a0) = (*(u32 *)(self + 0x5a0) & ~1) | 1;
        PartyMenu_SortUnitGridEntries(*(void **)(self + 0x7c), *(u16 *)(self + 0x59a));
        Sound_PlayMenuHenseiEffect(3);
    }
    return 4;
}
