#include "types.h"

extern s32 FileEntry_IsDone(s32 p);
extern void FileEntry_Close(s32 p);

s32 FileEntry_PollAndCloseArray(s32 *a, s32 n)
{
    s32 i = 0;
    s32 r = 1;
    goto cond;
body:
    if (a[i] != 0) {
        if (FileEntry_IsDone(a[i]) == 0) {
            r = 0;
        } else {
            FileEntry_Close(a[i]);
            a[i] = 0;
        }
    }
    i++;
cond:
    if (i < n) goto body;
    return r;
}
