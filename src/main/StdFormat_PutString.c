#include "types.h"

typedef struct Buf {
    u32 remaining;
    u8 *cursor;
} Buf;

void StdFormat_PutString(Buf *buffer, s8 *src, s32 len)
{
    u32 i;
    u32 copyCount;
    if (len <= 0) return;
    i = 0;
    copyCount = buffer->remaining;
    if (copyCount > len) copyCount = len;
    for (; i < copyCount; i++) {
        buffer->cursor[i] = src[i];
    }
    buffer->remaining -= copyCount;
    buffer->cursor += len;
}
