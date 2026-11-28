#ifndef FFTA2_EVENT_SCRIPT_OPCODE_H
#define FFTA2_EVENT_SCRIPT_OPCODE_H

#include "types.h"

typedef struct EventScriptContext EventScriptContext;
typedef s32 EventScriptOpcodeFunction(EventScriptContext *, u8 *);
typedef EventScriptOpcodeFunction *EventScriptOpcodeHandler;

typedef struct {
    u32 byteLength;
    EventScriptOpcodeHandler handler;
} EventScriptOpcode;

// The handler symbol starts four bytes into the opcode table.
typedef struct {
    EventScriptOpcodeHandler handler;
    u32 nextByteLength;
} EventScriptOpcodeHandlerSlot;

extern const EventScriptOpcode gEventScriptOpcodeTable[];
extern const EventScriptOpcodeHandlerSlot gEventScriptOpcodeHandlers[];

s32 EventScript_RunUntilYield(EventScriptContext *context);
s32 EventScript_MeasureCommandBlock(u8 *firstCommand, EventScriptOpcodeHandler terminatingHandler);

#endif
