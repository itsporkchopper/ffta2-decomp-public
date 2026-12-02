#ifndef FFTA2_SCRIPT_VM_H
#define FFTA2_SCRIPT_VM_H

#include "types.h"
#include "assert_size.h"
#include "script_vm_native.h"

/*
 * The stack script VM (ScriptVm_Run, docs/formats/scriptvm.md): the .sbn
 * program header, the operand and instruction records, and the context.
 *
 * The context is variable-size: a fixed 0x2dc-byte header (ScriptVm) and
 * then the value stack and the globals. ScriptVm_CalcContextSize.c:3
 * returns (globalWordCount + stackWordCapacity) * 4 + 0x2dc;
 * ScriptVm_CallFunction.c:20-21,25 saves and restores exactly 0x2dc bytes
 * and BattleContextRuntime.c:304 clears 0x2dc before rebinding.
 *
 * Fields carry the file:line of a reader or writer (src/main/ unless the
 * path says otherwise); unk_ fields have no reader or writer in the C.
 */

#define SCRIPT_VM_HEADER_SIZE 0x2dc
#define SCRIPT_VM_OPERAND_COUNT 0x40
#define SCRIPT_VM_FUNCTION_TASK_SLOT_COUNT 8 /* ScriptVm_FindFreeFunctionTaskSlot.c:11 */

/* ScriptVmOperand.kind (src/itcm/ScriptVm_DecodeOperand.c:4-41) */
#define SCRIPT_VM_OPERAND_INT 0
#define SCRIPT_VM_OPERAND_FLOAT 1
#define SCRIPT_VM_OPERAND_LOCAL 2
#define SCRIPT_VM_OPERAND_GLOBAL 3
#define SCRIPT_VM_OPERAND_LOCAL_REF 4
#define SCRIPT_VM_OPERAND_GLOBAL_REF 5
#define SCRIPT_VM_OPERAND_INT_ADDRESS 0x36
#define SCRIPT_VM_OPERAND_FLOAT_ADDRESS 0x37

/* One function table record (ScriptVm_CallFunction.c:15-36). */
typedef struct ScriptVmFunctionEntry {
    u16 functionId;                 /* 0x00 ScriptVm_CallFunction.c:17,29 */
    u16 entryBlockIndex;            /* 0x02 code offset = index << 4 (ScriptVm_CallFunction.c:23) */
    u16 greaterChildIndex;          /* 0x04 0xffff = none (ScriptVm_CallFunction.c:30-31) */
    u16 lesserChildIndex;           /* 0x06 0xffff = none (ScriptVm_CallFunction.c:34-35) */
} ScriptVmFunctionEntry;
SYSTEM_DATA_ASSERT_SIZE(ScriptVmFunctionEntry, 0x8);

/* The .sbn program header; the function table follows it. */
typedef struct ScriptVmProgram {
    u16 functionCount;              /* 0x00 ScriptVm_CallFunction.c:12 */
    u16 globalWordCount;            /* 0x02 ScriptVm_GetContextSizeForProgram.c:3 */
    u32 unk_04;                     /* 0x04 not read by the C; the ROM values are the code start (docs/formats/scriptvm.md) */
    u32 unk_08;                     /* 0x08 not read by the C; the ROM values are the file size (docs/formats/scriptvm.md) */
    s32 entryOffset;                /* 0x0c ScriptVm_PrepareEntryCall.c:5 */
    ScriptVmFunctionEntry functions[]; /* 0x10 ScriptVm_CallFunction.c:13 */
} ScriptVmProgram;
SYSTEM_DATA_ASSERT_SIZE(ScriptVmProgram, 0x10);

/*
 * An operand stack entry. Opcodes 0-5 push the first 8 bytes of their
 * instruction as the entry (ScriptVm_Run.c:49-50), so kind is the opcode
 * and byte 1 the instruction length there.
 */
typedef struct ScriptVmOperand {
    s8 kind;                        /* 0x00 SCRIPT_VM_OPERAND_*; read signed: src/itcm/ScriptVm_DecodeOperand.c:4, ScriptVm_ApplyAssignment.c:17 */
    u8 unk_01[3];                   /* 0x01 */
    union {
        s32 value;                  /* 0x04 kinds 0, 1, 0x36, 0x37 (float bits for 1): src/itcm/ScriptVm_DecodeOperand.c:6,9,36,39; written ScriptVm_Run.c:207,212 */
        float floatValue;           /* 0x04 kind 1 written as a float: src/itcm/ScriptOp_Add.c:8, ScriptVm_ApplyModulo.c:11 */
        struct {
            s16 variableIndex;      /* 0x04 kinds 2-5: src/itcm/ScriptVm_DecodeOperand.c:12,15; ScriptVm_ApplyAssignment.c:19-28 */
            s16 variableType;       /* 0x06 1 int, 2 float, 3 int pointer, 4 float pointer: src/itcm/ScriptVm_DecodeOperand.c:13,19; ScriptVm_ApplyAssignment.c:31 */
        };
    };
} ScriptVmOperand;
SYSTEM_DATA_ASSERT_SIZE(ScriptVmOperand, 0x8);

/* A decoded operand value (src/itcm/ScriptVm_ApplyBinaryOp.c:3-12). */
typedef union ScriptVmValue {
    s32 i;
    float f;
} ScriptVmValue;

/* The ScriptOp_* handlers (src/itcm/ScriptVm_ApplyBinaryOp.c:8,12). */
typedef void (*ScriptVmBinaryOpFn)(ScriptVmOperand *result, s32 mode, ScriptVmValue a, ScriptVmValue b);

/*
 * The fixed part of an instruction (ScriptVm_Run.c). Byte 0 is the opcode,
 * byte 1 the length; the switch (0x22) has none (ScriptVm_Run.c:307-310).
 */
typedef struct ScriptVmInstruction {
    s8 opcode;                      /* 0x00 ScriptVm_Run.c:46,307 */
    u8 byteLength;                  /* 0x01 ScriptVm_Run.c:308 */
    s16 immediate;                  /* 0x02 sp count, branch offset, switch case count, native id, store_arg slot: ScriptVm_Run.c:100,113,134,251,269 */
    s16 variableIndex;              /* 0x04 push_local_addr / push_global_addr: ScriptVm_Run.c:272,285 */
    s16 variableType;               /* 0x06 ScriptVm_Run.c:275,288 */
} ScriptVmInstruction;
SYSTEM_DATA_ASSERT_SIZE(ScriptVmInstruction, 0x8);

/* One script function task (ScriptBuiltin_SetFunctionTaskEnabled.c:17-33). */
typedef struct ScriptVmFunctionTask {
    struct ScriptVmFunctionTask *next; /* 0x00 list link (List_Prepend.c, List_FindByKey.c); ScriptVm_RunFunctionTask.c:13, ScriptVm_Destroy.c:12 */
    struct ScriptVmFunctionTask *prev; /* 0x04 list link (List_Prepend.c) */
    s32 useCount;                   /* 0x08 +1 on enable, -1 on disable (ScriptBuiltin_SetFunctionTaskEnabled.c:23,31); 0 = free slot (ScriptVm_FindFreeFunctionTaskSlot.c:8) */
    u32 functionId;                 /* 0x0c list key (List_FindByKey.c:13; ScriptBuiltin_SetFunctionTaskEnabled.c:18,22); called by ScriptVm_RunFunctionTask.c:19 */
    void *task;                     /* 0x10 Task_Create result (ScriptBuiltin_SetFunctionTaskEnabled.c:24); ScriptVm_RunFunctionTask.c:12, ScriptVm_Destroy.c:11 */
} ScriptVmFunctionTask;
SYSTEM_DATA_ASSERT_SIZE(ScriptVmFunctionTask, 0x14);

typedef struct ScriptVm {
    ScriptVmOperand operands[SCRIPT_VM_OPERAND_COUNT]; /* 0x000 ScriptVm_Run.c:50, src/itcm/ScriptVm_PopOperand.c:5; saved/restored by ScriptVm_Run.c:166-185 */
    s16 valueStackTop;              /* 0x200 ScriptVm_Run.c:100, src/itcm/ScriptVm_ReadArguments.c:18, ScriptVm_PushArgumentsV.c:10,36-37 */
    s16 frameBase;                  /* 0x202 ScriptVm_Run.c:103,106; src/itcm/ScriptVm_DecodeOperand.c:12 */
    s32 loopCounter;                /* 0x204 ScriptVm_Run.c:144-165 */
    s32 intResult;                  /* 0x208 ret_int / push_ret_int (ScriptVm_Run.c:207); natives return their value here */
    s32 floatResultBits;            /* 0x20c ret_float / push_ret_float (ScriptVm_Run.c:212) */
    s32 instructionOffset;          /* 0x210 from the program start (ScriptVm_Run.c:43-45); ScriptVm_PrepareEntryCall.c:5, ScriptVm_CallFunction.c:23 */
    s16 savedStackTop;              /* 0x214 ScriptVm_PushArgumentsV.c:14; restored by ScriptVm_CallFunction.c:26,37 */
    s16 operandDepth;               /* 0x216 ScriptVm_Run.c:50, src/itcm/ScriptVm_PopOperand.c:4-5 */
    u16 stackWordCapacity;          /* 0x218 ScriptVm_BindProgram.c:7 */
    s16 waitFrames;                 /* 0x21a ScriptVm_ResumeAfterDelay.c:4-8 */
    ScriptVmNativeHandler nativeCallback; /* 0x21c ScriptVm_BindProgram.c:8-9; called by ScriptVm_Run.c:250-252 */
    ScriptVmFunctionTask *functionTaskList; /* 0x220 ScriptBuiltin_SetFunctionTaskEnabled.c:18,26; ScriptVm_RunFunctionTask.c:9, ScriptVm_Destroy.c:8 */
    ScriptVmFunctionTask functionTaskSlots[SCRIPT_VM_FUNCTION_TASK_SLOT_COUNT]; /* 0x224 ScriptVm_FindFreeFunctionTaskSlot.c:8 */
    ScriptVmProgram *program;       /* 0x2c4 ScriptVm_BindProgram.c:4; ScriptVm_Run.c:43, ScriptVm_Destroy.c:7 */
    s32 *globals;                   /* 0x2c8 storage + stackWordCapacity (ScriptVm_BindProgram.c:6); ScriptVm_ClearGlobals.c:4 */
    s32 *valueStack;                /* 0x2cc storage (ScriptVm_BindProgram.c:5); src/itcm/ScriptVm_ReadArguments.c:17 */
    void *clientContext;            /* 0x2d0 set by the VM's owner (BattleContextRuntime.c:290, BattleScript_LoadRuntimeTask.c:15, BattleCalc_AcquireRuntime.c:18), read by its natives (BattleScript_DispatchActionVisualNative.c:47) */
    void *replacementProgramPath;   /* 0x2d4 ScriptBuiltin_RequestProgramFileReplacement.c:11; opened by BattleContextRuntime.c:300 */
    u8 restrictedMode;              /* 0x2d8 set to 1 only for the unit AI VM (BattleUnitAiRuntime.c:498); builtins that write save or game state or print trap with a write to address 0 when nonzero (ScriptBuiltin_WriteSaveFlag.c:10, ScriptBuiltin_DiscardDebugPrintf.c:9, ScriptBuiltin_DispatchGameDataOperations.c:466, ScriptBuiltin_RequestProgramFileReplacement.c:9) */
    u8 unk_2d9[3];                  /* 0x2d9 */
    s32 storage[];                  /* 0x2dc value stack (stackWordCapacity words), then the globals (ScriptVm_BindProgram.c:3-6) */
} ScriptVm;
SYSTEM_DATA_ASSERT_SIZE(ScriptVm, SCRIPT_VM_HEADER_SIZE);

/*
 * The VM API, with the parameter types of the definitions in
 * src/main/ScriptVm_*.c and src/itcm/ScriptVm_*.c. ScriptVm_DispatchNativeFunction
 * is declared in script_vm_native.h. ScriptVm_RunFunctionTask is not declared
 * here: its parameter is a file-local task view
 * (src/main/ScriptVm_RunFunctionTask.c:2).
 */

/* Context setup and teardown */
s32 ScriptVm_CalcContextSize(s32 globalWordCount, s32 stackWordCapacity);
s32 ScriptVm_GetContextSizeForProgram(ScriptVmProgram *program, s32 stackWordCapacity);
ScriptVm *ScriptVm_Create(ScriptVmProgram *program, s32 stackWordCapacity, ScriptVmNativeHandler nativeCallback);
void ScriptVm_BindProgram(ScriptVm *vm, ScriptVmProgram *program, u32 stackWordCapacity, ScriptVmNativeHandler nativeCallback);
void ScriptVm_ClearGlobals(ScriptVm *vm, s32 wordCount);
ScriptVmProgram *ScriptVm_Destroy(ScriptVm *vm);
ScriptVmFunctionTask *ScriptVm_FindFreeFunctionTaskSlot(ScriptVm *vm);

/* Calls into the program */
void ScriptVm_PushArgumentsV(ScriptVm *vm, const char *fmt, char **argumentCursor);
void ScriptVm_PushArguments(ScriptVm *vm, const char *fmt, ...);
void ScriptVm_PrepareEntryCall(ScriptVm *vm, const char *fmt, ...);
s32 ScriptVm_CallFunction(ScriptVm *scriptVm, u32 functionId, s32 preserveFrame);
s32 ScriptVm_Run(ScriptVm *vm);
s32 ScriptVm_ResumeAfterDelay(ScriptVm *vm);

/* Natives: the builtin table and reading a native's arguments */
s32 ScriptVm_DispatchBuiltin(void *vm, u32 functionId);
void ScriptVm_ReadArguments(ScriptVm *vm, const char *fmt, ...);

/* Operand stack and operators (src/itcm/) */
void ScriptVm_PopOperand(ScriptVmOperand *operand, ScriptVm *vm);
s32 ScriptVm_DecodeOperand(ScriptVm *vm, s32 *out, ScriptVmOperand *operand);
void ScriptVm_ApplyBinaryOp(ScriptVm *vm, ScriptVmOperand *in0, ScriptVmOperand *in1, ScriptVmBinaryOpFn operation);
void ScriptVm_ApplyLogicalNot(u8 **unused, ScriptVmOperand *operand, ScriptVm *vm);
void ScriptVm_ApplyAssignment(u8 **unused, ScriptVmOperand *destinationOperand, ScriptVmOperand *sourceOperand, ScriptVm *vm);
void ScriptVm_ApplyModulo(ScriptVmOperand *resultOperand, int mode, ScriptVmValue a, ScriptVmValue b);
void ScriptVm_ApplyPower(ScriptVmOperand *resultOperand, int mode, volatile ScriptVmValue a, volatile ScriptVmValue b);

#endif
