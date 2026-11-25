#include "types.h"

typedef struct { u8 pad[0x804]; u8 a; u8 pad2[2]; u8 b; } S92cc;

BOOL GraphicsTransferQueue_IsFull(S92cc *s) {
    return s->b == s->a;
}
