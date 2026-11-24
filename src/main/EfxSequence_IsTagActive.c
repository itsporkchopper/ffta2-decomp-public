#include "types.h"
typedef struct { u8 pad[0xd]; u8 tag; } C;
extern s32 EfxNode_HasSequenceTag(s32);
s32 EfxSequence_IsTagActive(C **commands, s32 tag) {
    s32 i;
    if (commands == 0) return 0;
    i = 0;
    goto cond;
body:
    { C *command = commands[i]; if (command != 0 && command->tag == tag) return 1; }
    i++;
cond:
    if (i < 0x18) goto body;
    return EfxNode_HasSequenceTag(tag);
}
