#include "types.h"
#pragma opt_strength_reduction off
typedef struct { u32 f0, f4, f8, fc, f10, f14, f18, f1c; } E;
extern E gMsgGroups[];
extern s32 FileEntry_IsDone();
extern void FileEntry_Close();
s32 MsgGroup_PollAllPendingLoads(void)
{
    s32 r = 1;
    s32 i = 0;
    goto cond;
body:
    {
        E *e = &gMsgGroups[i];
        if (e->f8 != 0) {
            if (FileEntry_IsDone(e->f8) != 0) {
                FileEntry_Close(e->f8);
                e->f8 = 0;
            } else {
                r = 0;
            }
        }
        if (e->f14 != 0) {
            if (FileEntry_IsDone(e->f14) != 0) {
                FileEntry_Close(e->f14);
                e->f14 = 0;
            } else {
                r = 0;
            }
        }
    }
    i++;
cond:
    if (i < 0x2f) goto body;
    return r;
}
