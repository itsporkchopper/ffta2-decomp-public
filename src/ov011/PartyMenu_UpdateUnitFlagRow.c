#include "types.h"

typedef struct {
    u32 unk0;
    u32 unk4;
} UnkPair;

extern void UiList_UpdateSelectedRowMarker(void *, s32, s32);
extern void *UiElement_FindById(s32, s32);
extern void UiText_SetString(void *, u32, s32);

s32 PartyMenu_UpdateUnitFlagRow(u8 *self, s32 a1, s32 a2, s32 a3) {
    UnkPair *table = *(UnkPair **)(self + 0x218);
    UiList_UpdateSelectedRowMarker(*(void **)(self + 0x7c), a2, a3);
    UiText_SetString(UiElement_FindById(a1, 5), table[a3].unk0, 0);
    return 1;
}
