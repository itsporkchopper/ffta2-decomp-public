#include "event_script_context.h"
extern void Battle_SetActorPaletteTintMode(u32 paletteTintMode);
extern void EventPath_Concatenate(u8 destinationIndex, u8 firstSourceIndex, u8 secondSourceIndex);
#pragma opt_common_subs off
s32 EventScript_OpConcatenatePathsAndQueueUnitMove(EventScriptContext *opcodeContext, u8 *command) {
    s8 lastPathIndex;
    s32 destinationPathIndex;
    s8 t;
    s8 sourcePathIndex;
    s8 movePathIndex;
    s32 movingUnit;
    u8 lastPathField;
    u8 firstPathField;
    u32 t2;
    lastPathField = (command[3] >> 4) & 0xf;
    firstPathField = command[3] & 0xf;
    t2 = command[4] & 0x1f;
    t = t2;
    sourcePathIndex = firstPathField;
    lastPathIndex = lastPathField;
    movePathIndex = 0x10;
    if (sourcePathIndex == lastPathIndex) movePathIndex = sourcePathIndex;
    Battle_SetActorPaletteTintMode(1);
    if (sourcePathIndex < lastPathIndex) {
        EventPath_Concatenate(movePathIndex, sourcePathIndex, (s8)(sourcePathIndex + 1));
        sourcePathIndex += 2;
        destinationPathIndex = movePathIndex;
        goto c1;
    b1:
        EventPath_Concatenate(destinationPathIndex, destinationPathIndex, sourcePathIndex);
        sourcePathIndex++;
    c1:
        if (sourcePathIndex <= lastPathIndex) goto b1;
    } else if (sourcePathIndex > lastPathIndex) {
        EventPath_Concatenate(movePathIndex, sourcePathIndex, (s8)(sourcePathIndex - 1));
        sourcePathIndex -= 2;
        destinationPathIndex = movePathIndex;
        goto c2;
    b2:
        EventPath_Concatenate(destinationPathIndex, destinationPathIndex, sourcePathIndex);
        sourcePathIndex--;
    c2:
        if (sourcePathIndex >= lastPathIndex) goto b2;
    }
    { s32 removeFlaggedTilePoints, e; removeFlaggedTilePoints = ((command[4] >> 6) & 1) ? 1 : 0; e = ((command[4] >> 5) & 1) ? 1 : 0; movingUnit = EventScript_QueueUnitMoveFromPath(&opcodeContext->pathPoints, command[2], (u8)movePathIndex, t, e, 0, removeFlaggedTilePoints); }
    if (movingUnit == 0) return 0x10;
    opcodeContext->waitValue = movingUnit;
    return 0x1d;
}
