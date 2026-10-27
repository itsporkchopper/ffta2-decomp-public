# ARM common subexpressions

`IRO_CommonSubs` is0x579fa0 in original sp1p5, SHA-1
`6153c610734690650e563e03c5bbf45c9a060ee6`. The driver gates it with option
byte0x63d6e1. The `opt_common_subs off` control has neither preparation nor
core-pass events. All seven enabled controls invoke it twice; that count is
observed here, not a universal pipeline guarantee.

## Selection, grouping and availability

Preparation0x579430 and discovery0x567090 consider eligible referenced trees,
with target callbacks and tree flag guards; filter0x579f70 removes not-subable
records unless their exception byte permits them. The actual observed ARM
target callback is0x472260, wrapping0x51e910; the initial PE pointer alone
does not describe runtime eligibility.

Grouping0x5795f0 walks selected expressions in program order, comparing each
against group heads with0x519a40/0x519710. It assigns the first matching group
and prepends the occurrence. The bounded model independently compares the
captured ordinary integer/pointer trees; it does not consume observed group
IDs or comparator answers. Other expression/type/effect forms require more
work. Full original equality includes qualifier/type checks and guarded
commutation/association; the private note states the supported subset.

Kill helper0x5677f0 maps assignments and effects to expression-group kills.
Direct variable assignments kill groups whose dependency sets contain that
variable; indirect stores and calls also use pointer-analysis information or
conservative fallbacks. The executable model accepts these original per-linear
kill sets as an explicit input contract, rather than inventing C alias rules.

Availability0x5796d0 builds GEN in instruction order, adding the current group
then subtracting its kills, and accumulates block KILL. It solves:

```
IN  = intersection of predecessor OUT sets
OUT = (IN - KILL) union GEN
```

The first block's IN is forced empty. Reuse across a join therefore requires
availability from every predecessor. Original vector allocation includes
padding bits; the model predicts and checks those bits too.

## Providers and rewrites

Local marking0x579a40 distinguishes local repeats, previously killed
computations and first occurrences. Kills clear availability but retain the
block's seen-group set. For an entry-available first occurrence, predecessor
walk0x579d20/0x579c00 gathers providers in original traversal order.
Temporary unification0x579e00 brings their Object pointers into common classes.

Rewrite0x579ed0 saves expressions carrying a temporary, and replaces redundant
occurrences with a provider's temporary reference. Its constructors/NOP helpers
remain explicit source contracts. The model predicts save/replacement order
and temporary equivalence classes; it does not predict absolute addresses,
names, every interim allocation or every byte of the replacement tree.

| Frozen control | Observed CSE actions |
| --- | --- |
| Repeated arithmetic | One save, one replacement |
| Both predecessors compute expression | Two saves into one temporary class, join replacement |
| One predecessor lacks expression | No rewrite |
| Operand changes between repeats | No rewrite |
| Indirect-store cases, including distinct source fields | Conservative group kill; no rewrite in these controls |
| Volatile load | No selected expressions |
| `opt_common_subs off` | No preparation/core call |

These are IR observations of this pass. Later compiler passes may change the
final machine-code shape further.

## Evidence and boundaries

Eight fresh parent compilations are complete ELF-neutral. Their14 enabled
pass snapshots contain403 PRE nodes,38 selected expression occurrences,
26 blocks and30 grouping comparisons. Independent prediction checks all group
assignments,104 padded vectors, states, ordered provider lists, temporary
classes and all three saves/two replacements. Poisoning observed-output slots
in the PRE records leaves predictions unchanged. Fourteen behavioral/parser
tests and strict C11 syntax checks pass.

Inputs are selected PRE expressions, trees, CFG and original kill-helper
outputs. This excludes full source-to-IR discovery, target eligibility and
alias analysis. Pointer-source controls do not establish a general claim
that distinct C fields are disjoint to this optimizer. The PPC implementation
is a comparison reference; its different availability/replacement walk was
not substituted for this ARM implementation.

Private artifacts in local-only `../mwccarm-decomp`: `src/cse/`,
`notes/cse.md`, `notes/cse-runtime.md` and `tests/cse/`.

```sh
FFTA2_ROOT=/path/to/research python3 tests/cse/probe.py --out /tmp/cse-proof
python3 tests/cse/validate_trace.py --out /tmp/cse-proof
python3 tests/cse/validate_model.py --out /tmp/cse-proof
python3 src/cse/replay.py --out /tmp/cse-proof
```

The probe locks its unique output directory and compares complete original/
observer ELF bytes before accepting traces. Each frozen input contains one
function per compiler process.
