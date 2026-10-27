# Static-inline binding, cloning and numbering

Original mwccarm sp1p5 SHA1 `6153c610734690650e563e03c5bbf45c9a060ee6`.
Private source and tests: `../mwccarm-decomp/src/static-inline`,
`tests/static-inline`, and `notes/static-inline-expansion.md`.
The reconstructed scalar binder takes native scan flags and duplicability
decisions as inputs. It does not predict general inlining eligibility.

## Saved-body Objects and names

`CIRStream` cloning (`4b77d0`, Object restoration `4b7660`) creates fresh
Objects but restores their serialized Object UIDs. Distinct inline clones can
therefore share a UID. The observed `pk` helper restores parameter UIDs 1/2
and local UIDs 7/6 on every expansion. Correlate Objects by address and phase
or procedure context, not UID alone.

`CInline` binder `4a1eb0` visits formals/actuals forward. Safe actuals can be
substituted directly, without a parameter assignment, rename or local prepend.
Written/address-constrained parameters and rejected actual forms materialize
according to the captured scan flags and `49cc80` predicate. This predicate
is narrower than general C purity: indexed loads can be rejected without
being volatile. Unused safe actuals disappear; unused unsafe actuals retain
their effects without a parameter local.

Materialization assigns into the cloned parameter, consumes a unique name UID,
and prepends that Object to caller locals. It preserves the saved Object UID.
Saved helper locals are then renamed/prepended in cloned-list order. The
resulting list head reverses this prepend sequence. Separate constructor
`4a1cf0`, used for some inline return rewrites, does allocate a new Object UID
and name UID. Body labels can consume names too; parameter/local counts alone
cannot predict absolute `@N` names.

Naming order differs from runtime evaluation order. Prefix constructor
`4cc170(new, old)` creates comma(new, old), reversing retained scalar actual
initializations. A checked helper with repeated `a` and unused third formal
evaluates exactly `g(p+2), b=g(p+1), a=g(p)`, with three calls total. This
inline rule is separate from ordinary call lowering.

## TC/pk controls and allocation evidence

- The actual `TC` expansions in `func_020e67f8` and `func_020e72e0` substitute
  actuals directly; they create no TC parameter assignments or renames.
  Other helpers in those drafts materialize unsafe actuals.
- Four `pk` calls in `func_ov000_01ffb8bc` create 16 fresh parameter/local
  Objects with repeated saved UIDs. All are unused at allocation and reserve
  no object vregs. In `func_ov000_01ffc3f8`, three lo parameter clones from
  volatile low-word actuals survive and reserve v33, v32, v31; nine others do not.
- Disabling propagation/lifetimes in a synthetic `pk` keeps helper locals for
  allocation. Reversing their declarations swaps their vreg roles, but the
  final 92-byte function remains identical; those named nodes have no graph
  neighbors and live values use later anonymous nodes. This observation does
  not identify the exact copy-removal/codegen stage responsible.
- The actual pk declaration, parameter/actual and local-free-expression
  controls all retain the same code/relocations and score 52 at exact size.
  A single-use TC macro control worsens 66 to 103, both four bytes too large.
  No source control improved a game draft or supplies a landing recipe.
- A small nested helper expands both inner and outer without `always_inline`;
  adding that pragma gives identical 12-byte code. This refutes a blanket
  nested-inline prohibition without proving general eligibility.

Reservations above are observed allocation evidence. The binder model does
not predict optimizer survival, allocator choices or physical registers.

## Verification and bounds

Parent runs independently reproduced 28 whole-ELF-neutral invocations over
24 source paths and 22 distinct source hashes. All 89 bindings, 197 parameters
and seven prefix trees replay: 104 substitutions, 88 materializations, one pure
drop, four effect-only arguments and 62 local renames. Separately, 519 native
allocation reservations were observed. Eleven unit tests pass, including
C/Python agreement on all 32 scalar predicate vectors; strict C11 checks pass.
Original compiler/launcher and game
sources/configuration were unchanged; observed x87 CW was `0x027f` throughout.

An independent audit authenticated 142 capture files and removed post-binding
output records, names, allocation logs and returned prefix trees from model
inputs; predictions were unchanged. Parent evidence is private
`evidence/static-inline-parent-verification.json`.

The replay conservatively excludes all type-11 formals because captured types
omit qualifiers. The native reference special case additionally requires
qualifier bit `0x20`; type 11 alone does not identify it. Variadic conversion,
cost callbacks, complete UID streams and general eligibility remain excluded.
Current address correlation assumes one allocation procedure per trace and no
cloned-object address reuse; future multi-procedure captures need richer keys.
