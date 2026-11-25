#include "types.h"
typedef struct { u8 pad[0xc]; u16 fc; u8 pad2[0xe]; u8 name[0x18]; u8 pad3[0x84 - 0x34]; } UiTextureCacheEntryView;
extern struct { UiTextureCacheEntryView e[0x18]; s32 n; } gUiTextureCache;
extern s32 strcmp(void *, u8 *);
extern void String_CopyTerminated(void *, u8 *, u32);
UiTextureCacheEntryView *UiTexture_ReserveCacheEntry(u8 *name) {
    s32 i;
    UiTextureCacheEntryView *cacheEntry;
    cacheEntry = gUiTextureCache.e;
    i = 0;
    goto cond;
body:
    if ((cacheEntry->fc & 1) == 0) goto found;
    if (strcmp(cacheEntry->name, name) == 0) {
        return 0;
    }
    i++;
    cacheEntry++;
cond:
    if (i < 0x18) goto body;
found:
    if (i == 0x18) {
        return 0;
    }
    cacheEntry->fc = 1;
    String_CopyTerminated(cacheEntry->name, name, 0x18);
    gUiTextureCache.n++;
    return cacheEntry;
}
