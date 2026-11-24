# VM/EventScript scoped identifier patch

Prepared against the frozen naming worktree, resolved as `/Users/jocole/misc-repos/ffta2-decomp-worktrees.noindex/naming`. Apply `vm_locals_01.patch` before the 60 globals in `vm_extra_01_out.tsv`: function filenames and global references deliberately retain their current old IDs.

25 functions reviewed; 24 changed, one reviewed no-op. The patch renames 180 declaration bindings and 884 complete identifier tokens. It changes no other source bytes. The manifest includes the no-op file and gives base/proposed SHA256 for every reviewed file. Proposed source snapshots under `vm_locals_01_proposed/` make the exact proposed files inspectable without applying the patch.

## Artifacts

- `vm_locals_01.patch`: unified patch for the frozen old-ID files.
- `vm_locals_01_map.tsv`: function symbol, declaration scope, old/new identifiers, concrete evidence. Two block-local `len` declarations have separate line scopes. Nested operand fields remain attached to their own record declarations.
- `vm_locals_01_manifest.json` and `vm_locals_01_hashes.tsv`: all 25 source paths, status, base/proposed hashes, binding/token counts.
- `vm_locals_01_token_audit.json`: per-token edits with declaration identity, Clang parsing and binding checks, and lexical checks.
- `vm_locals_01_generate.py`: reproducible output-only generator; it reads the frozen worktree and writes only these build artifacts. It refuses missing selections, token/binding changes, type changes or base snapshot drift.

The semantic investigation is recorded in `vm_extra_01_evidence.md`. This patch uses those actual interpreter, callback, scheduler and ROM-table traces; it does not infer a domain from neighboring addresses.

## Scope boundaries and typed VM evidence

The typed ScriptVm and packed EventScript are separate contexts. Only the former gets `operands`, `valueStack`, frame-base, integer/float result or global-word names. Only the latter gets event state, thread ID, packed code base and task completion names. No BattleCalc owner fields or unrelated instances of short names are edited.

Typed context field meanings are fixed by `0203aab4` and `0203a788`, not merely their offsets:

| Offset | Proposed field | Direct operation establishing meaning |
| --- | --- | --- |
| 0 | operands | 64 eight-byte typed operands, pushed and popped by expression operations |
| 0x200 | valueStackTop | Separate word-stack cursor used by arguments, calls and return sentinel |
| 0x202 | frameBase | Captures/restores word-stack frame and bases local variable references |
| 0x204 | loopCounter | Decoded loop count, decremented and tested by loop branch |
| 0x208 | intResult | Integer conversion/return register and integer native results |
| 0x20c | floatResultBits | Float conversion register and float native results |
| 0x210 | instructionOffset | Added to program base, altered by branches/calls and instruction lengths |
| 0x214 | savedStackTop | Saved before native arguments, restored after named function execution |
| 0x216 | operandDepth | Index/depth of the eight-byte operand records |
| 0x218 | stackWordCapacity | Bind count locating globals after appended value-stack words |
| 0x21a | waitFrames | Yield builtin writes count, resume helper decrements it |
| 0x21c | nativeCallback | Interpreter invokes `(vm,nativeFunctionId)`; bind supplies default dispatcher |
| 0x2c4 | program | Bytecode/header base used by entry and function lookup |
| 0x2c8 | globals | Appended global-word array indexed by decoded global operands |
| 0x2cc | valueStack | Appended runtime words for arguments/local slots/return state |
| 0x2dc | storage | Start of appended allocation, stack first then globals |

The interpreter's operand record gets `kind` and `value`. Its bytecode header gets `opcode` and `byteLength`; overloaded `h2`, `h4`, `h6` remain untouched. The assignment helper's nested union `payload` contains either raw `value` or `variable.index/mode`, as demonstrated by direct/reference local/global writes and numeric conversion. Its existing `mode` is retained.

Function lookup nodes are supported individually: `functionId`, `entryBlockIndex` (shifted left four to obtain byte offset), `greaterChildIndex` and `lesserChildIndex`. `preserveFrame`/`savedFrame` refer only to the fixed 0x2dc context copy; appended stack/global storage is not copied or represented as transactional memory.

Native table records have `functionId` and `callback`; result locals are `status`. Ordinary interpreter `r` is retained because it alternates among decoder kind, native status and raw address. Interpreter result `decodedValue` and `resultOperand`, switch locals, temporary operand byte count and instruction lengths follow their concrete operations. Both separately scoped instruction-length locals are changed independently. The `BIN` macro's `A`, `B`, `o` references are renamed through their declaration links at macro spelling positions, preserving macro parameter `f` and every expansion's binding.

## Packed EventScript/task evidence

`02099128` creates a scheduler task with its supplied entry point/task ID and allocates a separate context. Task header+8 is the context pointer; context+0 is optional parent completion context; context+4 is its owning task. The parent completion context's +8 is the child task and +0xc is `childFinished`: create clears it, independently read completion helper `020991a8` sets it to one. These are local typedef views, not edits to a shared public task layout.

`020991d4` resolves script table offsets to a packed code address and initializes context+0xd `state`, +0xe `threadId`, +0x10 `instructionOffset`, +0x14 `codeBase`. Actual command dispatcher `0209c888` reads the code at base+offset and scheduler `020992b4` consumes state. `0209922c` creates a registered thread sharing its parent's code base at parent offset plus the given relative displacement. `0209137c` and `02091458` scan the same twelve task slots; the task context stores the logical thread ID. Thus manager `threads`, task `context` and logical `threadId` are distinct from scheduler `taskId` and array `slotIndex`.

Unknown task header fields remain `f0/f4`. `CB.f0/f4`, allocator-policy temporaries `fl/m`, manager's unused `f0` and padding remain unchanged. The free-slot routine still returns at the first free slot; its name and this patch do not assert a complete duplicate-ID scan after gaps.

## Reviewed functions

| Original symbol | Reviewed role | Outcome |
| --- | --- | --- |
| func_0203a750 | Fixed context plus global/stack word allocation size | rename count parameters |
| func_0203a760 | Program global count plus requested stack capacity | rename header/count bindings |
| func_0203a770 | Clear VM global words | rename VM/global/count bindings |
| func_0203a788 | Bind program/storage/capacity/native callback | rename established fields and arguments |
| func_0203a7b8 | Allocate and clear bound VM | rename program/capacity/callback/context locals |
| func_0203a800 | Kill linked function tasks and free VM | rename task record and saved program pointer |
| func_0203a838 | Parse and reverse-push typed native arguments | rename argument storage/cursor/count/kind locals |
| func_0203a97c | Prepare entry call | rename VM/program/offset/varargs cursor |
| func_0203a9c4 | Locate and execute named bytecode function | rename lookup-node fields and preservation buffer |
| func_0203aab4 | Typed interpreter | rename proven stack/result/program/instruction bindings |
| func_01ff90f4 | Assignment and numeric conversion | rename operand payload and source/destination bindings |
| func_01ff9218 | Read typed stack arguments to output pointers | rename stack/cursor/output bindings |
| func_0203b6cc | Countdown and resume VM | rename wait counter and VM |
| func_0203c094 | Search/invoke native function table | rename table-entry/ID/callback/status bindings |
| func_0203c0d8 | Dispatch default builtin table | rename VM/function ID/status |
| func_0203b810 | Integer absolute-value builtin | rename integer input/result |
| func_0203b844 | Float square-root builtin | rename input/result float bits |
| func_0203b878 | Yield for frame count | rename frame argument/wait counter |
| func_0203b968 | Pad getter native requests | rename function ID/integer result |
| func_02099128 | Create task with derived event context | rename proven task/parent/completion fields |
| func_020991d4 | Create primary event script | rename script lookup and scheduler context |
| func_0209922c | Fork registered event thread | rename relative target/ID/task/slot bindings |
| func_0209137c | Find event thread slot | rename logical ID, slot array and task context |
| func_02091458 | Test registered event thread | rename logical ID and thread manager/task bindings |
| func_0209d284 | Return plain termination status 0x2f | reviewed no-op: unused o/p parameters retained |

Conventional indices `i/j/k`, existing useful `fmt`, labels, all padding, types, typedef names, declarations/order, constants, operators, casts, expressions, control flow, function/global symbols and strings remain unchanged. The unused local `v` in `01ff9218`, unused context typedef fields in `0203a9c4`, and no-op handler arguments remain deliberately anonymous rather than assigned speculative roles.

## Verification and limits

All 25 original files and proposed strings pass Clang ARMv5TE syntax/AST inspection; no object generation or repository build was run. Edits come only from selected ParmVarDecl/VarDecl/FieldDecl declaration IDs and their DeclRefExpr/MemberExpr links. Member selections include typedef ownership, so `P.f0`, `S.f0` and `CB.f0` cannot be mixed. Macro references use spelling locations and deduplicate repeated expansions.

For every file, a separate lexical scan verifies equal token count and permits differences only in the complete identifier tokens explicitly selected by AST. Exact reversal of those edits reproduces the entire base file byte for byte, including whitespace/comments. All literals, layout dimensions, punctuation and executable operators therefore remain identical. Original and proposed AST declaration types and source order agree after identifier-length position translation; only diagnostic source locations of unnamed types are canonicalized. The complete source-reference multiset retains the same referenced declaration positions after translation, proving no member/variable capture or scope drift, including unchanged references. This is stronger than matching old spellings with a regular expression.

All base and proposed hashes were rechecked after artifact generation and after the read-only patch dry run. `/usr/bin/patch --dry-run --batch -p1` succeeded on all 24 changed files with no offsets or rejected hunks. The binding audit covered 1,081 reference occurrences and the lexical audit covered 8,641 tokens including whitespace. No source changes were applied. The integrator still owns application, matching compiler checks and the ROM SHA1 gate; these syntax/binding checks do not claim a production MATCH.
