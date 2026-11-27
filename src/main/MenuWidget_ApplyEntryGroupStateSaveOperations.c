#include "types.h"
typedef struct { u16 h0, h2; u16 l[8]; s32 f0 : 1; s32 f1 : 1; u8 b18; } W;
extern s32 MenuWidget_BuildEntryGroupSummaryFromRecords(u32 id, W *w);
extern void MenuWidget_ClearEntryMappingsAndApplyGroupSaveOperations(u32 id, s32 f, s32 c);
void MenuWidget_ApplyEntryGroupStateSaveOperations(u32 id)
{
    W w;
    s32 x = 1;
    MenuWidget_BuildEntryGroupSummaryFromRecords(id, &w);
    if (w.f0 != 0) return;
    if (w.b18 != 4 && w.b18 != 5 && w.b18 != 6) goto go;
    x = 0;
go:
    MenuWidget_ClearEntryMappingsAndApplyGroupSaveOperations(w.h2, x, 1);
}
