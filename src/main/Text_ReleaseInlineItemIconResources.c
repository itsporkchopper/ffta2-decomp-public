#include "types.h"

extern s32 data_021299c4[];
extern s32 data_021299bc[];
extern s32 data_021299b4[];
extern s32 data_021299ac[];
extern struct { u32 pad0; u32 pad4; s32 f8; } data_02129998;
extern void Heap_FreeById(s32 a, s32 *b);
extern void Mem_FreeThunk(s32 p);
extern void ItemIcon_UnloadSlot(s32 a);

void Text_ReleaseInlineItemIconResources(s32 i)
{
    if (data_021299c4[i] != -1) {
        Heap_FreeById(1, &data_021299c4[i]);
    }
    if (data_021299bc[i] != -1) {
        Heap_FreeById(9, &data_021299bc[i]);
    }
    if (data_021299b4[i] != 0) {
        Mem_FreeThunk(data_021299b4[i]);
        data_021299b4[i] = 0;
    }
    if (data_021299ac[i] != 0) {
        Mem_FreeThunk(data_021299ac[i]);
        data_021299ac[i] = 0;
    }
    if (data_02129998.f8 != 0) {
        ItemIcon_UnloadSlot(3);
        data_02129998.f8 = 0;
    }
}
