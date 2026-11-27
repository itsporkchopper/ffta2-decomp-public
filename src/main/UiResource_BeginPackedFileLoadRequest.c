#include "types.h"
typedef struct { s32 f0; s32 f4; u8 f8; } E;
typedef struct { u8 pad[0x10]; s32 f10; } S;
extern S *FileEntry_LoadPackedAllocatedByMode(s32, s32, s32, s32, s32, s32);
extern E *UiResource_GetFreeLoadRequest(void);
void UiResource_BeginPackedFileLoadRequest(s32 a, s32 b, s32 c, s32 d) {
    S *s = FileEntry_LoadPackedAllocatedByMode(a, b, c, d, 1, 0);
    E *e = UiResource_GetFreeLoadRequest();
    e->f4 = s->f10;
    e->f0 = (s32)s;
    e->f8 = 1;
}
