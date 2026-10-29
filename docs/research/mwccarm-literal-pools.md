# Literal-pool ordering, sharing and placement

Original mwccarm sp1p5 SHA1 `6153c610734690650e563e03c5bbf45c9a060ee6`.
The private reconstruction and frozen tests live in `../mwccarm-decomp` under
`src/literal-pools`, `tests/literal-pools` and `notes/literal-pools.md`.
No compiler, shared launcher, game source or registration was changed.

## Rules established from the original compiler

Pool placement runs after final scheduling and the last peephole pass:
`515740` clears old pools, `514eb0` places them, Thumb `515500` handles
alignment/expansion, `515130` fixes uses, then `4f8970` computes final offsets.
The placement input is the surviving scheduled PCode list. Source statement
order influences earlier passes; it is not an independent pool-order sort.

`514ab0` compares exact three-word keys. A symbolic kind-4 use has key
`(0, Object, addend)`; an ordinary numeric word has `(0, 0, word_bits)`.
Entries append at the tail in first-use order; additional uses prepend to the
entry's use chain. Equal numeric bits can share despite different source types:
the checked float `1.2345f`, signed word and unsigned word share one entry.
Different Objects remain distinct even when the linker assigns equal addresses.

Sharing has a separate blocker, `5149c0`, which asks the original ObjGen
classification for a non-null Object. It is an explicit model input, not a
fourth key field or a reconstructed section classifier. In the checked PIC+PID
code-address case, two uses of the same key need separate entries: their
PC-relative readers produce `R_ARM_REL32` addends `0x10` and `8`. The ordinary
non-PIC control shares one entry. Other class-1 cases remain unexercised.

ARM searches the current pool and then earlier pools newest first, subject to
its signed distance stop. Thumb searches only the current pool. Placement
accounts for pending data and safe block ends; otherwise it splits after a
literal use and inserts a branch over the pool. The checked long ARM fixture
has 611 uses, 600 entries, two pools and two backward references; its Thumb
counterpart has 603 entries, four pools and no backward reuse. Thumb pools
can need a two-byte alignment NOP. Final displacement uses the aligned use
address with ARM bias 8 or Thumb bias 4.

## Source controls useful when matching

- Reversing volatile global reads reversed surviving uses and pool entries.
  Merely declaring destination/source pointer locals in the desired order,
  even with propagation and common-subexpression optimization off, did not:
  scheduling still put the source literal first. Check emitted use order.
- Calls using `base+4`, `base+8`, `base+4` created two symbolic entries.
  Holding the full `u32` base with propagation off produced one base entry
  plus runtime additions. Both controls had 40-byte text, with different code.
- `A+4`, `A+8`, `B+4`, `A+4` created three keys. Two separately declared
  Objects linked to the same address still produced two equal pool words.
  Preserve relocation identity when choosing source declarations.

The old guide attribution to `func_020ab68c` is stale: its current registered
MATCH has two different symbols, `data_02130510` and `data_02130174`, rather
than a same-symbol neighbor alias. Historical batch records are unchanged.
No current unresolved pure-pool case was found in the checked census; these
controls establish mechanisms and do not claim a new game match.

## Verification and bounds

Independent parent runs reproduced all 23 whole-ELF-neutral original/observer
pairs across ARM, Thumb, PIC/PID, labels, type sharing and source controls.
The corrected Python model replayed them all. An independent audit removed
native placement/result records from the prediction inputs without changing
any predicted placement/layout fingerprint. The alias-link control and three
boundary regressions pass on Python 3.9. Frozen v1 and v2 members authenticate.
Parent results: private `evidence/literal-pools-parent-verification.json`.

Frozen v2 manifest SHA256:
`190c957ac0dcab45d580f5d05031104b350a20e692acfcfa4b962f258c5a4c1b`.
Its decoder reads the native one-byte operand kind. Frozen v1 remains an
unchanged historical snapshot whose captured high metadata bytes were zero.

Scheduled PCode, descriptor widths and original sharing-blocker results are
inputs. Runtime kind-6 keys with a nonzero first word, general alignment,
branch expansion and cross-function pool mode remain outside the verified
model. Pre-existing Thumb branches require a separately verified short-range
premise; only newly modeled pool-skip branches have known-target range guards.
The model rejects unsupported skip distances rather than predicting expansion.
