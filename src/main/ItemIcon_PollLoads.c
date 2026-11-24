#include "types.h"
typedef struct { void *f0; u32 f4; void *f8; u32 fc; } E;
extern E gItemIconLoadSlots[];
extern s32 FileEntry_IsDone(void *p);
extern void FileEntry_Close(void *p);
s32 ItemIcon_PollLoads(void)
{
    E *t;
    s32 i;
    u32 z;
    i = 0;
    t = gItemIconLoadSlots;
    z = i;
    goto cond;
body:
    if (t[i].f0 != 0) {
        if (FileEntry_IsDone(t[i].f0) != 0) {
            FileEntry_Close(t[i].f0);
            t[i].f0 = (void *)z;
        } else {
            return 0;
        }
    }
    i++;
cond:
    if (i < 5) goto body;
    return 1;
}
