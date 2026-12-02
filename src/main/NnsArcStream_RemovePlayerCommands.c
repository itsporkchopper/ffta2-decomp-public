#include "types.h"

typedef struct NnsArcStreamPlayerView {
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
    void (*fn168)(struct NnsArcStreamPlayerView *);
    u32 w16c;
    void (*fn170)(struct NnsArcStreamPlayerView *);
} NnsArcStreamPlayerView;


extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 a);
extern u32 *NNS_FndGetNextListObject(void *list, u32 *obj);
extern void NNS_FndRemoveListObject(void *list, u32 *obj);
extern void NnsArcStream_ReleaseCommand(u32 *a);

void NnsArcStream_RemovePlayerCommands(void *commandList, u32 player)
{
    u32 interruptState = OS_DisableInterrupts();
    u32 *command;
    u32 *nextCommand;
    for (command = NNS_FndGetNextListObject(commandList, 0); command != 0; command = nextCommand) {
        nextCommand = NNS_FndGetNextListObject(commandList, command);
        if (command[2] == player) {
            NNS_FndRemoveListObject(commandList, command);
            NnsArcStream_ReleaseCommand(command);
        }
    }
    OS_RestoreInterrupts(interruptState);
}
