# vmapi: the ScriptVm_* API declared once in include/script_vm.h

Owner: agent vmapi, worktree ffta2-decomp-worktrees.noindex/vmapi, branch
agent/vmapi. Task: prototypes for every ScriptVm_* definition in
include/script_vm.h; candidate files (build/claude-vmapi-candidates.txt,
313) drop their own ScriptVm_* externs. All released to vmapi (now and\nlater lists, ScriptVm_ReadArguments.c).

Header: 22 prototypes; ScriptVm_DispatchNativeFunction stays in
script_vm_native.h; ScriptVm_RunFunctionTask undeclared (file-local
ScriptVmTaskView parameter). Definition changes (claude's calls):
ReadArguments takes const char *fmt; ApplyLogicalNot/ApplyAssignment take
u8 **unused (ScriptVm_Run passes &instruction; s32 broke Run's match);
ApplyBinaryOp/ApplyLogicalNot cast (s32 *) for DecodeOperand. Native
callbacks passed to ScriptVmNativeHandler parameters: local extern equal to
the definition, cast at the call. File-local VM locals/fields retyped to
ScriptVm * where they MATCH; program addresses and s32 VM handles with a -1
sentinel (EventScriptArchiveResources.c) left as integers.

Done: all 313 candidates + ScriptVm_ReadArguments.c; no ScriptVm_*
declaration left in src/ except ScriptVm_RunFunctionTask's. The 5 dispatchers
take void *vmContext (local keeps the old name; BattleCalc_DispatchNative's
is vm); their externs follow. All 379 includers compile, 581 functions of
includers and edited files MATCH. Stale ScriptVm_Run cites fixed
(scriptvm.md opcode table was 23 lines off; script_vm.h; scriptvm.py).

State: finished; waiting for claude to land the tip.

Tools (build/vmapi/, gitignored): checkfiles.sh FILE... (MATCH every
function), errs.py (compile errors), strip.py SRC OUT (drop ScriptVm_*
declarations, add the include), warn.py (implicit conversions on
ScriptVm_* calls, -w on), sub.py, bisect.sh, score1.sh.
