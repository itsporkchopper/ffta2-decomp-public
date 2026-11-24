#include "types.h"
typedef struct { u8 pad[0x18]; } E;
extern E gUiResourceLoadRequests[];
extern void func_020a3c40(E *);
void func_020a3cb8(void) {
    E *e = gUiResourceLoadRequests;
    s32 i = 0;
    goto cond;
body:
    func_020a3c40(e);
    i++;
    e++;
cond:
    if (i < 0x14) goto body;
}
