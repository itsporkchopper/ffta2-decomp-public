#include "types.h"

typedef struct { u32 a; u32 b; } Entry;
typedef struct {
    Entry stack[0x40];
    u8 pad[0x16];
    s16 sp;
} Ctx;

void ScriptVm_PopOperand(Entry *out, Ctx *c) {
    c->sp--;
    *out = c->stack[c->sp];
}
