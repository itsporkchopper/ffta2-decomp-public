#include "types.h"

typedef struct Buf {
    u32 remaining;
    u8 *cursor;
} Buf;

void StdFormat_FillChar(Buf *buffer, u8 character, s32 len)
{
    u32 i;
    u32 fillCount;
    if (len <= 0) return;
    i = 0;
    fillCount = buffer->remaining;
    if (fillCount > len) fillCount = len;
    for (; i < fillCount; i++) {
        buffer->cursor[i] = character;
    }
    buffer->remaining -= fillCount;
    buffer->cursor += len;
}
