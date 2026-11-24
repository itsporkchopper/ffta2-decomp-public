#include "types.h"
typedef struct { s32 f0; s32 f4; u8 f8; u8 pad[0xf]; } E;
extern E gUiResourceLoadRequests[];
extern void MI_CpuFill8(void *, s32, s32);
E *UiResource_GetFreeLoadRequest(void) {
    E *e = gUiResourceLoadRequests;
    s32 i = 0;
    goto cond;
body:
    if (e->f8 == 0) {
        MI_CpuFill8(e, 0, 0x18);
        return e;
    }
    i++;
    e++;
cond:
    if (i < 0x14) goto body;
    return 0;
}
