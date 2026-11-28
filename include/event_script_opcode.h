#ifndef FFTA2_EVENT_SCRIPT_OPCODE_H
#define FFTA2_EVENT_SCRIPT_OPCODE_H

#include "types.h"

typedef struct EventScriptContext EventScriptContext;
typedef s32 (*EventScriptOpcodeHandler)(EventScriptContext *, u8 *);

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

#endif
