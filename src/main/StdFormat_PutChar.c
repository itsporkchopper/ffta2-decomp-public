#include "types.h"

typedef struct Buf {
    u32 remaining;
    u8 *cursor;
} Buf;

void StdFormat_PutChar(Buf *buffer, u8 character)
{
    if (buffer->remaining != 0) {
        *buffer->cursor = character;
        buffer->remaining--;
    }
    buffer->cursor++;
}
