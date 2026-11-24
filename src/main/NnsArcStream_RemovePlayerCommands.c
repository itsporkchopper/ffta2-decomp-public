#include "types.h"

typedef struct S {
    u8 pad0[0xe8];
    u8 sub[0x28];
    s32 f0 : 1;
    s32 f1 : 1;
    s32 f2 : 1;
    s32 f3 : 1;
    s32 w114;
    s32 w118;
    u32 w11c;
    s32 w120;
    u8 pad124[0x28];
    s32 *p14c;
    u32 w150;
    s32 w154;
    s32 w158;
    s32 w15c;
    u8 pad160[8];
    void (*fn168)(struct S *);
    u32 w16c;
    void (*fn170)(struct S *);
} S;


extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 a);
extern u32 *NNS_FndGetNextListObject(void *a, u32 *b);
extern void NNS_FndRemoveListObject(void *a, u32 *b);
extern void NnsArcStream_ReleaseCommand(u32 *a);

void NnsArcStream_RemovePlayerCommands(void *a, u32 b)
{
    u32 r4 = OS_DisableInterrupts();
    u32 *r5;
    u32 *r6;
    for (r5 = NNS_FndGetNextListObject(a, 0); r5 != 0; r5 = r6) {
        r6 = NNS_FndGetNextListObject(a, r5);
        if (r5[2] == b) {
            NNS_FndRemoveListObject(a, r5);
            NnsArcStream_ReleaseCommand(r5);
        }
    }
    OS_RestoreInterrupts(r4);
}
