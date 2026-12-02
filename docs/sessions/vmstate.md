# vmstate: shared ScriptVm context type

Owner: agent vmstate, worktree ffta2-decomp-worktrees.noindex/vmstate,
branch agent/vmstate. Task: one shared type for the script VM context in
include/script_vm.h, used by the files in build/claude-vmstate-candidates.txt
(main checkout; ScriptBuiltin_QueryTextPanelOrMapCursorTouchState.c skipped,
in flight elsewhere).

Header: ScriptVm 0x2dc fixed header + `s32 storage[]` (value stack, then
globals); size from ScriptVm_CalcContextSize.c:3 and the 0x2dc copies in
ScriptVm_CallFunction.c. Also ScriptVmProgram 0x10 (+ functions[]),
ScriptVmFunctionEntry 8, ScriptVmOperand 8, ScriptVmInstruction 8,
ScriptVmFunctionTask 0x14 (8 slots at 0x224), ScriptVmValue,
ScriptVmBinaryOpFn.

State: phase 1 (header only) committed; trials of BindProgram, Run,
DecodeOperand, PopOperand, ApplyAssignment, CallFunction, ScriptOp_Add and
Battle_RunScriptTask with the header all MATCH (build/vmstate/trial/).
Waiting for claude's go-ahead before src edits.

Baseline: 76/76 functions of the 63 scope files MATCH; 56 of them hold a
local VM view (build/vmstate/vmviews.py; views-before-scope.txt).

Tools (build/vmstate/, gitignored): checkfiles.sh (MATCH every function of
files), funcs.py, vmviews.py (VM view counter), showcites.py, snap/
(scriptvm.py check/natives/args before edits).
