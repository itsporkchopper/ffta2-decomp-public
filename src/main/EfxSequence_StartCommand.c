#include "types.h"

typedef struct { u8 pad0[4]; s16 serial; u8 pad6[7]; u8 tag, f0e, f0f; } C;
typedef struct { C *commands[0x18]; u8 pad[0xe]; s8 serial; } L;
extern L *gEfxCurrentSequenceContext;
extern C *Mem_AllocTailByCategory(s32, s32);
extern void EfxCommand_Init(C *, s32, s32, s32);
extern s32 EfxCommand_StartPlayback(C *, s32);
extern void EfxCommand_NoopCleanup(C *);
extern void Mem_FreeAny(C *);

s32 EfxSequence_StartCommand(L *sequence, s32 descriptor, u8 tag, u8 c, u8 d) {
    s32 i;
    gEfxCurrentSequenceContext = sequence;
    if (descriptor == 0) return 0;
    i = 0;
    goto cond;
body:
    if (sequence->commands[i] == 0) {
        sequence->commands[i] = Mem_AllocTailByCategory(0x10, 0);
        EfxCommand_Init(sequence->commands[i], descriptor, sequence->serial, -1);
        sequence->commands[i]->tag = tag;
        sequence->commands[i]->f0e = c;
        sequence->commands[i]->f0f = d;
        if (EfxCommand_StartPlayback(sequence->commands[i], i) == 0) {
            if (sequence->commands[i] != 0) {
                EfxCommand_NoopCleanup(sequence->commands[i]);
                Mem_FreeAny(sequence->commands[i]);
                sequence->commands[i] = 0;
            }
            sequence->serial++;
            return 0;
        }
        goto done;
    }
    i++;
cond:
    if (i < 0x18) goto body;
done:
    sequence->serial++;
    return sequence->commands[i]->serial;
}
