# Expanded statements, instruction creation and temporary reservations

Within the modeled scalar unary/binary plans, result reservations precede
recursive child emission. Instruction creation order can therefore differ from
temporary-number order. Later backend passes can remove a reserved result entirely: counting
instructions at the first schedule cannot recover every reservation.

This reference concerns original mwccarm 2.0/sp1p5, SHA-1
`6153c610734690650e563e03c5bbf45c9a060ee6`. Readable compiler reconstruction,
observers and raw proof remain in the private compiler repository. The tables
describe expanded FNode/ENode input, rather than arbitrary C source. ENode and
the earlier IROLinear representation have different layouts.

## Statement dispatch

The statement driver `0x5002d0` walks FNode records in list order. Expression
evaluation uses `0x4ffcf0` and the ENode table below. Statement kind `0x0e`
deliberately falls through to the kind `0x0d` action.

| FNode kind, hex | Native action | Input needed |
|---|---|---|
|01|No emission|Statement kind|
|02|`4ffd10` label action|Target|
|03|Count check/split `4ffc90`, then `4ffd50`|Weight and target|
|04|Count check/split, then expression `4ffcf0`|Expanded expression|
|05|Count check/split, then `5000d0`|Expression and target|
|06 / 07|Count check/split, then conditional `4ffd80` with argument 1 / 0|Expression and target|
|08|Count check/split, then return `500140`|Expression, return label, final-statement test and ABI state|
|0c|`500240`|Expression operand|
|0d|`500270`|Expression operand|
|0e|`5002a0`, then `500270`|Expression operand|
|10|Count check/split, then `526270`|Statement and target state|
|Other byte values|Assertion path|Unsupported statement kind|

The weight is FNode unsigned-16 `+8`, not a source line. `4ffc90` reads the
linked-PCode count at Block `+0x28`; it does not add the weight to that count.
Location state is installed separately at CALL `5002f4`, using the embedded
record address `FNode + 0x16`. See [counting and statement hooks](mwccarm-codegen-counting.md)
for exact lowering intervals and source-position limits.

Labels and ABI setup can create instructions without an ENode invocation.
Their creation records retain that distinction. Conditional branches and
returns have their own recursive expression and ABI behavior; they cannot be
represented by an expression-handler table alone.

## Initialized expression dispatch

Initializer `0x4f7730` assigns all 117 slots to assertion handler `0x4f6260`,
then applies 31 overrides with 26 distinct handlers. The following groups
account for every override; all other slots in `00..74` retain the default.
These are inventory entries. Most handlers remain delegates in the bounded
executable model.

| ENode opcode(s), hex | Handler | Established family or selection boundary |
|---|---|---|
|04|4f6440|Load/address|
|05|4f6c40|Scalar unary `537770` or paired `5377b0`, selected by width|
|06|4f6c90|Scalar unary `537770` or paired `5377b0`, selected by width|
|09 / 5c|4f6ed0|Scalar/paired arithmetic and target-feature gates|
|0b / 6e|4f70b0|Scalar operation alternatives selected by unsigned-type test|
|0c / 70|4f7130|Signedness selects scalar operation alternatives|
|0f|4f6ce0|Scalar/paired arithmetic, followed by narrow-result handling|
|10|4f6e30|Scalar/paired arithmetic, followed by narrow-result handling|
|11 / 5d|4f7300|Reserve before children; immediate/register alternatives|
|12 / 5e|4f74a0|Reserve before children; signedness/width alternatives|
|19|4f71b0|Scalar/paired binary|
|1a|4f7290|Scalar/paired binary|
|1b|4f7220|Scalar/paired binary|
|1e|4f6790|Register assignment or address/store/aggregate path|
|32|4f6a70|Conversion, including reuse and extension/truncation|
|34|4f6270|Integer constant|
|35|4f6340|Floating constant|
|38|4f7700|Call dispatch through target/ABI helpers|
|3a|4f6400|Object/reference|
|56|4f6670|Assignment form whose left opcode is 6b|
|57|4f6e10|Binary helper family `4f6d60`|
|58|4f6eb0|Binary helper family `4f6d60`|
|59|4f7200|Binary helper family `4f6d60`|
|5a|4f7270|Binary helper family `4f6d60`|
|5b|4f72e0|Binary helper family `4f6d60`|
|6b|4f65d0|Address; eligible named Object can supply a register|

The observer reads all actual bindings before installing wrappers. Every
binding agrees with the independently decoded initializer in all 14 fixtures.
Only 11 ENode opcodes are reached dynamically; the complete inventory does not
imply complete runtime or semantic coverage.

## Source operands and traversal are different contracts

There is no universal C-right-first rule for `+`, `*`, `&`, `|` or `^`.
The ordinary non-folded scalar construction paths for all five call frontend
canonicalizer `0x4e3700`. It first keeps an integer constant on the right,
or swaps a left integer constant rightward. Floating constants have separate
priority rules. Otherwise, for result type kind at most two, it swaps the
children only when the left child's unsigned cost byte exceeds the right's.
Equal costs preserve the stored child order. This canonicalization itself
has no optimizer pragma gate; conversions and other construction branches
remain separate contracts.

Frontend prelinearization `0x546720` and linearization `0x546fd0` visit the
higher-cost child first and break equal costs to the right for these ordinary
binary forms. Visit order does not reverse stored operand identities:
the left ENode becomes the left IRO operand, and the right remains right.
Right-first traversal sets an IRO order flag. Assignment and comma have
separate rules.

Later optimizer passes can genuinely swap or replace children. For example,
constant folding `0x5769a0` swaps a left integer constant with a nonconstant
right operand when the runtime commutation table permits it; algebraic
transformations also use swap helper `0x560c20`. Propagation can materialize
or move subexpressions into statements. Delinearization `0x547fa0` preserves
the then-current left/right correspondence; the earlier right-first traversal
flag is not a universal child-swap instruction. Further expansion still
precedes the helper's measured input.

Consequently, predict anonymous codegen reservations from the final expanded
ENode and helper arguments. The parent reserves first; immediate selection
and recursive child order follow the helper contract below. Source spelling
alone does not establish that input or the preceding reservation stream.
The observed `func_02034164` recipe using a new variable and separate
accumulation remains useful evidence, but its historical variants lack phase
traces identifying the exact responsible rewrite. No such attribution is
claimed here.

## What is predicted

The executable C and independent Python models cover three helper contracts:

| Helper | Prediction from entry state | Remaining inputs/delegates |
|---|---|---|
|537770 unary|One result reservation before the child; child identity/order and selected opcode|Caller-supplied opcode; child emission/result|
|537830 binary|One result reservation before children; immediate-right priority, then supported immediate-left, otherwise left then right; selected opcode|Caller-supplied opcode alternatives; child emission/results|
|537630 narrow conversion|Signed/unsigned byte/halfword extension, result reservation and direct source/output registers; width-four reuse contract|Canonical type facts, char mode and incoming source register; earlier value production|

The binary helper's immediate test is syntactic: the child has ENode opcode
`0x34` and the corresponding supplied immediate opcode is not sentinel `0x64`.
It does not decide ARM rotated-immediate encodability; later instruction
selection does that. Width-four conversion reuse has offline contract coverage
but no positive native hit in this matrix.

Predictions use entry snapshots before comparing outcomes. Child return values
are neither predicted nor used to manufacture a complete operand prediction.
Full instruction operands, delegated handler results and first-schedule lists
are measured observations.

In `(a+b)*(c+d)`, the parent reserves v20 before the additions reserve v21 and
v22. Initial abstract instruction creation is add, add, multiply. No operand
in the measured first-driver schedule lists references v20. The unused
reservation remains a real event even though the later list does not expose it.

## Boundaries and evidence

Statement emission, ARM expansion and scheduler input are separate stages.
ARM expansion `0x511080` walks blocks backward and dispatches abstract
instructions through `0x50fcc0`; it can create instructions and reserve more
temporaries. Creation provenance identifies the active invocation and expansion
input. It does not establish unchanged semantic ownership through subsequent
CSE, coalescing or other transformations that combine several inputs.

The frozen matrix contains 12 fixed scalar fixtures and two predeclared
controls. All 14 original/observer pairs have identical complete ELF objects
at identical paths under explicit PC53, with observed CW `0x027f`. It records
223 nested invocations, 279 whole-process creations, 94 ARM expansion frames
and 43 anonymous reservation IDs. Of those creations, 248 precede the first
scheduler-driver entry.

The bounded models agree on 26 native helper plans: 18 binary, seven narrow
conversion and one unary. Four offline tests include poisoning future/result
fields to verify that predictions depend on entry inputs. List replay through
first-driver entry has zero membership gaps; all instructions in the 16 actual
first-driver scheduled-block inputs have creation identities. Two fixtures call
the driver without scheduling a block in that first invocation.

This establishes the listed helper plans and observed provenance. Complete
source normalization, all handler semantics, paired/floating/aggregate/call
emission, other target modes and the transformations producing complete
first-schedule lists remain outside this model.
