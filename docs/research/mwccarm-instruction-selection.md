# Four ARM instruction-selection rules

Source-backed rules for original sp1p5, SHA-1
`6153c610734690650e563e03c5bbf45c9a060ee6`. Readable C, models and observers
remain in local-only `../mwccarm-decomp`; no game draft or compiler changed.

## AND255 before STRB

Abstract narrow-store callback0x586d40 can remove a byte/halfword conversion
before ARM expansion. It requires a compatible conversion, a result not live
at the backward-scan point, no intervening read of that result and no overwrite
of its input. It redirects the store to the conversion's input and unlinks
the conversion. On arm946e, unsigned-byte conversion0x14 would otherwise
expand to AND255. This is a conversion/store rule, not a blanket AND removal.

The original compiler emits:

| Source shape | Result |
| --- | --- |
| `*p=(u8)(x>>5);` | ASR; STRB |
| `int y=(u8)(x>>5); *p=y; take(y,p);` | ASR; AND255; STRB; call |
| `int y=x>>5; *p=y; take(y,p);` | ASR; STRB; call |

A wider consumer preserves the mask when it consumes the truncated value.
The current `func_020e72e0` draft already passes full-width RGB temporaries;
its old mask question is no longer a current mask discrepancy. Shifter
propagation and NintendoByteAccess have other target-specific roles; their
names alone do not identify this truncation removal.

## SUBS/BNE versus SUB;CMP/BGT

Branch callback0x587250 finds an unconditional CMP-immediate0 and its eligible
producer. It rejects intervening flag hazards and block flag0x40, checks the
producer's S-form property, and remaps the branch condition through0x5f248c.
NE remains NE; signed GT/LE are rejected; GE becomes PL and HI becomes NE.
On success it changes the producer to its S opcode and deletes CMP.

Both signed and unsigned `--n != 0` controls emit SUBS/BNE. Signed `--n > 0`
retains SUB/CMP/BGT; unsigned `> 0` normalizes to nonzero and folds. Comparison
semantics and the flag-remap table govern this; signedness alone does not.
The MOV-producer exclusion is allocator-phase-dependent (global0x63a364).

## MOVNE255 versus MVNNE0

The controls `if(x)*u8p=255` and `if(x)*s8p=-1` store the same byte, but
materialize different full-width values:255 and0xffffffff. The ordinary
constant rules select MOV255 or MVN0, with the existing condition inherited.
This reconstruction does not model how conditional execution is formed or
infer the full-width value from a field type alone.

## Literal pool versus MOV/MVN/negation

ARM immediate predicate0x501390 tests rotated eight-bit encodability, with
uint32 wrap. Constant helper0x50eda0 tries:

1. MOV if the value is encodable.
2. MVN if its complement is encodable.
3. MOV of the negation, then RSB result,result,0, if the negation is encodable.
4. Otherwise a literal-pool pseudo load.

Control byte0x63d6dd changes timing. Observed O0 (byte0) selects directly;
observed O4 (byte4) initially makes a pool pseudo, then callback0x58dd80
applies the ordered tests later. A pool pseudo in an early dump therefore
does not imply a final literal load. Final original outputs include:

| uint32 value | Materialization |
| --- | --- |
| 255,256,0xff000000 | MOV |
| 0xffffffff,0xffffff00 | MVN0,MVN255 respectively |
| 0xffff0000 | MOV65536; RSB #0 |
| 0x12345678,0x101 | Literal load |

Symbol relocations and later pool reach/layout/deduplication are outside
this integer materialization rule. Internal negation opcode0xc2 becomes
RSB #0 in the final assembly; it is not a separate ARM NEG instruction.

## Evidence and boundaries

Four frozen TUs contain36 functions:12 constants at O4, the same12 at O0,
11 idiom controls and the current game draft. Independent parent reruns
passed complete ELF neutrality and445 callback events:39 store checks/
11 rewrites,187 branch checks/9 rewrites,110 constant expansions,109 pool
peepholes/79 rewrites. Three boundary tests and strict C11 syntax pass.
Persistent logging retains all functions, with contiguous per-TU event IDs.

The observer supplies actual liveness, nearest-definition and intervening
hazard features. The models predict callback decisions from those inputs;
they do not reconstruct complete PRE graphs or candidate discovery. Constant
validation predicts opcode sequences, with final assembly checked separately.
Some rejection guards are static-only rather than independently isolated
source controls. The complete compiler-option mapping for0x63d6dd remains
unknown; only the observed0/4 controls are claimed.

Private artifacts: `src/instruction-selection/{idioms.c,model.py}`,
`notes/instruction-selection.md` and `tests/instruction-selection/`.

```sh
FFTA2_ROOT=/path/to/research python3 tests/instruction-selection/probe.py --out /tmp/idiom-proof
python3 tests/instruction-selection/test_model.py
```

The driver locks its unique output directory and compares complete original/
observer ELF bytes before accepting callback traces.
