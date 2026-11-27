#include "types.h"
extern s32 FileEntry_IsDone(void *p);
extern void FileEntry_Close(void *p);
extern void MI_CpuCopy8(void *dst, void *src, u32 n);
s32 MenuGraphics_PollUnitResourceRead(void **hp, void *src, u8 *outb, u8 *buf)
{
    if (FileEntry_IsDone(*hp) != 0) {
        FileEntry_Close(*hp);
        *hp = 0;
        if (src != 0) MI_CpuCopy8(buf, src, 0x20);
        if (outb != 0) *outb = buf[0x20];
        return 1;
    }
    return 0;
}
